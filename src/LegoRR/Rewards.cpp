// Reward.cpp : 
//

#include "../Gods98/Input.h"
#include "../Gods98/Main.h"
#include "../Gods98/3DSound.h"
#include "../Gods98/Movie.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "../Gods98/Utils.h"
#include "../Gods98/Files.h"

#include "SFX.h"
#include "Pointer.h"
#include "ToolTip.h"
#include "Objective.h"
#include "NERPs.h"
#include "Lego.h"

#include "FrontEnd.h"
#include "Rewards.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00552980>
__declspec(selectany) Reward_Globs rewardGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0045f030>

bool32 __cdecl LegoRR::Reward_Initialise(void)
{
	int wordsLeft;
	uint itemOffset;
	RewardLevel *clearPtr;
	char **itemName;
	char *ITEM_NAMES[10];
	
	ITEM_NAMES[0] = "Crystals";
	ITEM_NAMES[1] = "Ore";
	ITEM_NAMES[2] = "Diggable";
	ITEM_NAMES[3] = "Constructions";
	ITEM_NAMES[4] = "Caverns";
	ITEM_NAMES[5] = "Figures";
	ITEM_NAMES[6] = "RockMonsters";
	ITEM_NAMES[7] = "Oxygen";
	ITEM_NAMES[8] = "Timer";
	ITEM_NAMES[9] = "Score";
	
	rewardGlobs.base = (RewardLevel*)Gods98::Mem_Alloc(0x318c);
	clearPtr = rewardGlobs.base;
	
	for (wordsLeft = 0xc63; wordsLeft != 0; wordsLeft = wordsLeft - 1) {
		clearPtr->Enabled = 0;
		clearPtr = (RewardLevel *)&clearPtr->saveHasCapture;
	}
	
	itemOffset = 0;
	itemName = ITEM_NAMES;
	(rewardGlobs.base)->itemPtr = (rewardGlobs.base)->items;
	(rewardGlobs.base)->itemCount = 10;
	
	do {
		std::sprintf((rewardGlobs.base)->itemPtr->name + itemOffset, "%s", *itemName);
		itemOffset = itemOffset + 0x210;
		itemName = itemName + 1;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemImages((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemText((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemFlics((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemFonts((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemSounds((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	itemOffset = 0;
	do {
		Reward_LoadItemBoxImages((RewardLevelItem *)((rewardGlobs.base)->itemPtr->name + (itemOffset - 4)));
		itemOffset = itemOffset + 0x210;
	} while (itemOffset < 0x14a0);
	
	return TRUE;
}

// <LegoRR.exe @0045f1f0>
void __cdecl LegoRR::Reward_LoadItemSounds(RewardLevelItem* rewardItem)
{
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Sounds", rewardItem->name, nullptr);
	rewardItem->SoundName = Gods98::Config_GetStringValue(rewardGlobs.config, key);
}

// <LegoRR.exe @0045f230>
void __cdecl LegoRR::Reward_LoadItemFonts(RewardLevelItem* rewardItem)
{
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Fonts", rewardItem->name, nullptr);
	char* fontName = Gods98::Config_GetStringValue(rewardGlobs.config, key);
	if (fontName != nullptr) {
		rewardItem->Font = Gods98::Font_Load(fontName);
		if (rewardItem->Font != nullptr)
			return;
	}
	rewardItem->Font = rewardGlobs.font;
}

// <LegoRR.exe @0045f290>
void __cdecl LegoRR::Reward_LoadItemBoxImages(RewardLevelItem* rewardItem)
{
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "BoxImages", rewardItem->name, nullptr);
	char* value = Gods98::Config_GetStringValue(rewardGlobs.config, key);
	char reducedName[64];
	if (value == nullptr) {
		if ((Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEIMAGES) == Gods98::MainFlags::MAIN_FLAG_NONE) {
			std::sprintf(reducedName, "!%s", rewardItem->name);
			key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Images", reducedName, nullptr);
			value = Gods98::Config_GetStringValue(rewardGlobs.config, key);
		}
		if (value == nullptr)
			return;
	}
	char* parts[100];
	Gods98::Util_Tokenise(value, parts, "|");
	char filename[128];
	std::sprintf(filename, "%s", parts[0]);
	rewardItem->BoxImagePosition.x = std::atoi(parts[1]);
	rewardItem->BoxImagePosition.y = std::atoi(parts[2]);
	rewardItem->BoxImage = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	if (rewardItem->BoxImage != nullptr) {
		Gods98::Image_SetupTransBlack(rewardItem->BoxImage);
		rewardItem->flags |= REWARDITEM_FLAG_BOXIMAGES;
		Gods98::Mem_Free(value);
	}
}

// <LegoRR.exe @0045f3e0>
void __cdecl LegoRR::Reward_LoadItemImages(RewardLevelItem* rewardItem)
{
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Images", rewardItem->name, nullptr);
	char* value = Gods98::Config_GetStringValue(rewardGlobs.config, key);
	char reducedName[64];
	if (value == nullptr) {
		if ((Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEIMAGES) == Gods98::MainFlags::MAIN_FLAG_NONE) {
			std::sprintf(reducedName, "!%s", rewardItem->name);
			key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Images", reducedName, nullptr);
			value = Gods98::Config_GetStringValue(rewardGlobs.config, key);
		}
		if (value == nullptr)
			return;
	}
	char* parts[100];
	Gods98::Util_Tokenise(value, parts, "|");
	char filename[128];
	std::sprintf(filename, "%s", parts[0]);
	rewardItem->ImagePosition.x = std::atoi(parts[1]);
	rewardItem->ImagePosition.y = std::atoi(parts[2]);
	rewardItem->Image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	if (rewardItem->Image != nullptr) {
		Gods98::Image_SetupTransBlack(rewardItem->Image);
		rewardItem->flags |= REWARDITEM_FLAG_IMAGES;
		Gods98::Mem_Free(value);
	}
}

// <LegoRR.exe @0045f530>
void __cdecl LegoRR::Reward_LoadItemText(RewardLevelItem* rewardItem)
{
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Text", rewardItem->name, nullptr);
	char* value = Gods98::Config_GetStringValue(rewardGlobs.config, key);
	if (value == nullptr)
		return;
	char* parts[100];
	Gods98::Util_Tokenise(value, parts, "|");
	std::sprintf(rewardItem->Text, "%s", parts[0]);
	Front_Util_StringReplaceChar(rewardItem->Text, '_', ' ');
	rewardItem->TextPosition.x = std::atoi(parts[1]);
	rewardItem->TextPosition.y = std::atoi(parts[2]);
	rewardItem->flags |= REWARDITEM_FLAG_VALUETEXT | REWARDITEM_FLAG_NAMETEXT | REWARDITEM_FLAG_NAMETEXT_HALFTRANS;
	Gods98::Mem_Free(value);
}

// <LegoRR.exe @0045f5f0>
void __cdecl LegoRR::Reward_LoadItemFlics(RewardLevelItem* rewardItem)
{
	char* value;
	char reduceName[64];
	char valueBuffer[128];
	char* stringParts[100];

	value = Gods98::Config_GetStringValue(rewardGlobs.config, Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Flics", rewardItem->name, nullptr));
	if (value == nullptr) {
		if ((Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEFLICS) == Gods98::MainFlags::MAIN_FLAG_NONE) {
			std::sprintf(reduceName, "!%s", rewardItem->name);
			value = Gods98::Config_GetStringValue(rewardGlobs.config, Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Flics", reduceName, nullptr));
		}
		if (value == nullptr) {
			return;
		}
	}
	Gods98::Util_Tokenise(value, stringParts, "|");
	std::sprintf(valueBuffer, "%s", stringParts[0]);
	std::sprintf(rewardItem->FlicName, "%s", valueBuffer);
	rewardItem->FlicPosition.x = std::atoi(stringParts[1]);
	rewardItem->FlicPosition.y = std::atoi(stringParts[2]);
	rewardItem->FlicSize.width = std::atoi(stringParts[3]);
	rewardItem->FlicSize.height = std::atoi(stringParts[4]);
	rewardItem->flags |= REWARDITEM_FLAG_FLIC;
	Gods98::Mem_Free(value);
}

// <LegoRR.exe @0045f750>
void __cdecl LegoRR::Reward_Shutdown(void)
{
	uint32 i;

	for (i = 0; i < Reward_Type_Count; i++) {
		if ((rewardGlobs.base->itemPtr[i].flags & REWARDITEM_FLAG_IMAGES) != 0)
			Reward_FreeItemImage(&rewardGlobs.base->itemPtr[i]);
		if ((rewardGlobs.base->itemPtr[i].flags & REWARDITEM_FLAG_VALUETEXT) != 0)
			Reward_FreeItemFont(&rewardGlobs.base->itemPtr[i]);
	}
	Gods98::Mem_Free(rewardGlobs.base);
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Reward_FreeItemImage(RewardLevelItem* rewardItem)
{
	Gods98::Image_Remove(rewardItem->Image);
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Reward_FreeItemFont(RewardLevelItem* rewardItem)
{
	Gods98::Font_Remove(rewardItem->Font);
}

// <LegoRR.exe @0045f7f0>
bool32 __cdecl LegoRR::Reward_LoadGraphics(const Gods98::Config* config, const char* gameName)
{
	char* parts[100];
	noinline(Lego_GetLevel)();
	uint32 height = 0;
	uint32 width = 0;
	rewardGlobs.config = (Gods98::Config*)config;
	rewardGlobs.gameName = gameName;
	rewardGlobs.wallpaper = Gods98::Image_LoadBMPScaled(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "Wallpaper", nullptr)), width, height);

	rewardGlobs.display = Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "Display", nullptr));
	if (rewardGlobs.display == BOOL3_ERROR)
		rewardGlobs.display = FALSE;
	rewardGlobs.centerText = Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "CentreText", nullptr));
	if (rewardGlobs.centerText == BOOL3_ERROR)
		rewardGlobs.centerText = FALSE;

	rewardGlobs.scrollSpeed = (real32)std::atof(
		Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "ScrollSpeed", nullptr)) != nullptr
		? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "ScrollSpeed", nullptr))
		: "");
	rewardGlobs.vertSpacing = (real32)std::atof(
		Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "VertSpacing", nullptr)) != nullptr
		? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "VertSpacing", nullptr))
		: "");

	rewardGlobs.fontName = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "Font", nullptr));
	rewardGlobs.titleFontName = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "TitleFont", nullptr));
	rewardGlobs.backFontName = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "BackFont", nullptr));
	rewardGlobs.font = Gods98::Font_Load(rewardGlobs.fontName);
	rewardGlobs.titleFont = Gods98::Font_Load(rewardGlobs.titleFontName);
	rewardGlobs.backFont = Gods98::Font_Load(rewardGlobs.backFontName);
	Reward_LoadButtons(config, gameName);

	rewardGlobs.completeText = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "CompleteText", nullptr));
	rewardGlobs.failedText = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "FailedText", nullptr));
	rewardGlobs.quitText = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Reward", "QuitText", nullptr));
	char* textPos = Gods98::Config_GetStringValue(rewardGlobs.config, Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "TextPos", nullptr));
	if (textPos != nullptr) {
		Gods98::Util_Tokenise(textPos, parts, "|");
		rewardGlobs.textPos.x = std::atoi(parts[0]);
		rewardGlobs.textPos.y = std::atoi(parts[1]);
	}
	return TRUE;
}

// <LegoRR.exe @0045faf0>
bool32 __cdecl LegoRR::Reward_LoadButtons(const Gods98::Config* config, const char* gameName)
{
	char* parts[100];
	const char* key = Gods98::Config_BuildStringID(gameName, "Reward", "SaveButton", nullptr);
	char* value = Gods98::Config_GetStringValue(config, key);
	if (value != nullptr) {
		Gods98::Util_Tokenise(value, parts, "|");
		rewardGlobs.saveButton = Gods98::Image_LoadBMPScaled(parts[0], 0, 0);
		if (rewardGlobs.saveButton != nullptr) {
			rewardGlobs.saveButton_hi = Gods98::Image_LoadBMPScaled(parts[1], 0, 0);
			rewardGlobs.saveButton_in = Gods98::Image_LoadBMPScaled(parts[2], 0, 0);
			rewardGlobs.saveButton_dim = Gods98::Image_LoadBMPScaled(parts[3], 0, 0);
			rewardGlobs.saveButtonPosition.x = (real32)std::atoi(parts[4]);
			rewardGlobs.saveButtonPosition.y = (real32)std::atoi(parts[5]);
			Gods98::Image_SetupTransBlack(rewardGlobs.saveButton);
			if (rewardGlobs.saveButton_hi != nullptr) Gods98::Image_SetupTransBlack(rewardGlobs.saveButton_hi);
			if (rewardGlobs.saveButton_in != nullptr) Gods98::Image_SetupTransBlack(rewardGlobs.saveButton_in);
		}
		Gods98::Mem_Free(value);
	}

	key = Gods98::Config_BuildStringID(gameName, "Reward", "AdvanceButton", nullptr);
	value = Gods98::Config_GetStringValue(config, key);
	if (value != nullptr) {
		Gods98::Util_Tokenise(value, parts, "|");
		rewardGlobs.advanceButton = Gods98::Image_LoadBMPScaled(parts[0], 0, 0);
		if (rewardGlobs.advanceButton != nullptr) {
			rewardGlobs.advanceButton_hi = Gods98::Image_LoadBMPScaled(parts[1], 0, 0);
			rewardGlobs.advanceButton_in = Gods98::Image_LoadBMPScaled(parts[2], 0, 0);
			rewardGlobs.advanceButton_dim = Gods98::Image_LoadBMPScaled(parts[3], 0, 0);
			rewardGlobs.advanceButtonPosition.x = (real32)std::atoi(parts[4]);
			rewardGlobs.advanceButtonPosition.y = (real32)std::atoi(parts[5]);
			Gods98::Image_SetupTransBlack(rewardGlobs.advanceButton);
			if (rewardGlobs.advanceButton_hi != nullptr) Gods98::Image_SetupTransBlack(rewardGlobs.advanceButton_hi);
			if (rewardGlobs.advanceButton_in != nullptr) Gods98::Image_SetupTransBlack(rewardGlobs.advanceButton_in);
		}
		Gods98::Mem_Free(value);
	}
	return (rewardGlobs.saveButton != nullptr && rewardGlobs.advanceButton != nullptr);
}

// <LegoRR.exe @0045fda0>

bool32 __cdecl LegoRR::Reward_CreateLevel(void)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	rewardGlobs.level = (RewardLevel*)Gods98::Mem_Alloc(sizeof(RewardLevel));
	std::memset(rewardGlobs.level, 0, sizeof(RewardLevel));
	const char* key = Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Enable", nullptr);
	rewardGlobs.level->Enabled = Gods98::Config_GetBoolValue(rewardGlobs.config, key);
	if (rewardGlobs.level->Enabled == BOOL3_ERROR)
		rewardGlobs.level->Enabled = FALSE;

	const char* value = Gods98::Config_GetTempStringValue(rewardGlobs.config,
		Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Modifier", nullptr));
	if (value != nullptr) {
		value = Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Modifier", nullptr));
	} else {
		value = "";
	}
	rewardGlobs.level->Modifier = std::atoi(value);

	value = Gods98::Config_GetTempStringValue(rewardGlobs.config,
		Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Timer", nullptr));
	if (value != nullptr) {
		value = Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "Timer", nullptr));
	} else {
		value = "";
	}
	if (0.0f == (rewardGlobs.timer = (real32)std::atof(value)))
		rewardGlobs.timer = 76.9375f;

	key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "DisplayText", nullptr);
	rewardGlobs.displayText = Gods98::Config_GetBoolValue(rewardGlobs.config, key);
	if (rewardGlobs.displayText == BOOL3_ERROR) rewardGlobs.displayText = TRUE;
	key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "DisplayImages", nullptr);
	rewardGlobs.displayImages = Gods98::Config_GetBoolValue(rewardGlobs.config, key);
	if (rewardGlobs.displayImages == BOOL3_ERROR) rewardGlobs.displayImages = TRUE;
	key = Gods98::Config_BuildStringID(rewardGlobs.gameName, "Reward", "DisplayFlics", nullptr);
	rewardGlobs.displayFlics = Gods98::Config_GetBoolValue(rewardGlobs.config, key);
	if (rewardGlobs.displayFlics == BOOL3_ERROR) rewardGlobs.displayFlics = TRUE;

	rewardGlobs.level->itemPtr = rewardGlobs.level->items;
	rewardGlobs.level->itemCount = Reward_Type_Count;
	for (uint32 i = 0; i < Reward_Type_Count; i++)
		std::memcpy(&rewardGlobs.level->itemPtr[i], &rewardGlobs.base->itemPtr[i], sizeof(RewardLevelItem));
	for (uint32 i = 0; i < Reward_Type_Count; i++)
		Reward_LoadLevelItemImportance(&rewardGlobs.level->itemPtr[i]);
	for (uint32 i = 0; i < Reward_Type_Count; i++)
		Reward_LoadLevelItemQuota(&rewardGlobs.level->itemPtr[i]);
	if (::_stricmp(level->name, "Levels::Level03") == 0)
		rewardGlobs.level->itemPtr[Reward_Caverns].Quota = 1;
	return TRUE;
}

// <LegoRR.exe @004600a0>

void __cdecl LegoRR::Reward_LoadLevelItemImportance(RewardLevelItem* rewardItem)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	rewardItem->Importance = (real32)std::atof(
		Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Importance", rewardItem->name, nullptr)) ?
		Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Importance", rewardItem->name, nullptr)) :
		"");
}

// <LegoRR.exe @00460140>

void __cdecl LegoRR::Reward_LoadLevelItemQuota(RewardLevelItem* rewardItem)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	rewardItem->Quota = std::atoi(
		Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Quota", rewardItem->name, nullptr)) ?
		Gods98::Config_GetTempStringValue(rewardGlobs.config,
			Gods98::Config_BuildStringID(rewardGlobs.gameName, level->name, "Reward", "Quota", rewardItem->name, nullptr)) :
		"");
}

// <LegoRR.exe @004601e0>
void __cdecl LegoRR::Reward_FreeLevel(void)
{
	Gods98::Mem_Free(rewardGlobs.level);
}

// <LegoRR.exe @004601f0>
LegoRR::RewardLevel* __cdecl LegoRR::GetRewardLevel2(undefined4 unused_rewardID)
{
	return rewardGlobs.level;
}

// <LegoRR.exe @00460200>
LegoRR::RewardLevel* __cdecl LegoRR::GetRewardLevel(void)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return nullptr;
	return GetRewardLevel2(level->unused_rewardID);
}

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_CountUnits(void);

// <LegoRR.exe: address not established>
//LegoRR::LegoRR::RewardBuildingCounts* __cdecl LegoRR::RewardQuota_CountBuildings(OUT RewardBuildingCounts* buildingCounts);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::RewardQuota_LiveObjectCallback_CountBuildings(LegoObject* liveObj, void* search);

// <LegoRR.exe @00460220>

uint32 __cdecl LegoRR::RewardQuota_CountUnits(void)
{
	RewardBuildingCounts buildingCounts;

	// The original C function used plain `return;` on both early exits: eax still held the
	// tested null pointer. One pointer local carries both values (a second local shifts the
	// file's symbol counter for RewardScroll_DrawLabels).
	void* ptr = noinline(Lego_GetLevel)();
	if (ptr == nullptr)
		return (uint32)ptr;
	ptr = GetRewardLevel2(static_cast<Lego_Level*>(ptr)->unused_rewardID);
	if (ptr == nullptr)
		return (uint32)ptr;

	rewardGlobs.current.buildingCounts = *RewardQuota_CountBuildings(&buildingCounts);
	/// table[REWARDTYPE_FIGURES]
	return rewardGlobs.current.items[Reward_Figures].numDestroyed =
		NERPsRuntime_GetPreviousLevelObjectsBuilt("Pilot", 0);
}

// <LegoRR.exe @00460290>

LegoRR::RewardBuildingCounts* __cdecl LegoRR::RewardQuota_CountBuildings(RewardBuildingCounts* buildingCounts)
{
	RewardBuildingCounts localCounts;
	
	localCounts.count = 0;
	LegoObject_RunThroughListsSkipUpgradeParts(RewardQuota_LiveObjectCallback_CountBuildings, &localCounts);
	localCounts.numPrevLevels_unk = 0;
	
	uint32 objID = 0;
	do {
		uint32 objLevel = 0;
		do {
			localCounts.numPrevLevels_unk += LegoObject_GetPreviousLevelObjectsBuilt(LegoObject_Building, (LegoObject_ID)objID, objLevel);
			objLevel = objLevel + 1;
		} while (objLevel < 0x10);
		objID = objID + 1;
	} while (objID < 0xf);
	
	// Copy localCounts to buildingCounts (rep movs with 0x66 dwords = 408 bytes)
	uint32* src = (uint32*)&localCounts;
	uint32* dst = (uint32*)buildingCounts;
	for (int i = 0x66; i != 0; i--) {
		*dst = *src;
		src++;
		dst++;
	}
	
	return buildingCounts;
}

// <LegoRR.exe @00460310>
bool32 __cdecl LegoRR::RewardQuota_LiveObjectCallback_CountBuildings(LegoObject* liveObj, void* search)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	LegoObject_GetTypeAndID(liveObj, &objType, &objID);
	if (objType == LegoObject_Building) {
		RewardBuildingCounts* buildingCounts = static_cast<RewardBuildingCounts*>(search);
		buildingCounts->nameTable[buildingCounts->count] = const_cast<char*>(Object_GetTypeName(LegoObject_Building, objID));
		buildingCounts->count++;
	}
	return FALSE;
}

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_Prepare(void);

// <LegoRR.exe @00460360>

/// Stock 0x00460360 (partial): x-outer block loop with terrain read before the cryore lookup,
/// ternary clamps, unsigned quota divisions and timer percentage.
bool32 __cdecl LegoRR::Reward_Prepare(void)
{
	Lego_Level* level;
	RewardLevel* reward;
	uint32 x, y, i;
	Point2I blockPos;
	uint32 crystalLv0, crystalLv1, oreLv0, oreLv1;
	uint32 terrain;
	RewardLevelItem* items;

	level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return FALSE;
	reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr)
		return FALSE;
	// Stock reads some fields back from memory instead of reusing the value it just stored. VC5 does
	// that when the read goes through this local pointer and the store through reward->items[...].
	items = reward->items;

	if (rewardGlobs.current.saveHasCapture) {
		reward->saveCaptureImage = rewardGlobs.current.saveCaptureImage;
		reward->saveHasCapture = TRUE;
	}
	reward->items[0].countdownRatio = 0.0f;
	reward->items[1].countdownRatio = 0.0f;
	reward->items[2].countdown = rewardGlobs.current.items[2].countdown;
	reward->items[4].countdown = rewardGlobs.current.items[4].countdown;
	reward->items[2].countdownRatio = 0.0f;
	reward->float_1b04 = 0.0f;
	reward->float_1b08 = 0.0f;

	reward->items[5].numGenerated = Reward_GetLevelObjectsBuilt("Pilot", 0, FALSE);
	reward->items[5].numDestroyed = rewardGlobs.current.items[5].numDestroyed;
	reward->items[5].damageTaken = rewardGlobs.current.items[5].damageTaken;
	reward->items[6].numGenerated = rewardGlobs.current.items[6].numGenerated;
	reward->items[6].numDestroyed = rewardGlobs.current.items[6].numDestroyed;
	reward->items[6].damageTaken = (rewardGlobs.current.items[6].damageTaken <= (real32)(reward->items[6].numGenerated * 100)) ?
		rewardGlobs.current.items[6].damageTaken : (real32)(reward->items[6].numGenerated * 100);
	reward->items[6].numAttacked = rewardGlobs.current.items[6].numAttacked;
	reward->buildingCounts = rewardGlobs.current.buildingCounts;
	reward->blockCount = 0;
	reward->items[7].countdown = Lego_GetLevel()->oxygenLevel; // inline getter: stock reads the global here
	reward->items[7].countdownRatio = 100.0f;
	reward->items[8].countdown = rewardGlobs.current.items[8].countdown;
	reward->items[8].countdownRatio = rewardGlobs.current.items[8].countdownRatio / reward->items[8].countdown;

	// y is reset after the inner loop, not in its for-init: stock zeroes it once before the loops and
	// again at the end of each column.
	y = 0;
	for (x = 0; x < level->map->blockWidth; x++) {
		for (; y < level->map->blockHeight; y++) {
			terrain = blockValue(level, x, y).terrain;
			blockPos.x = x;
			blockPos.y = y;
			reward->blockCount++;
			Lego_GetBlockCryOre(&blockPos, &crystalLv0, &crystalLv1, &oreLv0, &oreLv1);
			reward->items[0].countdownRatio += (real32)crystalLv0;
			reward->items[1].countdownRatio += (real32)oreLv0;
			if (!(blockValue(level, x, y).flags1 & BLOCK1_FLOOR)) {
				if (terrain != Lego_SurfaceType_Immovable) {
					reward->items[2].countdownRatio += 1.0f;
					reward->float_1b04 += 1.0f;
				}
				if (terrain == Lego_SurfaceType_CrystalSeam)
					reward->items[0].countdownRatio += 4.0f;
			}
			else if (terrain != Lego_SurfaceType_Water && terrain != Lego_SurfaceType_Lava) {
				reward->float_1b04 += 1.0f;
			}
			if (blockValue(level, x, y).flags1 & (BLOCK1_FOUNDATION | BLOCK1_UNUSED_PATHTYPE | BLOCK1_PATH | BLOCK1_LAYEDPATH)) {
				reward->float_1b08 += 1.0f;
				reward->items[2].countdownRatio += 1.0f;
			}
		}
		y = 0;
	}

	{
		// Loaded before the two count copies so the multiply and add are scheduled after them, as in stock.
		real32 walls = reward->items[2].countdownRatio;
		reward->uintConstructCount_1cc = reward->buildingCounts.count;
		reward->uintConstruct_1d0 = reward->buildingCounts.numPrevLevels_unk;
		reward->items[1].countdownRatio += walls * 4.0f;
	}
	for (i = 0; i < reward->uintConstructCount_1cc; i++)
		std::sprintf(reward->buildingNameBuffers[i], "%s", reward->buildingCounts.nameTable[i]);

	reward->items[0].countdown = (real32)(uint32)level->crystals;
	reward->items[1].countdown = (real32)(uint32)level->ore;
	reward->items[5].countdownRatio = (real32)(uint32)reward->items[5].numGenerated;
	reward->items[5].countdown = (real32)(uint32)(reward->items[5].numGenerated - reward->items[5].numDestroyed);
	reward->items[6].countdownRatio = (real32)(uint32)(reward->items[6].numGenerated * 100);
	reward->items[6].countdown = reward->items[6].damageTaken;
	reward->items[3].countdownRatio = (real32)reward->uintConstructCount_1cc;
	reward->items[3].countdown = (real32)((reward->uintConstructCount_1cc - reward->uintConstruct_1d0) + 1);

	if (reward->items[8].Quota != 0) {
		real32 elapsed = reward->items[8].countdown * 0.04f;
		if (elapsed < (real32)(uint32)reward->items[8].Quota) {
			reward->items[8].percentFloat = (real32)(uint32)((100.0f / (real32)(uint32)reward->items[8].Quota) * elapsed);
			items[8].percentFloat = (items[8].percentFloat > 100.0f) ? 100.0f : items[8].percentFloat;
			items[8].percentFloat = (items[8].percentFloat < 0.0f) ? 0.0f : items[8].percentFloat;
		}
		else {
			reward->items[8].percentFloat = 100.0f;
		}
	}
	else {
		reward->items[8].percentFloat = 0.0f;
	}
	if (reward->items[3].Quota != 0)
		reward->items[3].percentFloat = (real32)(100u / (uint32)reward->items[3].Quota) * items[3].countdown;
	if (reward->items[4].Quota != 0)
		reward->items[4].percentFloat = (real32)(100u / (uint32)reward->items[4].Quota) * reward->items[4].countdown;
	if (reward->items[0].Quota != 0)
		reward->items[0].countdownRatio = (real32)(uint32)reward->items[0].Quota;

	for (i = 0; i < Reward_Type_Count; i++) {
		if (i != Reward_Timer) {
			// Both arms are the same. The `i < Reward_Timer` test reuses the flags of the `!=` test (no code),
			// but it is one more use of the loop counter, so VC5 keeps the counter in edx with a fresh
			// `xor edx,edx` instead of merging it into the zero register esi (stock).
			RewardLevelItem* item = (i < Reward_Timer) ? &reward->itemPtr[i] : &reward->itemPtr[i];
			item->percentFloat = (item->percentFloat > 100.0f) ? 100.0f : item->percentFloat;
			item->percentFloat = (item->percentFloat < 0.0f) ? 0.0f : item->percentFloat;
		}
	}
	Reward_PrepareCalculate();
	Reward_PrepareScroll();
	std::memset(&rewardGlobs.current, 0, sizeof(rewardGlobs.current));
	return TRUE;
}

// <LegoRR.exe: address not established>
//uint32 __cdecl LegoRR::Reward_GetLevelObjectsBuilt(const char* objName, sint32 objLevel, bool32 currentLevel);

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_PrepareCalculate(void);

// <LegoRR.exe @00460910>
uint32 __cdecl LegoRR::Reward_GetLevelObjectsBuilt(const char* objName, sint32 objLevel, bool32 currentLevel)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	if (Lego_GetObjectByName(objName, &objType, &objID, nullptr)) {
		return LegoObject_GetLevelObjectsBuilt(objType, objID, static_cast<uint32>(objLevel), currentLevel);
	}
	return 0;
}

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_PrepareScroll(void);

// <LegoRR.exe @00460950>
bool32 __cdecl LegoRR::Reward_PrepareCalculate(void)
{

	Lego_Level* level = noinline(Lego_GetLevel)(); // stock calls it out of line

	if (level == nullptr)
		return FALSE;
	RewardLevel* reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr)
		return FALSE;

	// Stock indexes the embedded array (itemPtr always points at it).
	RewardLevelItem* items = reward->items;

	items[9].countdown = 0.0f;
	items[9].countdownRatio = 0.0f;
	items[9].percentFloat = 0.0f;

#define SET_ITEM_PERCENT(itemIndex) \
	{ \
		RewardLevelItem* item = &items[itemIndex]; \
		real32 value = (item->countdownRatio != 0.0f) \
			? (100.0f / item->countdownRatio) * item->countdown : 100.0f; \
		item->percentFloat = value; \
		if (value > 100.0f) value = 100.0f; \
		item->percentFloat = value; \
	}
	// Item 0 goes through reward->items directly (as does the final read of items[9].percentFloat below):
	// with the local pointer VC5 schedules the first compare ahead of the three zero stores above.
	{
		real32 value = (reward->items[0].countdownRatio != 0.0f)
			? (100.0f / reward->items[0].countdownRatio) * reward->items[0].countdown : 100.0f;
		reward->items[0].percentFloat = value;
		if (value > 100.0f) value = 100.0f;
		reward->items[0].percentFloat = value;
	}
	SET_ITEM_PERCENT(1);
	SET_ITEM_PERCENT(2);
	{
		real32 value = (reward->float_1b04 != 0.0f)
			? (100.0f / reward->float_1b04) * reward->float_1b08 : 100.0f;
		reward->float_1b0c = value;
		if (value > 100.0f) value = 100.0f;
		reward->float_1b0c = value;
	}
	SET_ITEM_PERCENT(7);
	SET_ITEM_PERCENT(3);
	SET_ITEM_PERCENT(5);
	SET_ITEM_PERCENT(6);
#undef SET_ITEM_PERCENT

#define ADD_TIME_WEIGHT(itemIndex, subtractFromHundred) \
	{ \
		for (uint32 i = 0; (real32)i < items[itemIndex].Importance; ++i) { \
			items[9].countdownRatio += 100.0f; \
			items[9].countdown += (subtractFromHundred) \
				? 100.0f - items[itemIndex].percentFloat \
				: items[itemIndex].percentFloat; \
		} \
	}
	ADD_TIME_WEIGHT(5, FALSE);
	ADD_TIME_WEIGHT(0, FALSE);
	ADD_TIME_WEIGHT(7, FALSE);
	ADD_TIME_WEIGHT(3, FALSE);
	ADD_TIME_WEIGHT(4, FALSE);
	{
		for (uint32 i = 0; (real32)i < items[8].Importance; ++i) {
			items[9].countdownRatio += 100.0f;
			items[9].countdown += (100.0f - items[8].percentFloat);
		}
	}
	ADD_TIME_WEIGHT(6, FALSE);
#undef ADD_TIME_WEIGHT

	if (items[9].countdown > items[9].countdownRatio)
		items[9].countdown = items[9].countdownRatio;
	if (items[9].countdown < 0.0f)
		items[9].countdown = 0.0f;
	{
		real32 value = (items[9].countdownRatio != 0.0f)
			? (100.0f / items[9].countdownRatio) * items[9].countdown : 100.0f;
		items[9].percentFloat = value;
		if (value > 100.0f) value = 100.0f;
		items[9].percentFloat = value;
	}
	{
		// Stock converts Modifier as unsigned (fild qword).
		real32 value = (real32)(uint32)reward->Modifier + reward->items[9].percentFloat;
		reward->items[9].percentFloat = value;
		if (value > 100.0f) value = 100.0f;
		reward->items[9].percentFloat = value;
	}

	return TRUE;
}

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_PrepareValueText(void);

VC5_SYMPAD_Y(27, 1151);
// <LegoRR.exe: address not established>

// <LegoRR.exe @00460f00>

bool32 __cdecl LegoRR::Reward_PrepareScroll(void)
{
	Lego_Level* level;
	real32 height = (real32)(sint32)Gods98::mainGlobs.appHeight;
	real32 width = (real32)(sint32)Gods98::mainGlobs.appWidth;
	Area2F area;

	area.x = 0.0f;
	area.y = height * 0.05f;
	area.width = width;
	area.height = height - height * 0.2857143f;

	level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return FALSE;
	if (GetRewardLevel2(level->unused_rewardID) == nullptr)
		return FALSE;

	Reward_PrepareValueText();
	((RewardScroll* (__cdecl*)(RewardScroll**, Area2F, real32))RewardScroll_Create)(&rewardGlobs.scroll, area, rewardGlobs.scrollSpeed);
	RewardScroll_SetWrapDistance(rewardGlobs.scroll, 400.0f);
	RewardScroll_AddFlags(rewardGlobs.scroll, REWARDSCROLL_NONE);
	RewardScroll_AddLabel(rewardGlobs.scroll, level->FullName, rewardGlobs.titleFont,
		0.0f, (real32)(sint32)Gods98::mainGlobs.appHeight * 0.04f, static_cast<RewardScrollLabelFlags>(REWARDSCROLL_LABEL_CENTERED | REWARDSCROLL_LABEL_NOSCROLL));

	switch (level->status) {
	case LEVELSTATUS_COMPLETE:
		std::sprintf(rewardGlobs.statusMessage, "%s", Gods98::Util_RemoveUnderscores(rewardGlobs.completeText));
		break;
	case LEVELSTATUS_FAILED:
		std::sprintf(rewardGlobs.statusMessage, "%s", Gods98::Util_RemoveUnderscores(rewardGlobs.failedText));
		break;
	case LEVELSTATUS_FAILED_CRYSTALS:
		std::sprintf(rewardGlobs.statusMessage, "%s", Gods98::Util_RemoveUnderscores(rewardGlobs.quitText));
		break;
	}
	RewardScroll_AddLabel(rewardGlobs.scroll, rewardGlobs.statusMessage, rewardGlobs.font,
		0.0f, rewardGlobs.vertSpacing, REWARDSCROLL_LABEL_CENTERED);
	return TRUE;
}

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_Show(void);

// <LegoRR.exe @00461070>

bool32 __cdecl LegoRR::Reward_PrepareValueText(void)
{
	Lego_Level* level;
	RewardLevel* reward;
	uint32 seconds, count;
	char part[128];
	char timerText[128];

	level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return FALSE;
	reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr)
		return FALSE;

	reward->items[0].percentInt = (sint32)reward->items[0].percentFloat;
	std::sprintf(reward->items[0].valueText, "%d%%%%", reward->items[0].percentInt);
	reward->items[1].percentInt = (sint32)reward->items[1].percentFloat;
	std::sprintf(reward->items[1].valueText, "%d%%%%", reward->items[1].percentInt);
	reward->items[2].percentInt = (sint32)reward->items[2].percentFloat;
	std::sprintf(reward->items[2].valueText, "%d%%%%", reward->items[2].percentInt);
	reward->percentInt_1b24 = (sint32)reward->float_1b0c;
	std::sprintf(reward->valueText_1ba8, "%d", reward->percentInt_1b24);
	reward->items[3].percentInt = reward->uintConstructCount_1cc;
	std::sprintf(reward->items[3].valueText, "%d", reward->items[3].percentInt);
	reward->items[4].percentInt = (sint32)reward->items[4].percentFloat;
	std::sprintf(reward->items[4].valueText, "%d%%%%", reward->items[4].percentInt);
	reward->items[5].percentInt = (sint32)reward->items[5].percentFloat;
	std::sprintf(reward->items[5].valueText, "%d%%%%", reward->items[5].percentInt);
	reward->items[6].percentInt = (sint32)((reward->items[6].damageTaken < 100.0f) ? reward->items[6].damageTaken : 100.0f);
	std::sprintf(reward->items[6].valueText, "%d%%%%", reward->items[6].percentInt);
	reward->items[7].percentInt = (sint32)reward->items[7].percentFloat;
	std::sprintf(reward->items[7].valueText, "%d%%%%", reward->items[7].percentInt);

	reward->items[8].percentInt = (sint32)(reward->items[8].countdown * reward->items[8].countdownRatio * 0.04f);
	seconds = (uint32)reward->items[8].percentInt % 359999;
	std::sprintf(timerText, "");
	if (seconds > 3600) {
		for (count = 0; seconds > 3600; count++) seconds -= 3600;
		if (count < 10) std::sprintf(part, "0%d:", count);
		else std::sprintf(part, "%d:", count);
		std::strcat(timerText, part);
	}
	else std::strcat(timerText, "00:");
	if (seconds > 60) {
		for (count = 0; seconds > 60; count++) seconds -= 60;
		if (count < 10) std::sprintf(part, "0%d.", count);
		else std::sprintf(part, "%d.", count);
		std::strcat(timerText, part);
	}
	else std::strcat(timerText, "00.");
	if (seconds > 1) {
		for (count = 0; seconds > 1; count++) seconds--;
		if (count < 10) std::sprintf(part, "0%d", count);
		else std::sprintf(part, "%d", count);
		std::strcat(timerText, part);
	}
	else std::strcat(timerText, "00");
	std::sprintf(reward->items[8].valueText, "%s", timerText);

	reward->items[9].percentInt = (sint32)reward->items[9].percentFloat;
	std::sprintf(reward->items[9].valueText, "%d%%%%", reward->items[9].percentInt);
	return TRUE;
}

bool32 __cdecl LegoRR::Reward_Show(void)
{
	RewardUIState state;
	bool32 finished;
	bool32 saved;
	Reward_Type rewardType;
	real32 timer;
	real32 lastTime;
	real32 delta;
	Lego_Level* level;
	RewardLevel* reward;
	sint32 i;

	state = REWARDSTATE_0;
	finished = FALSE;
	saved = FALSE;
	rewardType = Reward_Crystals;
	lastTime = (real32)Gods98::Main_GetTime();
	timer = rewardGlobs.timer;

	level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return FALSE;
	reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr)
		return FALSE;
	if (!Reward_LoopBegin())
		return FALSE;

	while ((sint32)state < REWARDSTATE__COUNT || Gods98::INPUT.mslb || Gods98::INPUT.lClicked) {
		delta = ((real32)Gods98::Main_GetTime() - lastTime) * 0.001f;
		lastTime = (real32)Gods98::Main_GetTime();
		timer = delta + timer;
		Reward_UpdateState(&rewardType, &state, &timer);
		if (((!Gods98::INPUT.Key_Map[57] && Gods98::INPUT.prevKey_Map[57]) || Gods98::INPUT.lClicked) && (sint32)state < REWARDSTATE_3) {
			state = static_cast<RewardUIState>(state + REWARDSTATE_1);
			if (state == REWARDSTATE_3)
				state = REWARDSTATE_2;
			if ((sint32)state > REWARDSTATE_1 && level->status == LEVELSTATUS_COMPLETE)
				rewardType = Reward_Type_Count;
			else
				rewardType = Reward_Score;
		}
		if (rewardGlobs.wallpaper != nullptr)
			Gods98::Image_DisplayScaled(rewardGlobs.wallpaper, nullptr, nullptr, nullptr);
		for (i = 0; i < (sint32)rewardType; i++)
			((void (__cdecl*)(RewardLevelItem*, RewardItemFlags, Reward_Type, real32))Reward_DrawItem)(&reward->itemPtr[i], REWARDITEM_FLAG_IMAGES, rewardType, timer);
		for (i = 0; i < (sint32)((rewardType < Reward_Type_Count) ? rewardType : Reward_Score); i++)
			((void (__cdecl*)(RewardLevelItem*, RewardItemFlags, Reward_Type, real32))Reward_DrawItem)(&reward->itemPtr[i], REWARDITEM_FLAG_BOXIMAGES, rewardType, timer);
		for (i = 0; i < (sint32)rewardType; i++)
			((void (__cdecl*)(RewardLevelItem*, RewardItemFlags, Reward_Type, real32))Reward_DrawItem)(&reward->itemPtr[i], REWARDITEM_FLAG_FLIC, rewardType, timer);
		((void (__cdecl*)(Reward_Type*, bool32*, real32))Reward_DrawAllValues)(&rewardType, &finished, timer);
		if (finished) {
			((void (__cdecl*)(Reward_Type, real32))Reward_DrawScore)(rewardType, timer);
			if ((sint32)state < REWARDSTATE_3)
				Reward_HandleButtons(&state, &saved);
		}
		RewardScroll_DrawLabels(rewardGlobs.scroll);
		if (state == REWARDSTATE_3)
			state = REWARDSTATE__COUNT;
		Reward_HandleDebugKeys(&rewardType, &state, &finished, &timer);
		Reward_LoopUpdate(delta);
	}

	RewardScroll_Free(&rewardGlobs.scroll);
	for (i = 0; i < Reward_Type_Count; i++) {
		if (reward->itemPtr[i].flags & REWARDITEM_FLAG_FLIC) {
			Gods98::Flic_Close(reward->itemPtr[i].Flic);
			reward->itemPtr[i].Flic = nullptr;
		}
	}
	Gods98::Sound3D_Stream_Stop(TRUE);
	if (level->status == LEVELSTATUS_COMPLETE && legoGlobs.EndGameAVI1 != nullptr) {
		const char* movieName;
		if (Front_Save_IsGame100Percented() && legoGlobs.EndGameAVI2 != nullptr)
			movieName = legoGlobs.EndGameAVI2;
		else
			movieName = legoGlobs.EndGameAVI1;
		if (Gods98::File_Exists(movieName)) {
			Gods98::Movie_t* movie = Gods98::Movie_Load(movieName);
			Front_PlayMovie(movie, FALSE);
			Gods98::Movie_Free(movie);
		}
		SFX_AddToQueue(SFX_AmbientMusicLoop, Gods98::SoundMode::Loop);
		Front_Callback_TriggerPlayCredits();
		Gods98::Sound3D_Stream_Stop(TRUE);
	}
	return TRUE;
}

// <LegoRR.exe @00461790>

void __cdecl LegoRR::Reward_DrawItem(RewardLevelItem* rewardItem, RewardItemFlags flags, Reward_Type rewardType)
{
	// Stock passes the three box colours as ColourRGBF by value; the Flic play flag is two calls.
	typedef void (__cdecl* DrawBoxFn)(Area2F, ColourRGBF, ColourRGBF, ColourRGBF, bool32);
	uint32 width;
	RewardLevelItem* textItem = &rewardGlobs.level->itemPtr[(rewardType != 0) ? (rewardType - 1) : 0];

	if (rewardGlobs.displayImages && (rewardItem->flags & REWARDITEM_FLAG_IMAGES) && (flags & REWARDITEM_FLAG_IMAGES)) {
		Point2F destPos;
		destPos.x = (real32)(uint32)rewardItem->ImagePosition.x;
		destPos.y = (real32)(uint32)rewardItem->ImagePosition.y;
		Gods98::Image_DisplayScaled(rewardItem->Image, nullptr, &destPos, nullptr);
	}

	if (rewardGlobs.displayImages && (rewardItem->flags & REWARDITEM_FLAG_BOXIMAGES) && (flags & REWARDITEM_FLAG_BOXIMAGES)) {
		Point2F destPos;
		destPos.x = (real32)(uint32)rewardItem->BoxImagePosition.x;
		destPos.y = (real32)(uint32)rewardItem->BoxImagePosition.y;
		Gods98::Image_DisplayScaled(rewardItem->BoxImage, nullptr, &destPos, nullptr);
	}

	if (rewardGlobs.displayFlics && (rewardItem->flags & REWARDITEM_FLAG_FLIC) && (flags & REWARDITEM_FLAG_FLIC)) {
		Area2F destArea;
		if (rewardItem->Flic == nullptr) {
			Gods98::Flic_Setup(rewardItem->FlicName, &rewardItem->Flic, Gods98::FlicUserFlags::FLICDISK);
		}
		destArea.x = (real32)(uint32)rewardItem->FlicPosition.x;
		destArea.y = (real32)(uint32)rewardItem->FlicPosition.y;
		destArea.width = (real32)(uint32)rewardItem->FlicSize.width;
		destArea.height = (real32)(uint32)rewardItem->FlicSize.height;
		if (rewardItem->Flic->currentframe < 35) Gods98::Flic_Animate(rewardItem->Flic, &destArea, TRUE, false);
		else Gods98::Flic_Animate(rewardItem->Flic, &destArea, FALSE, false);
	}

	if (rewardGlobs.displayText) {
		if ((rewardItem->flags & REWARDITEM_FLAG_VALUETEXT) && (flags & REWARDITEM_FLAG_VALUETEXT)) {
			width = Gods98::noinline(Font_GetStringWidth)(rewardItem->Font, rewardItem->valueText);
			Gods98::Font_PrintF(rewardItem->Font, rewardItem->TextPosition.x - (width / 2), rewardItem->TextPosition.y, rewardItem->valueText);
			if ((uint32)rewardType < Reward_Type_Count) {
				width = Gods98::noinline(Font_GetStringWidth)(rewardGlobs.titleFont, textItem->Text);
				Gods98::Font_PrintF(rewardGlobs.titleFont, rewardGlobs.textPos.x - (width / 2), rewardGlobs.textPos.y, textItem->Text);
			}
		}

		if (rewardGlobs.displayText &&
			(((rewardItem->flags & REWARDITEM_FLAG_NAMETEXT) && (flags & REWARDITEM_FLAG_NAMETEXT)) ||
			 ((rewardItem->flags & REWARDITEM_FLAG_NAMETEXT_HALFTRANS) && (flags & REWARDITEM_FLAG_NAMETEXT_HALFTRANS))))
		{
			ColourRGBF ln2, ln1, rc;
			Area2F destArea;

			rc.r = (30.0f / 255.0f);
			rc.g = (30.0f / 255.0f);
			rc.b = (30.0f / 255.0f);
			ln1.r = (60.0f / 255.0f);
			ln1.g = (60.0f / 255.0f);
			ln1.b = (60.0f / 255.0f);
			ln2.r = 0.0f;
			ln2.g = 0.0f;
			ln2.b = 0.0f;

			width = Gods98::noinline(Font_GetStringWidth)(rewardItem->Font, rewardItem->valueText);
			destArea.x = (real32)(sint32)((rewardItem->TextPosition.x - (width / 2)) - 10);
			destArea.y = (real32)(uint32)rewardItem->TextPosition.y;
			destArea.width = (real32)(width + 20);
			destArea.height = (real32)Gods98::Font_GetHeight(rewardItem->Font);
			((DrawBoxFn)ToolTip_DrawBox)(destArea, rc, ln1, ln2, (flags & REWARDITEM_FLAG_NAMETEXT_HALFTRANS));
			Gods98::Font_PrintF(rewardItem->Font, rewardItem->TextPosition.x - (width / 2), rewardItem->TextPosition.y, rewardItem->valueText);

			if ((uint32)rewardType < Reward_Type_Count) {
				width = Gods98::noinline(Font_GetStringWidth)(rewardGlobs.titleFont, textItem->Text);
				destArea.x = (real32)(sint32)((rewardGlobs.textPos.x - (width / 2)) - 10);
				destArea.y = (real32)(uint32)rewardGlobs.textPos.y;
				destArea.width = (real32)(width + 20);
				destArea.height = (real32)Gods98::Font_GetHeight(rewardGlobs.titleFont);
				((DrawBoxFn)ToolTip_DrawBox)(destArea, rc, ln1, ln2, false);
				Gods98::Font_PrintF(rewardGlobs.titleFont, rewardGlobs.textPos.x - (width / 2), rewardGlobs.textPos.y, textItem->Text);
			}
		}
	}
}

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_DrawScore(Reward_Type rewardType);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_HandleButtons(OUT RewardUIState* state, OUT bool32* saved);

// <LegoRR.exe @00462030>
//#define Reward_GotoSaveMenu ((void (__cdecl* )(void))0x004622f0)

/// Original: no SaveData frees on the paths that skip Front_Save_SetSaveData, level index looked up per call.
void __cdecl LegoRR::Reward_GotoSaveMenu(void)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	// The level index is stored in a local before each Front_Save_SetLevelCompleted, and in the arm
	// where it is never used (stock keeps that lookup). Without the local, VC5 gives the level
	// pointer, tutorial flag and reward pointer rotated registers.
	sint32 levelIndex;
	Front_IsMissionSelected();
	const bool32 isTutorial = Front_IsTutorialSelected();
	Front_SaveOptionParameters();
	if (Front_IsFrontEndEnabled()) {
		Front_Save_GetRewardLevel(Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), level->name));
		const sint32 lastSaveNumber = Front_Save_GetSaveNumber();
		SaveData* lastSave = Front_Save_GetCurrentSaveData();
		SaveStruct_18 saveStruct18;
		SaveData copySave;
		Front_Save_CopySaveData(&copySave);
		RewardLevel* rewardLevel = GetRewardLevel();
		if (!isTutorial && Objective_IsObjectiveAchieved()) {
			do {
				Front_RunScreenMenuType(Menu_Screen_Save);
			} while (frontGlobs.saveMenuKeepOpen);

			if (frontGlobs.saveMenuHasSaved == TRUE) {
				if (Front_Save_GetHasNoSaveData()) {
					Front_Save_WriteEmptySaveFiles();
					Front_Save_SetHasNoSaveData(false);
				}
				if (Front_Save_GetCurrentSaveData() != nullptr) {
					if (Front_Save_GetCurrentSaveData() != lastSave && lastSave != nullptr) {
						Front_Save_SetSaveData(&copySave);
						levelIndex = Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), noinline(Lego_GetLevel)()->name);
						Front_Save_SetLevelCompleted(levelIndex);
						Front_Save_SetRewardLevel(Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), level->name), rewardLevel);
						Object_Save_CopyStruct18(&saveStruct18);
						Front_Save_SetSaveStruct18(&saveStruct18);
						Front_Save_WriteCurrentSaveFiles();
					}
					else {
						levelIndex = Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), noinline(Lego_GetLevel)()->name);
						Front_Save_SetLevelCompleted(levelIndex);
						Front_Save_SetRewardLevel(Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), level->name), rewardLevel);
						Object_Save_CopyStruct18(&saveStruct18);
						Front_Save_SetSaveStruct18(&saveStruct18);
						Front_Save_WriteCurrentSaveFiles();
					}
				}
				else {
					levelIndex = Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), noinline(Lego_GetLevel)()->name);
				}
			}
			else {
				Front_Save_SetSaveNumber(lastSaveNumber);
				if (Front_Save_GetCurrentSaveData() != nullptr) {
					levelIndex = Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), noinline(Lego_GetLevel)()->name);
					Front_Save_SetLevelCompleted(levelIndex);
					Front_Save_SetRewardLevel(Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), level->name), rewardLevel);
					Object_Save_CopyStruct18(&saveStruct18);
					Front_Save_SetSaveStruct18(&saveStruct18);
				}
			}
		}
	}
}

// <LegoRR.exe @00462270>
//#define Reward_GotoAdvance ((void (__cdecl* )(void))0x00462530)

void __cdecl LegoRR::Reward_GotoAdvance(void)
{
	const sint32 levelIndex = Front_LevelSet_IndexOf(Front_Levels_GetTutoOrMissions(), noinline(Lego_GetLevel)()->name);

	int wasInvalid = 0;
	const sint32 lastSaveNumber = Front_Save_GetSaveNumber();
	if (lastSaveNumber == -1) {
		// Change to the local save if no save is active.
		Front_Save_SetSaveNumber(5);
		wasInvalid = 1;
	}

	if (noinline(Lego_GetLevel)()->status == LEVELSTATUS_COMPLETE) {
		Front_Save_SetLevelCompleted((uint32)levelIndex);
	}
	Front_Save_SetRewardLevel(levelIndex, GetRewardLevel());

	if (wasInvalid) {
		// This is the first time the local save has been used (or after clearing). So clear all missions first.
		SaveData* localSave = Front_Save_GetSaveDataAt(5);
		if (localSave != nullptr) {
			std::memset(localSave->missionsTable + 1, 0, ((localSave->missionsCount - 1) * sizeof(SaveReward)));

			// Apply the changes again because we just overwrote them with memset.
			if (noinline(Lego_GetLevel)()->status == LEVELSTATUS_COMPLETE) {
				Front_Save_SetLevelCompleted((uint32)levelIndex);
			}
			Front_Save_SetRewardLevel(levelIndex, GetRewardLevel());
		}

		// Write the local save file.
		Front_Save_WriteCurrentSaveFiles();

		// Then reload the local save file.
		Front_Save_ReadSaveFile(5, &frontGlobs.saveData[5], false);
	}

	Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
	
	Front_Save_SetShouldClearUnlockedLevels(false);
}

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_HandleDebugKeys(IN OUT Reward_Type* rewardType, IN OUT RewardUIState* state, IN OUT bool32* finished, IN OUT real32* timer);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_PlayFlic(RewardLevelItem* rewardItem);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_UpdateState(IN OUT Reward_Type* rewardType, IN OUT RewardUIState* state, IN OUT real32* timer);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::Reward_DrawAllValues(IN Reward_Type* rewardType, OUT bool32* finished);

// <LegoRR.exe @00462460>
void __cdecl LegoRR::Reward_PlayFlic(RewardLevelItem* rewardItem)
{
	if ((rewardItem->flags & REWARDITEM_FLAG_FLIC) != REWARDITEM_FLAG_NONE) {
		Gods98::Flic_Close(rewardItem->Flic);
		Gods98::Flic_Setup(rewardItem->FlicName, &rewardItem->Flic, Gods98::FlicUserFlags::FLICDISK);
	}
}

// <LegoRR.exe @00462600>

uint32 __cdecl LegoRR::Reward_DrawAllValues(Reward_Type* rewardType, bool32* finished)
{
	Lego_Level* level;
	RewardLevel* reward;
	Reward_Type type;
	Reward_Type cappedType;
	sint32 off;
	sint32 i;

	level = noinline(Lego_GetLevel)();
	if (level == nullptr) {
		return (uint32)level; // 0, already in eax (original C: plain `return;`)
	}
	reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr) {
		return (uint32)reward; // 0, already in eax
	}

	if ((*rewardType == Reward_Type_Count ||
		(level->status != LEVELSTATUS_COMPLETE && *rewardType == Reward_Score)) &&
		(reward->items[Reward_Score].Flic == nullptr ||
		 rewardGlobs.displayFlics == FALSE ||
		 reward->itemPtr[Reward_Score].Flic->currentframe > 0x21 ||
		 level->status != LEVELSTATUS_COMPLETE))
	{
		*finished = TRUE;
	}

	// The original Reward_Show passes its timer as a 3rd argument, which is passed on to
	// Reward_DrawItem (which ignores it).
	sint32 timerArg = *(sint32*)(&finished + 1);
	i = 0;
	off = 0;
	while (TRUE) {
		type = *rewardType;
		cappedType = type;
		if ((sint32)type >= Reward_Type_Count) {
			cappedType = Reward_Score;
		}
		if (i >= (sint32)cappedType) break;
		((void (__cdecl*)(RewardLevelItem*, RewardItemFlags, Reward_Type, sint32))Reward_DrawItem)
			((RewardLevelItem*)((char*)reward->itemPtr + off), REWARDITEM_FLAG_VALUETEXT, type, timerArg);
		i = i + 1;
		off = off + 0x210;
	}

	Gods98::noinline(Font_GetStringWidth)(rewardGlobs.titleFont, level->FullName);
	return Gods98::noinline(Font_GetStringWidth)(rewardGlobs.titleFont, rewardGlobs.statusMessage);
}

// <LegoRR.exe @00462700>
void __cdecl LegoRR::Reward_LoopUpdate(real32 elapsedSeconds)
{

	Pointer_Update(1.0f);

	Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);
	Pointer_DrawPointer(Gods98::msx(), Gods98::msy());

	Lego_UpdateGameCtrlLeftButtonLast();
	Gods98::INPUT.lClicked = false;

	SFX_Update(elapsedSeconds);

	ToolTip_Update(Gods98::msx(), Gods98::msy(), elapsedSeconds * *(real32*)0x49e6c4 * *(real32*)0x49e6e8);

	Gods98::Main_LoopUpdate(true);
}

// <LegoRR.exe: address not established>
//bool32 __cdecl LegoRR::Reward_LoopBegin(void);

// <LegoRR.exe @00462780>

bool32 __cdecl LegoRR::Reward_LoopBegin(void)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	if (level == nullptr)
		return FALSE;
	RewardLevel* reward = GetRewardLevel2(level->unused_rewardID);
	if (reward == nullptr)
		return FALSE;
	if (rewardGlobs.display != FALSE && reward->Enabled != FALSE) {
		// Input_KeyHit(SPACE) || Input_KeyReleased(SPACE) || Input_KeyIsDown(SPACE)
		while ((Gods98::INPUT.Key_Map[0x39] && (Gods98::INPUT.prevKey_Map[0x39] ^ Gods98::INPUT.Key_Map[0x39])) ||
			   (!Gods98::INPUT.Key_Map[0x39] && (Gods98::INPUT.prevKey_Map[0x39] ^ Gods98::INPUT.Key_Map[0x39])) ||
			   Gods98::INPUT.Key_Map[0x39])
		{
			Gods98::Main_LoopUpdate(TRUE);
		}
		Gods98::INPUT.lClicked = 0;
		SFX_AddToQueue(SFX_MusicLoop, Gods98::SoundMode::Loop);
		return TRUE;
	}
	Reward_GotoAdvance();
	return FALSE;
}

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_UpdateTimers(real32 elapsedGame);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_WallDestroyed(void);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_CavernDiscovered(void);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_RockMonsterGenerated(void);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_RockMonsterDestroyed(void);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_RockMonsterAttacked(void);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_RockMonsterDamageDealt(real32 damage);

// <LegoRR.exe: address not established>
//void __cdecl LegoRR::RewardQuota_MiniFigureDamageTaken(real32 damage);

// <LegoRR.exe: address not established>
/// Allocates a new reward scroll with the given area and scroll speed.

// <LegoRR.exe @00462800>
void __cdecl LegoRR::RewardQuota_UpdateTimers(real32 elapsedGame)
{

	rewardGlobs.current.items[8].countdown = rewardGlobs.current.items[8].countdown - *(real32*)0x49e6bc;

	rewardGlobs.current.items[8].countdownRatio = elapsedGame + rewardGlobs.current.items[8].countdownRatio;
}

// <LegoRR.exe @00462830>
void __cdecl LegoRR::RewardQuota_WallDestroyed(void)
{
	rewardGlobs.current.items[Reward_Diggable].countdown += 1.0f;
}

// <LegoRR.exe @00462850>
void __cdecl LegoRR::RewardQuota_CavernDiscovered(void)
{
	rewardGlobs.current.items[Reward_Caverns].countdown += 1.0f;
}

// <LegoRR.exe @00462870>
void __cdecl LegoRR::RewardQuota_RockMonsterGenerated(void)
{
	rewardGlobs.current.items[Reward_RockMonsters].numGenerated++;
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::RewardQuota_RockMonsterDestroyed(void)
{
	rewardGlobs.current.items[Reward_RockMonsters].numDestroyed++;
}

// <LegoRR.exe @00462890>
void __cdecl LegoRR::RewardQuota_RockMonsterAttacked(void)
{
	rewardGlobs.current.items[Reward_RockMonsters].numAttacked++;
}

// <LegoRR.exe @004628a0>
void __cdecl LegoRR::RewardQuota_RockMonsterDamageDealt(real32 damage)
{
	rewardGlobs.current.items[Reward_RockMonsters].damageTaken += damage;
}

// <LegoRR.exe @004628c0>
void __cdecl LegoRR::RewardQuota_MiniFigureDamageTaken(real32 damage)
{
	rewardGlobs.current.items[Reward_Figures].damageTaken += damage;
}

LegoRR::RewardScroll* __cdecl LegoRR::RewardScroll_Create(OUT RewardScroll** scroll, real32 zero, real32 heightDiv20, real32 width, real32 bottomSubDiv3pt5, real32 scrollSpeed)
{
	RewardScroll* newScroll = static_cast<RewardScroll*>(std::malloc(sizeof(RewardScroll)));
	if (newScroll != nullptr) {
		RewardScrollLabel** table;
		RewardScrollLabel* label;
		std::memset(newScroll, 0, sizeof(RewardScroll));
		table = static_cast<RewardScrollLabel**>(std::malloc(sizeof(RewardScrollLabel*)));
		newScroll->labels = table;
		label = static_cast<RewardScrollLabel*>(std::malloc(sizeof(RewardScrollLabel)));
		table[0] = label;
		std::memset(label, 0, sizeof(RewardScrollLabel));

		newScroll->scrollSpeed = scrollSpeed;
		*(Area2F*)&newScroll->xPos = *(Area2F*)&zero;
		newScroll->yInitial = heightDiv20;
	}
	*scroll = newScroll;
	return newScroll;
}

// <LegoRR.exe @00462960>
/// Frees a reward scroll, its labels and their text.
bool32 __cdecl LegoRR::RewardScroll_Free(IN OUT RewardScroll** scroll)
{
	for (uint32 i = 0; i < (*scroll)->labelCount; i++) {
		if ((*scroll)->labels[i]->text != nullptr) {
			Gods98::Mem_Free((*scroll)->labels[i]->text);
		}
		Gods98::Mem_Free((*scroll)->labels[i]);
	}
	if ((*scroll)->labels != nullptr) {
		Gods98::Mem_Free((*scroll)->labels);
	}
	/// NOTE: Vanilla does not set *scroll to null after freeing it.
	Gods98::Mem_Free(*scroll);
	return true;
}

// <LegoRR.exe @004629d0>
/// Appends a text label to the reward scroll. Returns null when no font is given.
LegoRR::RewardScrollLabel* __cdecl LegoRR::RewardScroll_AddLabel(RewardScroll* scroll, const char* text, Gods98::Font* font, real32 xPos, real32 yPos, RewardScrollLabelFlags labelFlags)
{
	if (font == nullptr)
		return nullptr;

	const uint32 index = scroll->labelCount++;
	scroll->labels = static_cast<RewardScrollLabel**>(Gods98::Mem_ReAlloc(scroll->labels, scroll->labelCount * sizeof(RewardScrollLabel*)));
	scroll->labels[index] = static_cast<RewardScrollLabel*>(Gods98::Mem_Alloc(sizeof(RewardScrollLabel)));
	std::memset(scroll->labels[index], 0, sizeof(RewardScrollLabel));

	scroll->labels[index]->xPos = xPos;
	scroll->labels[index]->yPos = yPos;
	scroll->labels[index]->text = static_cast<char*>(Gods98::Mem_Alloc(std::strlen(text) + 1));
	std::sprintf(scroll->labels[index]->text, "%s", text);
	scroll->labels[index]->mode = REWARDSCROLL_MODE_TEXT;
	scroll->labels[index]->font = font;
	scroll->labels[index]->flags |= labelFlags;
	return scroll->labels[index];
}

// <LegoRR.exe @00462ab0>
/// Sets the extra scroll distance used when wrapping labels around.
void __cdecl LegoRR::RewardScroll_SetWrapDistance(RewardScroll* scroll, real32 curScrollY)
{
	scroll->curScrollY = curScrollY;
}

// <LegoRR.exe @00462ac0>
/// Adds behaviour flags to the reward scroll.
void __cdecl LegoRR::RewardScroll_AddFlags(RewardScroll* scroll, RewardScrollFlags flags)
{
	scroll->flags |= flags;
}

// <LegoRR.exe: address not established>
/// Draws all scroll labels at their scrolled positions, advances the scroll, and handles the debug speed keys.

VC5_SYMPAD_Y(8, 2497);

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00555bd0>
__declspec(selectany) char unused_00555bd0[16] = { 0 };
}
