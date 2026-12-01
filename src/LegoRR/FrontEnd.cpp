// FrontEnd.cpp : 
//

#pragma once

#include "../Gods98/3DSound.h"
#include "../Gods98/Config.h"
#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Images.h"
#include "../Gods98/Input.h"
#include "../Gods98/Movie.h"
#include "../Gods98/Graphics.h"
#include "../Gods98/Main.h"

#include "Lego.h"

#include "Credits.h"
#include "FrontEnd.h"
#include "SFX.h"
#include "HelpWindow.h"
#include "Info.h"
#include "Pointer.h"
#include "ToolTip.h"
#include "ObjectRecall.h"
#include "NERPs.h"
#include "Objective.h"
VC5_SYMPAD_Y(77, 900030);

// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(52, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a1f48>
sint32 g_frontSelectHoverIndex = -1;
// <LegoRR.exe @004a1f4c>
sint32 g_saveMenuSelectedIndex = -1;
// <LegoRR.exe @004a1f50>
sint32 g_saveMenuOverlayState = -1;
// <LegoRR.exe @004a1f54>
sint32 g_saveMenuSelectingIndex = -1;
// <LegoRR.exe @004a1f58>
sint32 g_saveMenuOverwriteResult = -1;
// <LegoRR.exe @004a1f5c>
sint32 g_saveMenuOutputSelectedIndex = -1;
// As a heads up, this IS NOT the array used in GODS98, and seems to exist solely for Rename Input in LRR.
// <LegoRR.exe @004a1f60>
uint32 c_keyCharMap[256] = {
	0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', 0, 0, 0, 0,
	'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', 0, 0, 0, 0, 'a', 's',
	'd', 'f', 'g', 'h', 'j', 'k', 'l', 0, 0, 0, 0, 0, 'z', 'x', 'c', 'v',
	'b', 'n', 'm', 0, 0, 0, 0, 0, 0, ' ', 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, '7', '8', '9', 0, '4', '5', '6', 0, '1',
	'2', '3', '0', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
// <LegoRR.exe @004d78c8>
__declspec(selectany) sint32 s_LevelSelect_NameXs[16] = { 0 };
// <LegoRR.exe @004d7b08>
__declspec(selectany) Gods98::Font* s_LevelSelectNameFonts[16] = { 0 };
// <LegoRR.exe @004d7b48>
__declspec(selectany) char s_FrontLevelSelectNames[15][1024] = { 0 };
// <LegoRR.exe @004db748>
__declspec(selectany) char s_FrontReplaceSpacesBuff[256] = { 0 };
// <LegoRR.exe @004db850>
__declspec(selectany) sint32 s_LevelSelect_NameYs[16] = { 0 };
// <LegoRR.exe @004db890>
__declspec(selectany) Gods98::Image* g_saveMenuImages[5] = { 0 };
// <LegoRR.exe @004db8a8>
__declspec(selectany) uint32 g_saveMenuCompletionPercents[5] = { 0 };
// <LegoRR.exe @004db8bc>
__declspec(selectany) bool32 g_saveMenuOverwriteShowing = { 0 };
// <LegoRR.exe @004db8c0>
__declspec(selectany) bool32 g_saveMenuOverlayPlaying = { 0 };
// <LegoRR.exe @004db8c4>
__declspec(selectany) bool32 g_levelSelectPrinting = { 0 };
// <LegoRR.exe @004db8c8>
__declspec(selectany) Menu* g_saveMenu_UnkNextMenu = { 0 };
// <LegoRR.exe @004db8cc>
__declspec(selectany) Front_Cache* g_ImageCache_NEXT = { 0 };
// <LegoRR.exe @004db8d0>
__declspec(selectany) uint32 s_LevelSelectNameCount = { 0 };
// <LegoRR.exe @004db8d4>
__declspec(selectany) bool32 s_frontMousePressedState = { 0 };
// <LegoRR.exe @004db8dc>
__declspec(selectany) sint32 s_frontTextInputCaretBlinker = { 0 };
// <LegoRR.exe @004db8e0>
__declspec(selectany) Menu* s_FrontOptionsMenu = { 0 };
// <LegoRR.exe @004db8e4>
__declspec(selectany) MenuSet* s_FrontOptionsMenuSet = { 0 };
// <LegoRR.exe @00556fc0>
__declspec(selectany) Front_Globs frontGlobs = { 0 };
}

// Replacement for frontGlobs.rockWipLastUpdateTime, because it stores Main_GetTime() as a float.
static uint32 _rockWipeLastUpdateTimeFixed = 0;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

 // Returns a temporary string buffer. Or str if the temporary buffer is too small.
// <LegoRR.exe @004102b0>
const char* __cdecl LegoRR::Front_Util_ReplaceTextSpaces(const char* str)
{
	if (std::strlen(str) >= _countof(s_FrontReplaceSpacesBuff))
		return str;

	std::strcpy(s_FrontReplaceSpacesBuff, str);

	const uint32 count = _countof(s_FrontReplaceSpacesBuff);

	for (uint32 i = 0; i < count; i++) {
		if (s_FrontReplaceSpacesBuff[i] == '_')
			s_FrontReplaceSpacesBuff[i] = ' ';
	}
	return s_FrontReplaceSpacesBuff;
}

// <LegoRR.exe @00410320>
void __cdecl LegoRR::Front_LevelSelect_LevelNamePrintF(Gods98::Font* font, sint32 x, sint32 y, const char* msg, ...)
{
	if (msg == nullptr) {
		for (uint32 i = 0; i < s_LevelSelectNameCount; i++) {
			
			Gods98::Font_PrintF(s_LevelSelectNameFonts[i], s_LevelSelect_NameXs[i], s_LevelSelect_NameYs[i],
								s_FrontLevelSelectNames[i]);
		}
		s_LevelSelectNameCount = 0;
	}
	else if (s_LevelSelectNameCount < 15) {
		std::va_list argptr;
		va_start(argptr, msg);
		std::vsprintf(s_FrontLevelSelectNames[s_LevelSelectNameCount], msg, argptr);
		va_end(argptr);

		s_LevelSelect_NameXs[s_LevelSelectNameCount] = x;
		s_LevelSelect_NameYs[s_LevelSelectNameCount] = y;
		s_LevelSelectNameFonts[s_LevelSelectNameCount] = font;
		s_LevelSelectNameCount++;
	}
}

// <LegoRR.exe @004103d0>
void __cdecl LegoRR::Front_Callback_TriggerPlayCredits(void)
{
	Credits_Play(legoGlobs.CreditsTextFile, legoGlobs.fontCredits, legoGlobs.CreditsBackAVI);
}

// <LegoRR.exe @004103f0>
void __cdecl LegoRR::Front_RockWipe_Play(void)
{
	if (frontGlobs.rockWipeAnim != nullptr) {

		frontGlobs.rockWipeFlags |= ROCKWIPE_FLAG_ANIMATING;
		frontGlobs.rockWipeFlags |= ROCKWIPE_FLAG_NOINPUT;

		frontGlobs.rockWipeTimer = 0.0f;

		frontGlobs.rockWipeLastUpdateTime = (real32)Gods98::Main_GetTime();

		SFX_AddToQueue(SFX_RockWipe, Gods98::SoundMode::Once);
	}
}

// <LegoRR.exe @00410440>
void __cdecl LegoRR::Front_RockWipe_Stop(void)
{
	frontGlobs.rockWipeFlags &= ~(ROCKWIPE_FLAG_ANIMATING|ROCKWIPE_FLAG_NOINPUT);
}

// <LegoRR.exe @00410450>
LegoRR::Front_Cache* __cdecl LegoRR::Front_Cache_FindByName(const char* filename)
{
	for (Front_Cache* cache = g_ImageCache_NEXT; cache != nullptr; cache = cache->next) {
		if (::_stricmp(filename, cache->path) == 0) {
			return cache;
		}
	}
	return nullptr;
}

// <LegoRR.exe @00410490>

LegoRR::Front_Cache* __cdecl LegoRR::Front_Cache_Create(const char* filename)
{
	if (filename == nullptr || *filename == '\0') {
		return nullptr;
	}
	Front_Cache* cache = Front_Cache_FindByName(filename);
	if (cache == nullptr) {
		cache = (Front_Cache*)Gods98::Mem_Alloc(sizeof(Front_Cache));
		cache->path = (char*)Gods98::Mem_Alloc(std::strlen(filename) + 1);
		std::strcpy(cache->path, filename);
		cache->next = g_ImageCache_NEXT;
		cache->image = nullptr;
		cache->font = nullptr;
		g_ImageCache_NEXT = cache;
		return cache;
	}
	return cache;
}

// <LegoRR.exe @00410520>
Gods98::Image* __cdecl LegoRR::Front_Cache_LoadImage(const char* filename)
{
	if (filename != nullptr && *filename != '\0') {
		Front_Cache* cache = Front_Cache_Create(filename);
		if (cache->image == nullptr) {
			cache->image = Gods98::Image_LoadBMP(filename);
		}
		return cache->image;
	}
	return nullptr;
}

// <LegoRR.exe @00410560>
Gods98::Font* __cdecl LegoRR::Front_Cache_LoadFont(const char* filename)
{
	if (filename != nullptr && *filename != '\0') {
		Front_Cache* cache = Front_Cache_Create(filename);
		if (cache->font == nullptr) {
			cache->font = Gods98::Font_Load(filename);
		}
		return cache->font;
	}
	return nullptr;
}

// Same as `Gods98::Util_StrCpy`, but with null checks.
// <LegoRR.exe @004105a0>
char* __cdecl LegoRR::Front_Util_StrCpy(const char* str)
{
	if (str == nullptr)
		return nullptr;

	char* newString = (char*)Gods98::Mem_Alloc(std::strlen(str) + 1);
	if (newString == nullptr)
		return nullptr;

	std::strcpy(newString, str);
	return newString;
}

// <LegoRR.exe @004105f0>
LegoRR::MenuItem_SelectData* __cdecl LegoRR::Front_MenuItem_CreateSelect(IN sint32* valuePtr, const char* string1, const char* string2, sint32 x2, sint32 y2,
																		 sint32 selItemHeight, sint32 scrollCount, sint32 xString1, sint32 yString1, sint32 xString2,
																		 sint32 yString2, sint32 field50, MenuItem_SelectCallback callback,
																		 OPTIONAL Menu* nextMenu)
{
	MenuItem_SelectData* selectData = (MenuItem_SelectData*)Gods98::Mem_Alloc(sizeof(MenuItem_SelectData));
	std::memset(selectData, 0, sizeof(MenuItem_SelectData));

	selectData->string1 = Front_Util_StrCpy(string1);
	selectData->string2 = Front_Util_StrCpy(string2);

	selectData->valuePtr = valuePtr;
	selectData->x2 = x2;
	selectData->y2 = y2;
	selectData->selItemHeight = selItemHeight;
	selectData->scrollCount = scrollCount;
	selectData->xString1 = xString1;
	selectData->yString1 = yString1;
	selectData->xString2 = xString2;
	selectData->yString2 = yString2;
	selectData->field_50 = field50;
	selectData->callback = callback;
	selectData->scrollStart = 0;
	selectData->nextMenu = nextMenu;
	return selectData;
}

// <LegoRR.exe @00410690>
void __cdecl LegoRR::Front_MenuItem_FreeSelect(MenuItem_SelectData* selectData)
{
	if (selectData != nullptr) {
		if (selectData->string1 != nullptr) {
			Gods98::Mem_Free(selectData->string1);
		}

		if (selectData->string2 != nullptr) {
			Gods98::Mem_Free(selectData->string2);
		}

		if (selectData->selItemList != nullptr) {
			for (sint32 i = 0; i < selectData->selItemCount; i++) {

				if (selectData->selItemList[i].flags & SELECTITEM_FLAG_HASBANNER) {

					Gods98::Mem_Free(selectData->selItemList[i].banner);
				}
				else if (selectData->selItemList[i].flags & SELECTITEM_FLAG_HASIMAGE) {

					for (uint32 j = 0; j < 3; j++) {
						Gods98::Image_Remove(selectData->selItemList[i].images[j]);
					}
				}
			}
			Gods98::Mem_Free(selectData->selItemList);
		}
		Gods98::Mem_Free(selectData);
	}
}

// <LegoRR.exe @00410a10>
LegoRR::MenuItem_CycleData* __cdecl LegoRR::Front_MenuItem_CreateCycle(uint32 count, IN sint32* valuePtr, sint32 x2, sint32 y2, MenuItem_CycleCallback callback)
{
	MenuItem_CycleData* cycleData = (MenuItem_CycleData*)Gods98::Mem_Alloc(sizeof(MenuItem_CycleData));
	if (cycleData == nullptr)
		return nullptr;

	cycleData->nameList = (char**)Gods98::Mem_Alloc(count * sizeof(char*));
	if (cycleData->nameList == nullptr) {
		Front_MenuItem_FreeCycle(cycleData);
		return nullptr;
	}

	std::memset(cycleData->nameList, 0, count * sizeof(char*));

	cycleData->cycleCount = count;
	cycleData->nameCount = 0;
	cycleData->valuePtr = valuePtr;
	cycleData->x2 = x2;
	cycleData->y2 = y2;
	cycleData->callback = callback;
	return cycleData;
}

// <LegoRR.exe @00410aa0>
void __cdecl LegoRR::Front_MenuItem_AddCycleName(MenuItem_CycleData* cycleData, const char* name)
{
	if (cycleData && cycleData->nameList && (sint32)cycleData->nameCount < (sint32)cycleData->cycleCount) {

		cycleData->nameList[cycleData->nameCount] = Front_Util_StrCpy(name);

		if (cycleData->nameList[cycleData->nameCount] != nullptr) {
			cycleData->nameCount++;
		}
	}
}

// <LegoRR.exe @00410ae0>
void __cdecl LegoRR::Front_MenuItem_FreeCycle(MenuItem_CycleData* cycleData)
{
	if (cycleData != nullptr) {
		if (cycleData->nameList != nullptr) {
			for (sint32 i = 0; i < (sint32)cycleData->nameCount; i++) {

				if (cycleData->nameList[i] != nullptr) {
					Gods98::Mem_Free(cycleData->nameList[i]);
				}
			}
			Gods98::Mem_Free(cycleData->nameList);
		}
		Gods98::Mem_Free(cycleData);
	}
}

// <LegoRR.exe @00410b60>
LegoRR::MenuItem_TriggerData* __cdecl LegoRR::Front_MenuItem_CreateTrigger(IN bool32* valuePtr, bool32 end, MenuItem_TriggerCallback callback)
{
	MenuItem_TriggerData* triggerData = (MenuItem_TriggerData*)Gods98::Mem_Alloc(sizeof(MenuItem_TriggerData));
	if (triggerData == nullptr)
		return nullptr;

	triggerData->valuePtr = valuePtr;
	triggerData->end = end;
	triggerData->callback = callback;
	return triggerData;
}

// <LegoRR.exe @00410b90>
LegoRR::MenuItem_RealSliderData* __cdecl LegoRR::Front_MenuItem_CreateRealSlider(IN real32* valuePtr, real32 valueMin, real32 valueMax, real32 step,
																				 sint32 x2, sint32 y2, MenuItem_RealSliderCallback callback)
{
	if (valueMax <= valueMin)
		return nullptr;

	MenuItem_RealSliderData* realSliderData = (MenuItem_RealSliderData*)Gods98::Mem_Alloc(sizeof(MenuItem_RealSliderData));
	if (realSliderData == nullptr)
		return nullptr;

	realSliderData->valuePtr = valuePtr;
	realSliderData->valueMin = valueMin;
	realSliderData->valueMax = valueMax;
	realSliderData->valueStep = step;
	realSliderData->x2 = x2;
	realSliderData->y2 = y2;
	realSliderData->callback = callback;
	return realSliderData;
}

// <LegoRR.exe @00410bf0>
LegoRR::MenuItem_SliderData* __cdecl LegoRR::Front_MenuItem_CreateSlider(IN sint32* valuePtr, sint32 valueMin, sint32 valueMax, sint32 x2, sint32 y2,
																		 MenuItem_SliderCallback callback, Gods98::Image* offBarImage, Gods98::Image* onBarImage,
																		 Gods98::Image* leftCapImage, Gods98::Image* rightCapImage, Gods98::Image* loPlusImage,
																		 Gods98::Image* loMinusImage, Gods98::Image* hiPlusImage, Gods98::Image* hiMinusImage)
{
	if (valueMax <= valueMin)
		return nullptr;

	MenuItem_SliderData* sliderData = (MenuItem_SliderData*)Gods98::Mem_Alloc(sizeof(MenuItem_SliderData));
	if (sliderData == nullptr)
		return nullptr;

	sliderData->valuePtr = valuePtr;
	sliderData->x2 = x2;
	sliderData->y2 = y2;
	sliderData->callback = callback;
	sliderData->imageBarOff = offBarImage;
	sliderData->imageBarOn = onBarImage;
	sliderData->imageCapLeft = leftCapImage;
	sliderData->imageCapRight = rightCapImage;
	sliderData->imagePlusLo = loPlusImage;
	sliderData->imageMinusLo = loMinusImage;
	sliderData->valueMin = valueMin;
	sliderData->valueMax = valueMax;
	sliderData->imagePlusHi = hiPlusImage;
	sliderData->imageMinusHi = hiMinusImage;
	return sliderData;
	
}

// <LegoRR.exe @00410c70>

void __cdecl LegoRR::Front_MenuItem_FreeMenuItem(MenuItem* menuItem)
{
	void __cdecl vcm_0040f7b0(void*);  // Front_MenuItem_FreeTextInput, FreeTrigger, FreeSlider, FreeRealSlider are folded into freeNonNull (0x40f6e0)
	void __cdecl freeNonNull(void*);
	void __cdecl _freeNonNull(void*);
	void __cdecl __freeNonNull(void*);

	if (menuItem != nullptr) {
		if (menuItem->banner != nullptr) {
			Gods98::Mem_Free(menuItem->banner);
		}

		// NOTE: All of these functions check for non-null.
		switch (menuItem->itemType) {
		case MenuItem_Type_Cycle:
			Front_MenuItem_FreeCycle(menuItem->itemData.cycle);
			break;
		case MenuItem_Type_TextInput:
			vcm_0040f7b0(menuItem->itemData.textInput);
			break;
		case MenuItem_Type_Trigger:
			freeNonNull(menuItem->itemData.trigger);
			break;
		case MenuItem_Type_Slider:
			_freeNonNull(menuItem->itemData.slider);
			break;
		case MenuItem_Type_RealSlider:
			__freeNonNull(menuItem->itemData.realSlider);
			break;
		case MenuItem_Type_Next:
			// No itemData allocation for nextData, just a pointer to the menu to go to.
			break;
		case MenuItem_Type_Select:
			Front_MenuItem_FreeSelect(menuItem->itemData.select);
			break;
		}

		/// FIXME: Remove imageLo and imageHi if non-null.

		Gods98::Mem_Free(menuItem);
	}
}

// <LegoRR.exe @00410d50>
LegoRR::MenuItem* __cdecl LegoRR::Front_MenuItem_CreateBannerItem(const char* banner, Gods98::Font* loFont, Gods98::Font* hiFont, sint32 x1, sint32 y1,
																  MenuItem_Type itemType, bool32 centered, void* itemData, bool32 notInTuto)
{
	if (banner == nullptr)
		return nullptr;

	MenuItem* menuItem = (MenuItem*)Gods98::Mem_Alloc(sizeof(MenuItem));
	if (menuItem == nullptr)
		return nullptr;

	std::memset(menuItem, 0, sizeof(MenuItem));

	menuItem->length = std::strlen(banner);
	menuItem->banner = Front_Util_StrCpy(banner);
	menuItem->fontLo = loFont;
	menuItem->fontHi = hiFont;

	menuItem->itemType = itemType;
	menuItem->itemData.data = itemData;
	menuItem->x1 = x1;
	menuItem->y1 = y1;

	menuItem->notInTuto = notInTuto;

	if (centered && loFont != nullptr && hiFont != nullptr) {
		menuItem->centerOffLo = -(sint32)(Gods98::noinline(Font_GetStringWidth)(loFont, banner) / 2);
		menuItem->centerOffHi = -(sint32)(Gods98::noinline(Font_GetStringWidth)(hiFont, banner) / 2);
	}
	else {
		menuItem->centerOffLo = 0;
		menuItem->centerOffHi = 0;
	}
	return menuItem;
}

// <LegoRR.exe @00410e20>

LegoRR::MenuItem* __cdecl LegoRR::Front_MenuItem_CreateImageItem(const char* banner, Gods98::Font* loFont, Gods98::Font* hiFont, const char* loImageName, const char* hiImageName,
																 sint32 x1, sint32 y1, MenuItem_Type itemType, bool32 centered, const char* toolTipName, void* itemData)
{
	if (banner == nullptr)
		return nullptr;

	MenuItem* menuItem = (MenuItem*)Gods98::Mem_Alloc(sizeof(MenuItem));
	if (menuItem == nullptr)
		return nullptr;

	std::memset(menuItem, 0, sizeof(MenuItem));

	menuItem->length = std::strlen(banner);
	menuItem->banner = Front_Util_StrCpy(banner);
	menuItem->fontLo = loFont;
	menuItem->fontHi = hiFont;

	menuItem->imageLo = Gods98::Image_LoadBMPScaled(loImageName, 0, 0);
	if (menuItem->imageLo != nullptr) {

		menuItem->imageHi = Gods98::Image_LoadBMPScaled(hiImageName, 0, 0);
		// Function does not fail when imageHi is not loaded.
		if (menuItem->imageHi != nullptr) {
			menuItem->isImageItem = true;
		}

		menuItem->itemType = itemType;
		menuItem->itemData.data = itemData;
		menuItem->x1 = x1;
		menuItem->y1 = y1;

		if (!ToolTip_GetType(toolTipName, &menuItem->toolTipType)) {
			menuItem->toolTipType = ToolTip_Null;
		}

		Gods98::Image* lo;
		Gods98::Image* hi;
		if (centered && (lo = menuItem->imageLo) != nullptr && (hi = menuItem->imageHi) != nullptr) {
			menuItem->centerOffLo = -(int)((uint32)Gods98::Image_GetWidth(lo) >> 1);
			menuItem->centerOffHi = -(int)((uint32)Gods98::Image_GetWidth(hi) >> 1);
		}
		else {
			menuItem->centerOffLo = 0;
			menuItem->centerOffHi = 0;
		}
		return menuItem;
	}

	return nullptr;
}

// <LegoRR.exe @00410f30>
void __cdecl LegoRR::Front_Menu_FreeMenu(Menu* menu)
{
	if (menu != nullptr) {
		if (menu->title != nullptr) {
			Gods98::Mem_Free(menu->title);
		}
		if (menu->fullName != nullptr) {
			Gods98::Mem_Free(menu->fullName);
		}

		/// FIX APPLY: Move `Mem_Free(menu->items)` after freeing individual item elements.
		/// SANITY: Null-check items before looping through them.
		if (menu->items != nullptr) {

			Gods98::Mem_Free(menu->items);
		}

			for (sint32 i = 0; i < menu->itemCount; i++) {
				if (menu->items[i] != nullptr) {
					Front_MenuItem_FreeMenuItem(menu->items[i]);
				}
			}

		if (menu->menuImage != nullptr) {
			Gods98::Image_Remove(menu->menuImage);
		}

		Gods98::Mem_Free(menu);
	}
}

// <LegoRR.exe @00410fb0>
bool32 __cdecl LegoRR::Front_Menu_LoadMenuImage(Menu* menu, const char* filename, bool32 light)
{
	char* stringParts[4];
	char buff[1024];

	stringParts[0] = nullptr;
	stringParts[1] = nullptr;
	stringParts[2] = nullptr;
	stringParts[3] = nullptr;

	if (filename == nullptr) {
		return false;
	}

	std::strcpy(buff, filename);

	uint32 numParts = Gods98::Util_Tokenise(buff, stringParts, ":");

	if (numParts >= 3) {
		menu->flags |= MENU_FLAG_HASPOSITION;
		menu->currPosition.x = (real32)std::atof(stringParts[1]);
		menu->currPosition.y = (real32)std::atof(stringParts[2]);
	}

	if (light != 0) {
		menu->menuImage = Front_Cache_LoadImage(stringParts[0]);
		if ((menu->menuImage != nullptr) && (numParts == 4)) {
			int transBool = std::atoi(stringParts[3]);
			if (transBool == 1) {
				Gods98::Image_SetPenZeroTrans(menu->menuImage);
			}
		}
		return (menu->menuImage != nullptr);
	}

	menu->menuImageDark = Front_Cache_LoadImage(stringParts[0]);
	if ((menu->menuImageDark != nullptr) && (numParts == 4)) {
		int transBool = std::atoi(stringParts[3]);
		if (transBool == 1) {
			Gods98::Image_SetupTrans(menu->menuImageDark, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
	return (menu->menuImageDark != nullptr);
}

// <LegoRR.exe @00411100>

LegoRR::Menu* __cdecl LegoRR::Front_Menu_CreateMenu(const char* title, const char* fullName, Gods98::Font* menuFont, sint32 positionX, sint32 positionY, bool32 autoCenter, bool32 displayTitle, sint32 centerX, bool32 canScroll, char* anchored_str)
{
	char* stringParts[100];
	Menu* menu = (Menu*)Gods98::Mem_Alloc(sizeof(Menu));
	if (menu == nullptr)
		return nullptr;

	std::memset(menu, 0, sizeof(Menu));

	menu->title = Front_Util_StrCpy(title);
	menu->fullName = Front_Util_StrCpy(fullName);

	if (menu->title == nullptr)
		return nullptr;

	if (menu->fullName == nullptr)
		return nullptr;

	menu->titleLength = std::strlen(title);

	menu->items = (MenuItem**)Gods98::Mem_Alloc(15 * sizeof(MenuItem*));
	if (menu->items == nullptr) {
		Front_Menu_FreeMenu(menu);
		return nullptr;
	}

	menu->menuFont = menuFont;
	menu->position.x = positionX;
	menu->position.y = positionY;
	menu->autoCenter = autoCenter;
	menu->itemCapacity = 15;
	menu->itemCount = 0;
	menu->itemFocus = 0;
	menu->closed = false;
	menu->centerX = centerX;
	menu->displayTitle = displayTitle;
	menu->flags = (canScroll ? MENU_FLAG_CANSCROLL : MENU_FLAG_NONE);

	if (anchored_str != nullptr) {
		menu->anchored = true;
		Gods98::Util_Tokenise(anchored_str, stringParts, ":");
		menu->anchoredPosition.x = std::atoi(stringParts[0]);
		menu->anchoredPosition.y = std::atoi(stringParts[1]);
	}

	return menu;
}

// <LegoRR.exe @00411260>
bool32 __cdecl LegoRR::Front_Menu_AddMenuItem(Menu* menu, MenuItem* menuItem)
{

	if ((menuItem == nullptr) || (menu == nullptr)) {
		return false;
	}

	if (menu->itemCount == menu->itemCapacity) {
		MenuItem** newMenuItems;

		if (menu->items == nullptr) {
			newMenuItems = (MenuItem**)Gods98::Mem_Alloc((menu->itemCapacity + 15) * sizeof(MenuItem*));
		}
		else {
			newMenuItems = (MenuItem**)Gods98::Mem_ReAlloc(menu->items, (menu->itemCapacity + 15) * sizeof(MenuItem*));
		}
		if (newMenuItems == nullptr) {
			return false;
		}

		menu->items = newMenuItems;
		menu->itemCapacity += 15;
	}

	menu->items[menu->itemCount] = menuItem;
	menu->itemCount++;

	return true;
}

// <LegoRR.exe @004112e0>
bool32 __cdecl LegoRR::Front_Maths_IsPointInsideRect(sint32 ptX, sint32 ptY, sint32 rcX, sint32 rcY, sint32 rcWidth, sint32 rcHeight)
{
	return (ptX >= rcX && ptX <= rcX + rcWidth) &&
		   (ptY >= rcY && ptY <= rcY + rcHeight);
}

// <LegoRR.exe @00411320>
bool32 __cdecl LegoRR::Front_Maths_IsPointInsideRectCentered(sint32 ptX, sint32 ptY, sint32 rcX, sint32 rcY, sint32 rcWidth, sint32 rcHeight, bool32 shouldCenterX)
{
	sint32 offset;
	
	if (shouldCenterX != 0) {
		offset = -(rcWidth / 2);
	}
	else {
		offset = 0;
	}
	
	return Front_Maths_IsPointInsideRect(ptX, ptY, offset + rcX, rcY, rcWidth, rcHeight);
}

// <LegoRR.exe @00411360>

sint32 __cdecl LegoRR::Front_MenuItem_Select_TestStringCollision(Menu* menu, MenuItem* menuItem, MenuItem_SelectData* selectData)
{
	// Stock form: every test uses the centred rect check with centring off, the string width is
	// measured before the font height, and the sums are accumulated in stock's order.
	sint32 width1, height;
	if (menuItem->fontHi != nullptr) {
		width1 = (sint32)Gods98::noinline(Font_GetStringWidth)(menuItem->fontHi, selectData->string1);
		height = (sint32)Gods98::Font_GetHeight(menuItem->fontHi);
	}
	else {
		width1 = 0;
		height = 0;
	}
	if (Front_Maths_IsPointInsideRectCentered(Gods98::msx(), Gods98::msy(),
											  selectData->xString1 + menu->position.x,
											  selectData->yString1 + menu->position.y, width1, height, false))
	{
		return -2;
	}

	sint32 width2;
	if (menuItem->fontHi != nullptr) {
		width2 = (sint32)Gods98::noinline(Font_GetStringWidth)(menuItem->fontHi, selectData->string2);
	}
	else {
		width2 = 0;
	}
	if (Front_Maths_IsPointInsideRectCentered(Gods98::msx(), Gods98::msy(),
											  selectData->xString2 + menu->position.x,
											  selectData->yString2 + menu->position.y, width2, height, false))
	{
		return -3;
	}

	for (sint32 i = 0; i < selectData->scrollCount; i++) {
		if ((selectData->scrollStart + i) >= (sint32)selectData->selItemCount) {
			break;
		}
		if (selectData->selItemList[selectData->scrollStart + i].flags & SELECTITEM_FLAG_ENABLED) {
			if (Front_Maths_IsPointInsideRectCentered(Gods98::msx(), Gods98::msy(),
					menuItem->x1 + selectData->x2 + selectData->selItemList[selectData->scrollStart + i].frontEndX + frontGlobs.scrollOffset.x + menu->position.x,
					selectData->selItemHeight * i + menuItem->y1 + selectData->y2 + selectData->selItemList[selectData->scrollStart + i].frontEndY + frontGlobs.scrollOffset.y + menu->position.y,
					(sint32)selectData->widths[MenuItem_SelectImage_Light][selectData->scrollStart + i],
					(sint32)selectData->heights[MenuItem_SelectImage_Light][selectData->scrollStart + i],
					menu->autoCenter))
			{
				return selectData->scrollStart + i;
			}
		}
	}
	return -1;
}

VC5_SYMPAD_Y(5, 1231); // symbol-counter phase after the stock-form TestStringCollision body
// <LegoRR.exe @004114f0>

bool32 __cdecl LegoRR::Front_Menu_IsLevelItemUnderMouse(Menu* menu, sint32 itemIndex)
{
	if (itemIndex < menu->itemCount) {
		MenuItem* menuItem = menu->items[itemIndex];
		if (menuItem->itemType == MenuItem_Type_Select) {
			sint32 selIndex = Front_MenuItem_Select_TestStringCollision(menu, menuItem, menuItem->itemData.select);
			return (selIndex != -1);
		}
	}
	return false;
}

// itemIndex is not assigned on failure.
// <LegoRR.exe @00411790>

bool32 __cdecl LegoRR::Front_Menu_FindItemUnderMouse(Menu* menu, OUT sint32* itemIndex)
{
	sint32 index;
	sint32 rcHeight;
	sint32 rcWidth;
	sint32 rcY;
	sint32 rcX;
	bool32 found;
	
	index = 0;
	rcX = 0;
	rcY = 0;
	rcWidth = 0;
	rcHeight = 0;
	found = 0;
	while (true) {
		if (!Front_Menu_GetItemBounds(menu, index, &rcX, &rcY, &rcWidth, &rcHeight)) {
			found = Front_Menu_IsLevelItemUnderMouse(menu, index);
			if (found == 0) {
				return FALSE;
			}
		}
		if (found != 0) {
			break;
		}
		if (Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(), rcX, rcY, rcWidth, rcHeight) != 0) {
			break;
		}
		index = index + 1;
	}
	if (itemIndex != (sint32*)0) {
		*itemIndex = index;
	}
	return TRUE;
}

// <LegoRR.exe @00411840>
bool32 __cdecl LegoRR::Front_GetMousePressedState(void)
{
	bool32 result;
	
	if ((Gods98::mslb() != 0) || (result = true, s_frontMousePressedState != true)) {
		result = false;
	}
	s_frontMousePressedState = Gods98::mslb();
	return result;
}

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(32, 900873);

bool32 __cdecl LegoRR::Front_MenuItem_SliderHandleInput(Menu* menu, MenuItem* menuItem, MenuItem_SliderData* sliderData)
{
	// HARDCODED DIMENSIONS!!! See also: Front_Menu_GetItemBounds, Front_MenuItem_DrawSlider

	const sint32 sliderX = menu->position.x + sliderData->x2 + menuItem->x1;
	const sint32 sliderY = menu->position.y + menuItem->y1 + sliderData->y2;

	// Check collisions with the slider bar.
	if (Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(), sliderX, sliderY, 100, 20)) {
		// Convert range from pixel units to [min,max] range.
		real32 value = ((real32)Gods98::msx() - sliderX) * 0.01f;

		if (value > 1.0f) {
			value = 1.0f;
		}
		if (value < 0.0f) {
			value = 0.0f;
		}

		*sliderData->valuePtr = (sint32)((sliderData->valueMax - sliderData->valueMin) * value);

		return true;
	}

	// Check collisions with the slider plus/minute buttons.
	if (sliderData->imageMinusLo != nullptr && sliderData->imagePlusLo != nullptr

		) {

		if (Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(),
										  (sliderX - Gods98::Image_GetWidth(sliderData->imageMinusLo)) - 4, sliderY,
										  Gods98::Image_GetWidth(sliderData->imageMinusLo),
										  Gods98::Image_GetHeight(sliderData->imageMinusLo)))
		{
			if (*sliderData->valuePtr > sliderData->valueMin) {
				*sliderData->valuePtr -= 1;
				return true;
			}
		}
		else {
			if (!Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(),
											   Gods98::Image_GetWidth(sliderData->imageCapRight) + 104 + sliderX, sliderY,
											   Gods98::Image_GetWidth(sliderData->imagePlusLo),
											   Gods98::Image_GetHeight(sliderData->imagePlusLo)))
			{
				return false;
			}
			if (*sliderData->valuePtr < sliderData->valueMax) {
				*sliderData->valuePtr += 1;
			}
		}
		return true;
	}

	return false;
}

// <LegoRR.exe @004119d0>

bool32 __cdecl LegoRR::Front_MenuItem_CheckNotInTutoAnyTutorialFlags(MenuItem* menuItem)
{
	sint32 __cdecl NERPFunc__GetTutorialFlags(sint32* stack);
	if (menuItem != nullptr && menuItem->notInTuto) {
		if (NERPFunc__GetTutorialFlags(nullptr) != TUTORIAL_FLAG_NONE) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe: address not established>

// Stock key-press test: current down and changed since the previous frame.
#define UMI_KEYPRESSED(k) (Gods98::INPUT.Key_Map[(k)] && (Gods98::INPUT.prevKey_Map[(k)] ^ Gods98::INPUT.Key_Map[(k)]))
#undef UMI_KEYPRESSED

// See Keys enum
// <LegoRR.exe: no separate copy>
uint32 __cdecl LegoRR::Front_Input_GetKeyCharacter(uint32 diKey)
{
	return c_keyCharMap[diKey];
}

// valueIndex == (value - valueMin);
// valueRange == (valueMax - valueMin);
// <LegoRR.exe @00411f10>
void __cdecl LegoRR::Front_MenuItem_DrawSlider(MenuItem_SliderData* sliderData, uint32 x, uint32 y, sint32 valueIndex, uint32 valueRange)
{
	// HARDCODED DIMENSIONS!!! See also: Front_Menu_GetItemBounds, Front_MenuItem_SliderHandleInput
	Point2F destPos;
	Area2F src;

	src.x = 0.0f;
	src.y = 0.0f;
	src.height = 20.0f;
	src.width = (real32)((uint32)(valueIndex * 100) / valueRange);
	destPos.x = (real32)x;
	destPos.y = (real32)y;
	Gods98::Image_DisplayScaled(sliderData->imageBarOn, &src, &destPos, nullptr);

	src.x = (real32)((uint32)(valueIndex * 100) / valueRange);
	src.y = 0.0f;
	src.width = 100.0f - (real32)((uint32)(valueIndex * 100) / valueRange);
	src.height = 20.0f;
	destPos.x = (real32)x + (real32)((uint32)(valueIndex * 100) / valueRange);
	destPos.y = (real32)y;
	Gods98::Image_DisplayScaled(sliderData->imageBarOff, &src, &destPos, nullptr);

	if (sliderData->imageCapLeft != nullptr) {
		destPos.x = (real32)x;
		destPos.y = (real32)y;
		Gods98::Image_Display(sliderData->imageCapLeft, &destPos);
	}
	if (sliderData->imageCapRight != nullptr) {
		destPos.x = (real32)x + 100.0f;
		destPos.y = (real32)y;
		Gods98::Image_Display(sliderData->imageCapRight, &destPos);
	}

	if (sliderData->imageMinusLo != nullptr && sliderData->imageMinusHi != nullptr) {
		destPos.x = (real32)x - (real32)(Gods98::Image_GetWidth(sliderData->imageMinusLo) + 4);
		destPos.y = (real32)y;
		if (Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(), (sint32)destPos.x, (sint32)destPos.y,
										  Gods98::Image_GetWidth(sliderData->imageMinusLo),
										  Gods98::Image_GetHeight(sliderData->imageMinusLo)))
		{
			Gods98::Image_Display(sliderData->imageMinusHi, &destPos);
		}
		else {
			Gods98::Image_Display(sliderData->imageMinusLo, &destPos);
		}
	}
	if (sliderData->imagePlusLo != nullptr && sliderData->imagePlusHi != nullptr) {
		destPos.x = ((real32)Gods98::Image_GetWidth(sliderData->imageCapRight) + (real32)x) + 104.0f;
		destPos.y = (real32)y;
		if (Front_Maths_IsPointInsideRect(Gods98::msx(), Gods98::msy(), (sint32)destPos.x, (sint32)destPos.y,
										  Gods98::Image_GetWidth(sliderData->imagePlusLo),
										  Gods98::Image_GetHeight(sliderData->imagePlusLo)))
		{
			Gods98::Image_Display(sliderData->imagePlusHi, &destPos);
		}
		else {
			Gods98::Image_Display(sliderData->imagePlusLo, &destPos);
		}
	}
}

// <LegoRR.exe @00412170>
uint32 __cdecl LegoRR::Front_Menu_GetOverlayCount(Menu* menu)
{
	uint32 count = 0;
	for (MenuOverlay* overlay = menu->overlays; overlay != nullptr; overlay = overlay->previous) {
		count++;
	}
	return count;
}

// <LegoRR.exe @00412190>

bool32 __cdecl LegoRR::Front_Menu_ShouldRandomPlay(void)
{
	VC5_SYMPAD_Y(1, 2246);
	sint32 r = Gods98::Maths_RandInt32() % 400;
	return (r == 0);
}

// <LegoRR.exe @004121b0>

void __cdecl LegoRR::Front_Menu_UpdateOverlays(Menu* menu)
{
	if (frontGlobs.overlayImageOrFlic.flic != nullptr) {
		Area2F destArea;
		const uint32 width = Gods98::Flic_GetWidth(frontGlobs.overlayImageOrFlic.flic);
		const uint32 height = Gods98::Flic_GetHeight(frontGlobs.overlayImageOrFlic.flic);
		destArea.x = (real32)frontGlobs.overlayPosition.y;
		destArea.y = (real32)frontGlobs.overlayPosition.x;
		destArea.width = (real32)width;
		destArea.height = (real32)height;

		const uint32 time = Gods98::Main_GetTime();

		const uint32 oldTime = (uint32)((real32)(frontGlobs.overlayCurrTime - frontGlobs.overlayStartTime) * (STANDARD_FRAMERATE / 1000.0f));
		uint32 newTime = (uint32)((real32)(time - frontGlobs.overlayStartTime) * (STANDARD_FRAMERATE / 1000.0f));

		frontGlobs.overlayCurrTime = time;
		if (g_saveMenuOverlayPlaying) {
			if (frontGlobs.overlayImageOrFlic.flic->currentframe >= (sint32)frontGlobs.overlayImageOrFlic.flic->fsHeader.frames) {
				newTime = oldTime;
				g_saveMenuOverlayState = -2;
			}
		}

		if (!Gods98::Flic_Animate(frontGlobs.overlayImageOrFlic.flic, &destArea, (newTime != oldTime), false)) {
			Gods98::Flic_Close(frontGlobs.overlayImageOrFlic.flic);
			Gods98::Mem_Free(frontGlobs.overlayImageOrFlic.flic);
			frontGlobs.overlayImageOrFlic.data = nullptr;
			frontGlobs.overlayStartTime = 0;
			frontGlobs.overlayCurrTime = 0;
			Gods98::Sound3D_Stream_Stop(false);
		}
		if (g_saveMenuOverlayPlaying && Gods98::mslb()) {
			g_saveMenuOverlayState = -2;
			g_saveMenuOverlayPlaying = false;
		}
	}
	else {
		MenuOverlay* overlay = menu->overlays;
		const BoolTri playRandom = menu->playRandom;
		if (overlay != nullptr) {
			if (playRandom == BOOL3_TRUE) {
				const uint32 overlayCount = (Front_Menu_ShouldRandomPlay() ? Front_Menu_GetOverlayCount(menu) : 0);
				if (overlayCount != 0) {
					for (uint32 i = (uint32)std::rand() % overlayCount; i > 0; i--) {
						overlay = overlay->previous;
					}

					if (Gods98::Flic_Setup(overlay->filename, &frontGlobs.overlayImageOrFlic.flic, Gods98::FlicUserFlags::FLICDISK)) {
						SFX_AddToQueue(overlay->sfxType, Gods98::SoundMode::Once);
						frontGlobs.overlayPosition.y = overlay->position.x;
						frontGlobs.overlayPosition.x = overlay->position.y;
						frontGlobs.overlayStartTime = Gods98::Main_GetTime();
						frontGlobs.overlayCurrTime = frontGlobs.overlayStartTime;
					}
				}
			}
			else {
				if (g_saveMenuOverlayState >= 0) {
					for (sint32 i = 4 - g_saveMenuOverlayState; i != 0; i--) {
						overlay = overlay->previous;
					}

					if (Gods98::Flic_Setup(overlay->filename, &frontGlobs.overlayImageOrFlic.flic, Gods98::FlicUserFlags::FLICDISK)) {
						SFX_AddToQueue(overlay->sfxType, Gods98::SoundMode::Once);
						frontGlobs.overlayPosition.y = overlay->position.x;
						frontGlobs.overlayPosition.x = overlay->position.y;
						frontGlobs.overlayStartTime = Gods98::Main_GetTime();
						frontGlobs.overlayCurrTime = frontGlobs.overlayStartTime;
					}
					g_saveMenuOverlayPlaying = true;
					g_saveMenuOverlayState = -1;
					g_saveMenuSelectedIndex = -1;
				}
				else if (g_saveMenuSelectedIndex >= 0) {
					g_saveMenuOverlayState = g_saveMenuSelectedIndex;
					g_saveMenu_UnkNextMenu = nullptr;
				}
			}
		}
	}
}

// <LegoRR.exe @00412450>

void __cdecl LegoRR::Front_MenuItem_DrawSelectItem(sint32 x, sint32 y, Gods98::Font* font, MenuItem_SelectData* selectData, uint32 selIndex, MenuItem_SelectImageType imageType)
{
	Point2F destPos;
	Gods98::Image* image;

	if ((selectData->selItemList[selIndex].flags & SELECTITEM_FLAG_HASBANNER) != 0) {
		Gods98::Font_PrintF(font, x, y, selectData->selItemList[selIndex].banner);
		return;
	}
	destPos.x = (real32)x;
	destPos.y = (real32)y;
	image = selectData->selItemList[selIndex].images[imageType];
	if ((((image != (Gods98::Image *)0x0) && (x < 640)) && (x > -(int)image->width)) &&
	    ((y > -(int)image->height && (y < 480)))) {
		Gods98::Image_DisplayScaled(image, (Area2F *)0x0, &destPos, (Point2F *)0x0);
	}
}

// <LegoRR.exe @004124f0>
void __cdecl LegoRR::Front_MenuItem_DrawSaveImage(Menu* menu, sint32 selIndex, MenuItem_SelectData* selectData, bool32 bigSize)
{
	if ((menu == frontGlobs.mainMenuSet->menus[3]) || (menu == frontGlobs.saveMenuSet->menus[0])) {
		Gods98::Image* image = g_saveMenuImages[selIndex];
		if (image != nullptr) {

			/// FIXME: Runtime config value lookup! Store this somewhere once and be done.

			/// SANITY: Although we only need 2 parts, split up to 3 so that the original logic can still correctly parse the y position.

			char* stringParts[5];

			char buff[5];

			std::sprintf(buff, "pos%d", (selIndex + 1)); // +1 since save numbers aren't 0-indexed.
			char* str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::SaveImage", buff));

			Gods98::Util_Tokenise(str, stringParts, "|");

			Point2F destPos = {
				(real32)std::atoi(stringParts[0]),
				(real32)std::atoi(stringParts[1]),
			};

			Point2F destSize = {
				(real32)Config_GetIntValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::SaveImage", "Width")),
				(real32)Config_GetIntValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::SaveImage", "Height")),
			};

			if (bigSize) {
				const real32 widthDiff  = ((real32)(uint32)frontGlobs.saveImageBigSize.width  - destSize.x);
				const real32 heightDiff = ((real32)(uint32)frontGlobs.saveImageBigSize.height - destSize.y);

				/// TODO: Why is this only scaling at half the determined size??
				destPos.x -= widthDiff  * 0.25f;
				destPos.y -= heightDiff * 0.25f;
				destSize.x += widthDiff  * 0.5f;
				destSize.y += heightDiff * 0.5f;
			}

			Gods98::Image_DisplayScaled(image, nullptr, &destPos, &destSize);
		}
	}
}
VC5_SYMPAD_Y(1, 2560); // symbol-counter phase after the stock-form DrawSaveImage changes

// <LegoRR.exe @00412750>

void __cdecl LegoRR::Front_Menu_DrawLoadSaveText(Menu** pMenu, IN OUT Menu** currMenu, IN OUT Menu** nextMenu)
{
	// Stock form: *pMenu is read at each use, the completion test is the nonzero case first,
	// and the slot-name loop also tests frontGlobs.langLoadGame.
	// Is this the Load Game or Save Game menu?
	if ((*pMenu == frontGlobs.mainMenuSet->menus[3]) || (*pMenu == frontGlobs.saveMenuSet->menus[0])) {
		// Is this the Load Game menu?
		if ((*pMenu == frontGlobs.saveMenuSet->menus[0]) && g_saveMenuSelectedIndex >= 0) {

			// Are no levels complete?
			if (g_saveMenuCompletionPercents[g_saveMenuSelectedIndex] != 0) {
				g_saveMenuOverwriteShowing = true;
			}
			else {
				frontGlobs.saveMenuKeepOpen = false;
				(*pMenu)->closed = true;
			}
		}

		Gods98::TextWindow_Clear(frontGlobs.saveTextWnd->textWindow);
		Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, "\n");

		switch (g_saveMenuOverlayState) {
		case -2:
			if (g_saveMenu_UnkNextMenu != nullptr) {
				*currMenu = g_saveMenu_UnkNextMenu;
			}
			g_saveMenu_UnkNextMenu = nullptr;
			g_frontSelectHoverIndex = -1;
			g_saveMenuSelectingIndex = -1;
			// fallthrough
		case -1:
			{
				*nextMenu = nullptr;
				g_saveMenuSelectedIndex = -1;

				if (*pMenu == frontGlobs.mainMenuSet->menus[3])
					Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, frontGlobs.saveTextWnd->LoadText);
				else
					Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, frontGlobs.saveTextWnd->SaveText);
			}
			break;
		default:
			g_saveMenu_UnkNextMenu = *currMenu;
			*currMenu = *nextMenu;
			g_saveMenuSelectingIndex = g_saveMenuOverlayState;
			break;
		}

		if (g_saveMenuSelectingIndex >= 0) {
			Gods98::TextWindow_Clear(frontGlobs.saveTextWnd->textWindow);
			/* MainMenuFull::Menu4 "Load_Level_Save" */
			if (*pMenu == frontGlobs.mainMenuSet->menus[3]) {
				/// TODO: This extra '0' at the end of the PrintF is in the Vanilla function call.
				///       Should it be removed?
				Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, frontGlobs.saveTextWnd->LoadSelText,
								  (g_saveMenuSelectingIndex + 1), 0);
			}
		}
		else if (g_frontSelectHoverIndex >= 0) {
			// Print score.

			/// TODO: Consider not casting score to a float at all, it would be cleaner.
			real32 score = (real32)g_saveMenuCompletionPercents[g_frontSelectHoverIndex];
			if (score > 100.0f) score = 100.0f;

			Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, "\n");
			Gods98::TextWindow_PrintF(frontGlobs.saveTextWnd->textWindow, frontGlobs.saveTextWnd->SlotText, (sint32)score);
		}

		/// TODO: This null check is pointless, because other functions using the text window don't check for null.
		if (frontGlobs.saveTextWnd->textWindow != nullptr) {
			Gods98::TextWindow_Update(frontGlobs.saveTextWnd->textWindow, 0, 1.0f, nullptr);
		}
	}

	// Update Load Game save slot text strings.
	if (*pMenu == frontGlobs.mainMenuSet->menus[3] && frontGlobs.langLoadGame != nullptr) {
		for (sint32 i = 0; i < (*pMenu)->itemCount; i++) {
			MenuItem* item = (*pMenu)->items[i];

			if (item->itemType == MenuItem_Type_Select) {
				MenuItem_SelectData* select = item->itemData.select;

				for (sint32 j = 0; j < select->selItemCount; j++) {
					std::sprintf(select->selItemList[j].banner, "%s %d", frontGlobs.langLoadGame, (j + 1));
				}
			}
		}
	}
}

VC5_SYMPAD_Y(2, 2747); // symbol-counter phase after the stock-form DrawLoadSaveText body

// <LegoRR.exe @00412af0>

void __cdecl LegoRR::Front_Menu_DrawMenuImage(Menu* menu, bool32 light)
{
	Point2F destPos;

	if (light != 0) {
		if (menu->menuImage != nullptr) {
			if ((menu->flags & MENU_FLAG_HASPOSITION) != 0) {
				Gods98::Image_DisplayScaled(menu->menuImage, nullptr, &menu->currPosition, nullptr);
				return;
			}
			Area2F srcArea;
			srcArea.x = -(real32)frontGlobs.scrollOffset.x;
			srcArea.y = -(real32)frontGlobs.scrollOffset.y;
			srcArea.width = 640.0f;
			srcArea.height = 480.0f;
			destPos.x = 0.0f;
			destPos.y = 0.0f;
			Gods98::Image_DisplayScaled(menu->menuImage, &srcArea, &destPos, nullptr);
			return;
		}
	}
	else {
		if (menu->menuImageDark != nullptr) {
			if ((menu->flags & MENU_FLAG_HASPOSITION) != 0) {
				Gods98::Image_DisplayScaled(menu->menuImageDark, nullptr, &menu->currPosition, nullptr);
				return;
			}
			Area2F srcArea;
			srcArea.x = -(real32)frontGlobs.scrollOffset.x;
			srcArea.y = -(real32)frontGlobs.scrollOffset.y;
			srcArea.width = 640.0f;
			srcArea.height = 480.0f;
			destPos.x = 0.0f;
			destPos.y = 0.0f;
			Gods98::Image_DisplayScaled(menu->menuImageDark, &srcArea, &destPos, nullptr);
		}
	}
}

// <LegoRR.exe @00412c00>

// Stock form: written from the disc executable's code. The rock-wipe timer stays a
// float (no _rockWipeLastUpdateTimeFixed), the version string needs programmer mode
// off, and the half-way and end tests of the rock-wipe are separate ifs.
LegoRR::Menu* __cdecl LegoRR::Front_Menu_Update(real32 elapsed, Menu* menu, OUT bool32* menuTransition)
{
	sint32 i;
	sint32 j;

	Front_Save_GetCurrentSaveData();

	const Pointer_Type currPointer = Pointer_GetCurrentType();
	Gods98::Viewport* view = legoGlobs.viewMain;
	Gods98::Container* contView = Gods98::Viewport_GetCamera(view);

	g_saveMenuSelectedIndex = -1;
	menu->itemFocus = -1;

	if (menuTransition != nullptr) {
		*menuTransition = false;
	}

	Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);

	Menu* currMenu = menu;
	Menu* nextMenu = menu;
	if (!g_saveMenuOverwriteShowing && g_saveMenu_UnkNextMenu == nullptr) {
		currMenu = Front_Menu_UpdateMenuItemsInput(elapsed, menu);
	}

	if (menu == frontGlobs.saveMenuSet->menus[0] && g_saveMenuSelectedIndex >= 0 && g_saveMenuOverwriteResult < 0) {
		menu->closed = false;
		currMenu->closed = false;
	}
	if (g_saveMenuOverlayState >= 0) {
		currMenu = nextMenu;
	}

	const sint32 xPos = menu->position.x;
	const sint32 yPos = menu->position.y;

	Vector3F origCamUp;
	Vector3F origCamDir;
	Vector3F origCamPos;

	if (frontGlobs.rockWipeAnim != nullptr && (frontGlobs.rockWipeFlags & ROCKWIPE_FLAG_ANIMATING)) {
		Gods98::Viewport_Clear(view, true);
		Gods98::Container_SetParent(frontGlobs.rockWipeAnim, legoGlobs.rootCont);
		contView = Gods98::Viewport_GetCamera(view);
		Gods98::Container_GetPosition(contView, nullptr, &origCamPos);
		Gods98::Container_GetOrientation(contView, nullptr, &origCamDir, &origCamUp);
		Gods98::Container_SetPosition(contView, nullptr, 0.0f, 0.0f, 5.0f);
		Gods98::Container_SetOrientation(contView, nullptr, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
		Gods98::Container_SetAnimationTime(frontGlobs.rockWipeAnim, frontGlobs.rockWipeTimer);
	}

	Front_Menu_DrawMenuImage(menu, true);
	if (menu != frontGlobs.saveMenuSet->menus[0]) {
		Front_Menu_UpdateOverlays(menu);
	}
	Front_Menu_DrawLoadSaveText(&menu, &currMenu, &nextMenu);

	if (menu->displayTitle) {
		const uint32 strWidth = Gods98::_noinline_Font_GetStringWidth(menu->menuFont, Front_Util_ReplaceTextSpaces(menu->fullName));
		const sint32 titleX = (sint32)(Gods98::appWidth() / 2) - (sint32)(strWidth / 2);
		const sint32 titleY = menu->anchoredPosition.y + yPos;
		Gods98::Font_PrintF(menu->menuFont, titleX, titleY, Front_Util_ReplaceTextSpaces(menu->fullName));
	}

	g_frontSelectHoverIndex = -1;

	for (i = 0; i < menu->itemCount; i++) {
		if (menu->itemFocus == i && !g_saveMenuOverwriteShowing && !Front_MenuItem_CheckNotInTutoAnyTutorialFlags(menu->items[i])) {
			MenuItem* item = menu->items[i];
			const sint32 x1 = menu->items[i]->x1;
			const sint32 y1 = menu->items[i]->y1;
			const sint32 centerOffHi = menu->items[i]->centerOffHi;

			if (item->fontHi != nullptr) {
				Gods98::Font_PrintF(item->fontHi, centerOffHi + x1 + xPos, y1 + yPos, "%s", Front_Util_ReplaceTextSpaces(item->banner));
			}

			MenuItem* focusItem = menu->items[menu->itemFocus];
			switch (focusItem->itemType) {
			case MenuItem_Type_Cycle:
				{
					MenuItem_CycleData* cycle = focusItem->itemData.cycle;
					if (item->fontHi != nullptr) {
						Gods98::Font_PrintF(item->fontHi, cycle->x2 + centerOffHi + x1 + xPos, cycle->y2 + y1 + yPos,
											Front_Util_ReplaceTextSpaces(cycle->nameList[*cycle->valuePtr]));
					}
				}
				break;
			case MenuItem_Type_Slider:
				{
					// Stock passes a sixth (brightness) argument that DrawSlider ignores.
					typedef void (__cdecl* DrawSliderFunc)(MenuItem_SliderData*, sint32, sint32, sint32, sint32, real32);
					MenuItem_SliderData* slider = focusItem->itemData.slider;
					((DrawSliderFunc)Front_MenuItem_DrawSlider)(slider, slider->x2 + x1 + xPos, slider->y2 + y1 + yPos,
																*slider->valuePtr - slider->valueMin, slider->valueMax - slider->valueMin, 1.0f);
				}
				break;
			case MenuItem_Type_RealSlider:
				{
					Gods98::Font* font = item->fontHi;
					MenuItem_RealSliderData* realSlider = focusItem->itemData.realSlider;
					if (font != nullptr) {
						Gods98::Font_PrintF(font, realSlider->x2 + centerOffHi + x1 + xPos, realSlider->y2 + y1 + yPos,
											"%.2f", (double)*realSlider->valuePtr);
					}
				}
				break;
			case MenuItem_Type_TextInput:
				{
					MenuItem_TextInputData* textInput = focusItem->itemData.textInput;
					const char origChar = textInput->valuePtr[textInput->caretPos];

					s_frontTextInputCaretBlinker++;
					if (s_frontTextInputCaretBlinker && ((s_frontTextInputCaretBlinker / 2) % 2)) {
						textInput->valuePtr[textInput->caretPos] = '_';
					}
					if (item->fontHi != nullptr) {
						Gods98::Font_PrintF(item->fontHi, textInput->x2 + centerOffHi + x1 + xPos, textInput->y2 + y1 + yPos,
											"%s", Front_Util_ReplaceTextSpaces(textInput->valuePtr));
					}
					if (s_frontTextInputCaretBlinker && ((s_frontTextInputCaretBlinker / 2) % 2)) {
						textInput->valuePtr[textInput->caretPos] = origChar;
					}
				}
				break;
			case MenuItem_Type_Select:
				{
					// A named owner pointer used twice keeps item in edi through the focused Select loop (stock).
					MenuItem* selOwner = menu->items[i];
					MenuItem_SelectData* select = selOwner->itemData.select;
					const sint32 selIndex = (sint32)Front_MenuItem_Select_TestStringCollision(menu, selOwner, select);
					g_frontSelectHoverIndex = selIndex;

					for (j = 0; j < select->scrollCount; j++) {
						// the index is the sum at each use, no named local: VC5 keeps it as one spilled temp (stock)
						if (select->scrollStart + j >= select->selItemCount) {
							break;
						}
						sint32 centerOff = -((sint32)select->widths[MenuItem_SelectImage_Light][select->scrollStart + j] / 2);
						MenuItem_SelectItem* selectItem = &select->selItemList[select->scrollStart + j];
						MenuItem_SelectImageType imageType = ((selectItem->flags & SELECTITEM_FLAG_ENABLED) ? MenuItem_SelectImage_Light : MenuItem_SelectImage_Locked);
						if (!menu->autoCenter) {
							centerOff = 0;
						}

						if (selIndex == select->scrollStart + j) {
							Front_MenuItem_DrawSelectItem(select->x2 + selectItem->frontEndX + centerOff + x1 + xPos + frontGlobs.scrollOffset.x,
														  select->selItemHeight * j + select->y2 + selectItem->frontEndY + y1 + yPos + frontGlobs.scrollOffset.y,
														  item->fontHi, select, select->scrollStart + j, imageType);
							if (select->callback != nullptr) {
								select->callback(elapsed, selIndex);
							}
							Front_MenuItem_DrawSaveImage(menu, select->scrollStart + j, select, true);
						}
						else {
							if (imageType == MenuItem_SelectImage_Light) {
								imageType = MenuItem_SelectImage_Dark;
							}
							Front_MenuItem_DrawSelectItem(select->x2 + selectItem->frontEndX + centerOff + x1 + xPos + frontGlobs.scrollOffset.x,
														  select->selItemHeight * j + select->y2 + selectItem->frontEndY + y1 + yPos + frontGlobs.scrollOffset.y,
														  item->fontLo, select, select->scrollStart + j, imageType);
							Front_MenuItem_DrawSaveImage(menu, select->scrollStart + j, select, false);
						}
					}

					if (selIndex == -2 && select->scrollStart < (select->selItemCount - select->scrollCount)) {
						if (item->fontHi != nullptr) {
							Gods98::Font_PrintF(item->fontHi, select->xString1 + xPos, select->yString1 + yPos, select->string1);
						}
					}
					else if (select->scrollStart < (select->selItemCount - select->scrollCount) && item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, select->xString1 + xPos, select->yString1 + yPos, select->string1);
					}

					if (selIndex == -3) {
						if (select->scrollStart > 0 && item->fontHi != nullptr) {
							Gods98::Font_PrintF(item->fontHi, select->xString2 + xPos, select->yString2 + yPos, select->string2);
						}
					}
					else if (select->scrollStart > 0 && item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, select->xString2 + xPos, select->yString2 + yPos, select->string2);
					}
				}
				break;
			}
		}
		else {
			MenuItem* item = menu->items[i];
			const sint32 x1 = menu->items[i]->x1;
			const sint32 y1 = menu->items[i]->y1;
			const sint32 centerOffLo = menu->items[i]->centerOffLo;

			if (item->fontLo != nullptr) {
				Gods98::Font_PrintF(menu->items[i]->fontLo, centerOffLo + x1 + xPos, y1 + yPos, "%s", Front_Util_ReplaceTextSpaces(menu->items[i]->banner));
			}

			switch (menu->items[i]->itemType) {
			case MenuItem_Type_Cycle:
				{
					MenuItem_CycleData* cycle = menu->items[i]->itemData.cycle;
					if (item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, cycle->x2 + centerOffLo + x1 + xPos, cycle->y2 + y1 + yPos,
											Front_Util_ReplaceTextSpaces(cycle->nameList[*cycle->valuePtr]));
					}
				}
				break;
			case MenuItem_Type_Slider:
				{
					typedef void (__cdecl* DrawSliderFunc)(MenuItem_SliderData*, sint32, sint32, sint32, sint32, real32);
					MenuItem_SliderData* slider = menu->items[i]->itemData.slider;
					((DrawSliderFunc)Front_MenuItem_DrawSlider)(slider, slider->x2 + x1 + xPos, slider->y2 + y1 + yPos,
																*slider->valuePtr - slider->valueMin, slider->valueMax - slider->valueMin, 0.25f);
				}
				break;
			case MenuItem_Type_RealSlider:
				{
					MenuItem_RealSliderData* realSlider = menu->items[i]->itemData.realSlider;
					if (item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, realSlider->x2 + centerOffLo + x1 + xPos, realSlider->y2 + y1 + yPos,
											"%.2f", (double)*realSlider->valuePtr);
					}
				}
				break;
			case MenuItem_Type_TextInput:
				{
					MenuItem_TextInputData* textInput = menu->items[i]->itemData.textInput;
					if (item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, textInput->x2 + centerOffLo + x1 + xPos, textInput->y2 + y1 + yPos,
											"%s", Front_Util_ReplaceTextSpaces(textInput->valuePtr));
					}
				}
				break;
			case MenuItem_Type_Select:
				{
					MenuItem_SelectData* select = menu->items[i]->itemData.select;
					for (j = 0; j < select->scrollCount; j++) {
						const sint32 currIndex = select->scrollStart + j;
						if (select->scrollStart + j >= select->selItemCount) { // the sum, not currIndex: currIndex is stored before the jge as stock
							break;
						}
						sint32 centerOff = -((sint32)select->widths[MenuItem_SelectImage_Light][currIndex] / 2);
						// flags read through the array (not selectItem): VC5 keeps the address as one shared expression and loads
						// the selItemList base after the centerOff store, as stock (lea edx,[ecx+eax]).
						MenuItem_SelectImageType imageType = ((select->selItemList[currIndex].flags & SELECTITEM_FLAG_ENABLED) ? MenuItem_SelectImage_Light : MenuItem_SelectImage_Locked);
						MenuItem_SelectItem* selectItem = &select->selItemList[currIndex];
						if (!menu->autoCenter) {
							centerOff = 0;
						}
						if (imageType == MenuItem_SelectImage_Light) {
							imageType = MenuItem_SelectImage_Dark;
						}
						Front_MenuItem_DrawSelectItem(select->x2 + selectItem->frontEndX + centerOff + x1 + xPos + frontGlobs.scrollOffset.x,
													  select->selItemHeight * j + select->y2 + selectItem->frontEndY + y1 + yPos + frontGlobs.scrollOffset.y,
													  item->fontLo, select, currIndex, imageType);
						Front_MenuItem_DrawSaveImage(menu, j + select->scrollStart, select, false);
					}

					if (select->scrollStart < (select->selItemCount - select->scrollCount) && item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, select->xString1 + xPos, select->yString1 + yPos, select->string1);
					}
					if (select->scrollStart > 0 && item->fontLo != nullptr) {
						Gods98::Font_PrintF(item->fontLo, select->xString2 + xPos, select->yString2 + yPos, select->string2);
					}
				}
				break;
			}
		}
	}

	Front_MenuItem_DrawSelectTextWindow(&menu);

	for (i = 0; i < menu->itemCount; i++) {
		MenuItem* item = menu->items[i];
		if (item->isImageItem) {
			if (menu->itemFocus == i) {
				const sint32 x = item->x1 + menu->position.x;
				const sint32 y = item->y1 + menu->position.y;
				if (item->imageHi != nullptr) {
					const Point2F destPos = { (real32)x, (real32)y };
					Gods98::Image_DisplayScaled(item->imageHi, nullptr, &destPos, nullptr);
				}
				ToolTip_Activate(item->toolTipType);
			}
			else {
				const sint32 x = item->x1 + menu->position.x;
				const sint32 y = item->y1 + menu->position.y;
				if (item->imageLo != nullptr) {
					const Point2F destPos = { (real32)x, (real32)y };
					Gods98::Image_DisplayScaled(item->imageLo, nullptr, &destPos, nullptr);
				}
			}
		}
	}

	if ((Gods98::Main_GetFlags() & Gods98::MainFlags::MAIN_FLAG_SHOWVERSION) &&
		frontGlobs.versionFont != nullptr && frontGlobs.versionString != nullptr && !Gods98::Main_ProgrammerMode())
	{
		Gods98::Font_PrintF(frontGlobs.versionFont, 545, 450, frontGlobs.versionString);
	}

	Front_LevelSelect_LevelNamePrintF(nullptr, 0, 0, nullptr);

	if (menu == frontGlobs.saveMenuSet->menus[0] && g_saveMenuOverwriteShowing) {
		char buff[128];
		std::sprintf(buff, frontGlobs.langOverwriteMessage, (g_saveMenuOutputSelectedIndex + 1));
		g_saveMenuOverwriteResult = Lego_DrawConfirmDialog(frontGlobs.langOverwriteTitle, buff, frontGlobs.langOverwriteOK, frontGlobs.langOverwriteCancel);
		if (g_saveMenuOverwriteResult == 0) {
			frontGlobs.saveMenuKeepOpen = true;
			menu->closed = true;
			g_saveMenuOverwriteShowing = false;
			g_saveMenuOutputSelectedIndex = -1;
		}
		else if (g_saveMenuOverwriteResult == 1) {
			frontGlobs.saveMenuKeepOpen = false;
			menu->closed = true;
			g_saveMenuOverwriteShowing = false;
		}
	}

	if (frontGlobs.rockWipeAnim != nullptr && (frontGlobs.rockWipeFlags & ROCKWIPE_FLAG_ANIMATING)) {
		Gods98::Container_Hide(frontGlobs.rockWipeLight, false);
		Gods98::Viewport_Render(view, legoGlobs.rootCont, 0.0f);
		Gods98::Container_Hide(frontGlobs.rockWipeLight, true);
		Gods98::Container_SetPosition(contView, nullptr, origCamPos.x, origCamPos.y, origCamPos.z);
		Gods98::Container_SetOrientation(contView, nullptr, origCamDir.x, origCamDir.y, origCamDir.z, origCamUp.x, origCamUp.y, origCamUp.z);
		Gods98::Container_SetParent(frontGlobs.rockWipeAnim, nullptr);

		const real32 animFrames = (real32)Gods98::Container_GetAnimationFrames(frontGlobs.rockWipeAnim);
		const real32 time = (real32)Gods98::Main_GetTime();
		real32 delta = (time - frontGlobs.rockWipeLastUpdateTime) * 0.001f;
		delta *= STANDARD_FRAMERATE;
		delta *= 2.0f;
		if (delta > 3.0f) delta = 3.0f;

		const real32 halfAnimFrames = animFrames * 0.5f;
		if (frontGlobs.rockWipeTimer <= halfAnimFrames && delta + frontGlobs.rockWipeTimer >= halfAnimFrames) {
			if (menuTransition != nullptr) {
				*menuTransition = true;
			}
			g_saveMenuOverlayState = -1;
			g_saveMenuSelectedIndex = -1;
			g_saveMenu_UnkNextMenu = nullptr;
			g_saveMenuOverlayPlaying = false;
			if (frontGlobs.overlayImageOrFlic.data != nullptr) {
				frontGlobs.overlayStartTime = 0;
				frontGlobs.overlayCurrTime = 0;
			}
		}
		if (frontGlobs.rockWipeTimer > animFrames) {
			Front_RockWipe_Stop();
		}

		frontGlobs.rockWipeLastUpdateTime = time;
		frontGlobs.rockWipeTimer = delta + frontGlobs.rockWipeTimer;
	}

	Pointer_DrawPointer(Gods98::msx(), Gods98::msy());
	Pointer_SetCurrent_IfTimerFinished(currPointer);

	return currMenu;
}

VC5_SYMPAD_Y(8, 3655); // symbol-counter phase after the stock-form Front_Menu_Update body

// <LegoRR.exe @00413970>

void __cdecl LegoRR::Front_Menu_UpdateMousePosition(Menu* menu)
{
	uint32 imageHeight;
	float mouseY;
	
	if (menu->menuImage == nullptr || !(menu->flags & MENU_FLAG_CANSCROLL)) {
		frontGlobs.scrollOffset.x = 0;
		frontGlobs.scrollOffset.y = 0;
	}
	else {
		mouseY = (float)Gods98::msy();
		
		if (mouseY > 280.0f || mouseY < 200.0f) {
			imageHeight = menu->menuImage->height;
			
			if (mouseY < 480.0f && Gods98::mslb() == 0 && Gods98::msrb() == 0) {
				float temp = mouseY * (100.0f / 480.0f);
				temp -= 50.0f;
				float temp2 = temp * temp;
				temp2 *= 0.02f;
				if (mouseY < 240.0f) {
					temp2 = -temp2;
				}
				temp2 *= -(100.0f / 400.0f);
				frontGlobs.scrollOffset.y += (int)temp2;
			}
			
			if (frontGlobs.scrollOffset.y > 0) {
				frontGlobs.scrollOffset.y = 0;
			}
			if (frontGlobs.scrollOffset.y - 480 < (int)-imageHeight) {
				frontGlobs.scrollOffset.y = 480 - imageHeight;
			}
		}
	}
}

// <LegoRR.exe @00413a60>

void __cdecl LegoRR::Front_LoadSaveSlotImages(void)
{
	SaveData saveData;
	int i = 0;
	Gods98::Image** pImage = g_saveMenuImages;
	do {
		std::sprintf((char*)&saveData, "%s\\%d.dat", Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::SaveImage", "Path")), i);
		*pImage = Gods98::Image_LoadBMPScaled((char*)&saveData, 0, 0);
		pImage++;
		i++;
	} while (pImage < &g_saveMenuImages[_countof(g_saveMenuImages)]);

	uint32 saveIndex = 0;
	uint32* completionPercent = g_saveMenuCompletionPercents;
	do {
		saveData.field_0x0 = 0;
		std::memset(&saveData.SliderMusicVolume, 0, 0x2d * 4);
		Front_Save_ReadSaveFile(saveIndex, &saveData, true);
		*completionPercent = 0;
		if (saveData.missionsCount > 8) {
			real32* pf = &saveData.missionsTable[8].reward.items[Reward_Score].percentFloat;
			int cnt = saveData.missionsCount - 8;
			do {
				*completionPercent += (*pf != 0.0f) ? 4 : 0;
				pf += 0xc64;
				cnt--;
			} while (cnt != 0);
		}
		Gods98::Mem_Free(saveData.missionsTable);
		completionPercent++;
		saveIndex++;
	} while (completionPercent < g_saveMenuCompletionPercents + _countof(g_saveMenuCompletionPercents));
}

// <LegoRR.exe @00413b50>
void __cdecl LegoRR::Front_FreeSaveSlotImages(void)
{
	for (uint32 i = 0; i < _countof(g_saveMenuImages); i++) {
		if (g_saveMenuImages[i] != nullptr) {
			Gods98::Image_Remove(g_saveMenuImages[i]);

		}
	}
}

// <LegoRR.exe @00413b80>

void __cdecl LegoRR::Front_ScreenMenuLoop(Menu* menu)
{
	// Stock form: Win32 timeGetTime (the IAT call, not Main_GetTime), one multiply for elapsed,
	// the update call tests !menuChanged first, Front_Menu_UpdateMousePosition gets elapsed as a second
	// (unused) argument, GetRewardLevel is called twice, and the saved-image path comes from
	// Config_GetStringValue (not freed).
	Menu* currMenu = menu;
	bool32 menuChanged = false;
	bool32 menuTransitioning = false;
	Menu* nextMenu;
	real32 elapsed = 1.0f;

	Front_LoadSaveSlotImages();

	g_saveMenu_UnkNextMenu = nullptr;
	g_saveMenuOverlayState = -1;
	g_saveMenuSelectedIndex = -1;
	g_saveMenuSelectingIndex = -1;
	g_saveMenuOverwriteResult = -1;
	g_saveMenuOutputSelectedIndex = -1;
	g_saveMenuOverlayPlaying = false;
	g_saveMenuOverwriteShowing = false;
	g_levelSelectPrinting = false;
	frontGlobs.saveMenuHasSaved = true;
	frontGlobs.saveMenuKeepOpen = true;
	frontGlobs.overlayImageOrFlic.data = nullptr;

	uint32 lastTime = ::timeGetTime();

	while (!currMenu->closed) {
		if (!menuChanged) {
			nextMenu = Front_Menu_Update(elapsed, currMenu, nullptr);
		}
		else {
			Front_Menu_Update(elapsed, currMenu, &menuTransitioning);
		}
		if ((currMenu == frontGlobs.mainMenuSet->menus[0]) && (nextMenu != currMenu)) {
			frontGlobs.selectLoadSaveIndex = -1;
			Front_Callback_SelectLoadSave(elapsed, -1);
		}
		// Stock passes elapsed as a second (unused) argument.
		((void (__cdecl*)(Menu*, real32))Front_Menu_UpdateMousePosition)(currMenu, elapsed);
		ToolTip_Update(Gods98::msx(), Gods98::msy(), elapsed);
		SFX_Update(elapsed);
		Gods98::Main_LoopUpdate(false);

		const uint32 currTime = ::timeGetTime();
		elapsed = (real32)(currTime - lastTime) * 0.025f; // Milliseconds to standard units (25 fps).
		lastTime = currTime;

		if (!menuChanged && (nextMenu != currMenu)) {
			Front_RockWipe_Play();
			menuChanged = true;
			if (frontGlobs.rockWipeAnim == nullptr) {
				menuTransitioning = true;
			}
		}

		if (menuChanged && menuTransitioning) {
			if ((currMenu->menuImage != nextMenu->menuImage) && frontGlobs.overlayImageOrFlic.flic != nullptr) {
				Gods98::Flic_Close(frontGlobs.overlayImageOrFlic.flic);
				Gods98::Mem_Free(frontGlobs.overlayImageOrFlic.flic);
				Gods98::Sound3D_Stream_Stop(false);
				frontGlobs.overlayImageOrFlic.flic = nullptr;
				frontGlobs.overlayStartTime = 0;
				frontGlobs.overlayCurrTime = 0;
			}
			frontGlobs.scrollOffset.y = 0;
			frontGlobs.scrollOffset.x = 0;
			currMenu = nextMenu;
			menuChanged = false;
			menuTransitioning = false;
		}
	}

	Front_FreeSaveSlotImages();

	if ((nextMenu == frontGlobs.saveMenuSet->menus[0]) && g_saveMenuOutputSelectedIndex >= 0 && GetRewardLevel() != nullptr) {
		RewardLevel* rewards = GetRewardLevel();
		if (rewards->saveHasCapture) {
			char buff[128];
			const char* saveImagePath = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::SaveImage", "Path"));
			std::sprintf(buff, "%s\\%d.dat", saveImagePath, g_saveMenuOutputSelectedIndex);
			Gods98::Image_SaveBMP(&rewards->saveCaptureImage, buff);
		}
	}

	if (frontGlobs.overlayImageOrFlic.flic != nullptr) {
		Gods98::Flic_Close(frontGlobs.overlayImageOrFlic.flic);
		Gods98::Mem_Free(frontGlobs.overlayImageOrFlic.flic);
		Gods98::Sound3D_Stream_Stop(false);
		frontGlobs.overlayImageOrFlic.flic = nullptr;
		frontGlobs.overlayStartTime = 0;
		frontGlobs.overlayCurrTime = 0;
	}

	Front_RockWipe_Stop();
}

// <LegoRR.exe @00413e20>
void __cdecl LegoRR::Front_RunScreenMenu(MenuSet* menuSet, uint32 menuIndex)
{
	for (sint32 i = 0; i < (sint32)menuSet->menuCount; i++) {
		menuSet->menus[i]->closed = false;
	}
	Front_ScreenMenuLoop(menuSet->menus[menuIndex]);
}

// <LegoRR.exe @00413e60>
LegoRR::MenuItem_Type __cdecl LegoRR::Front_MenuItem_ParseTypeString(const char* itemTypeName)
{
	if (::_stricmp(itemTypeName, "cycle") == 0)
		return MenuItem_Type_Cycle;

	else if (::_stricmp(itemTypeName, "trigger") == 0)
		return MenuItem_Type_Trigger;

	else if (::_stricmp(itemTypeName, "textinput") == 0)
		return MenuItem_Type_TextInput;

	else if (::_stricmp(itemTypeName, "slider") == 0)
		return MenuItem_Type_Slider;

	else if (::_stricmp(itemTypeName, "realslider") == 0)
		return MenuItem_Type_RealSlider;

	else if (::_stricmp(itemTypeName, "next") == 0)
		return MenuItem_Type_Next;

	else
		return MenuItem_Type_Invalid;
}

// Returns str.
// <LegoRR.exe @00413f00>
char* __cdecl LegoRR::Front_Util_StringReplaceChar(char* str, char origChar, char newChar)
{
	char* ret = str;
	for (; *str != '\0'; str++) {

		if (*str == origChar) *str = newChar;
	}
	return ret;
}

// <LegoRR.exe @00413f30>
LegoRR::MenuOverlay_Type __cdecl LegoRR::Front_Menu_GetOverlayType(MenuOverlay* menuOverlay)
{
	// Find extension in filename.
	/// FIX APPLY: Memory access violation if there's no '.' extension.
	char* ext = menuOverlay->filename;

	while (*ext != '.') ext++;

	if (::_stricmp(".avi", ext) == 0)

		return MenuOverlay_Type_Animation;

	else if (::_stricmp(".bmp", ext) == 0)

		return MenuOverlay_Type_Image;

	else if (::_stricmp(".lws", ext) == 0)

		return MenuOverlay_Type_Lws;

	else
		return MenuOverlay_Type_Flic; // Default, assumed extension is ".flh"(?)
}

// <LegoRR.exe @00413f90>
LegoRR::MenuOverlay* __cdecl LegoRR::Front_Menu_CreateOverlay(const char* filename, IN OUT MenuOverlay** linkedOverlay, sint32 positionX, sint32 positionY, SFX_ID sfxType)
{
	MenuOverlay* menuOverlay = (MenuOverlay*)Gods98::Mem_Alloc(sizeof(MenuOverlay));
	std::memset(menuOverlay, 0, sizeof(MenuOverlay));
	
	if (::_strnicmp(filename, "Null", 4) != 0) {
		if (filename != nullptr) {
			menuOverlay->filename = Front_Util_StrCpy(filename);
		}

		menuOverlay->overlayType = Front_Menu_GetOverlayType(menuOverlay);
		menuOverlay->field_1c = 0;
		
		menuOverlay->previous = *linkedOverlay;
		menuOverlay->position.x = positionX;
		menuOverlay->position.y = positionY;
		menuOverlay->sfxType = sfxType;
		*linkedOverlay = menuOverlay;
	}
	return menuOverlay;
}

// <LegoRR.exe @00414010>
void __cdecl LegoRR::Front_Menu_LoadSliderImages(sint32 numParts, IN char** stringParts, OUT Gods98::Image** images)
{
	if (numParts == 16) {
		for (uint32 i = 0; i < 8; i++) {
			images[i] = Front_Cache_LoadImage(stringParts[8 + i]); // Slider images start at index 8.

			if (images[i] != nullptr) {
				Gods98::Image_SetPenZeroTrans(images[i]);
			}
		}
	}
	else {
		for (uint32 i = 0; i < 8; i++) {
			images[i] = nullptr;
		}
	}
}

// <LegoRR.exe @00414070>
LegoRR::MenuSet* __cdecl LegoRR::Front_CreateMenuSet(uint32 menuCount)
{
	MenuSet* menuSet = (MenuSet*)Gods98::Mem_Alloc(sizeof(MenuSet));

	std::memset(menuSet, 0, sizeof(MenuSet));

	menuSet->menus = (Menu**)Gods98::Mem_Alloc(menuCount * sizeof(Menu*));
	std::memset(menuSet->menus, 0, (menuCount * sizeof(Menu*)));
	menuSet->menuCount = menuCount;

	return menuSet;
}

// <LegoRR.exe @004140c0>

// Stock form: written from the disc executable's code. Every item constructor is nested in
// its AddMenuItem call, overlay names and item strings share one variable freed at the top
// of the next pass, only the title string is freed per menu, and the empty "Next" link
// passes autoCenter and the item type in swapped order (as the original does).
LegoRR::MenuSet* __cdecl LegoRR::Front_LoadMenuSet(const Gods98::Config* config, const char* menuName, ...)
{
	char menuSetPathBuff[1024];
	char menuPathBuff[1024];
	char itemBuff[1024];
	char* stringParts[100];
	Gods98::Image* sliderImages[8];
	std::va_list args;
	sint32 i, j, k;
	uint32 overlayNumber;
	char* str;

	va_start(args, menuName);

	std::sprintf(menuSetPathBuff, "Menu::%s", menuName);
	const sint32 menuCount = Config_GetIntValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuSetPathBuff, "MenuCount"));
	MenuSet* menuSet = Front_CreateMenuSet((uint32)menuCount);

	for (i = 0; i < menuCount; i++) {
		sint32 centerX = 0;
		std::sprintf(menuPathBuff, "%s::Menu%i", menuSetPathBuff, (i + 1));

		char* titleStr = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "Title"));
		char* fullNameStr = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "FullName"));
		char* positionStr = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "Position"));
		Gods98::Util_Tokenise(positionStr, stringParts, ":");
		const sint32 xPos = std::atoi(stringParts[0]);
		const sint32 yPos = std::atoi(stringParts[1]);
		if (positionStr != nullptr) {
			Gods98::Mem_Free(positionStr);
		}

		Gods98::Font* menuFont = Front_Cache_LoadFont(Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "MenuFont")));
		const bool32 autoCenter = Config_GetBoolOrFalse(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "AutoCenter"));
		const bool32 displayTitle = Config_GetBoolOrTrue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "DisplayTitle"));
		char* anchoredStr = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "Anchored"));

		if (autoCenter && titleStr != nullptr && titleStr[0] != '\0') {
			centerX = -((sint32)Gods98::noinline(Font_GetStringWidth)(menuFont, titleStr) / 2);
		}

		menuSet->menus[i] = Front_Menu_CreateMenu(Front_Util_StringReplaceChar(titleStr, '_', ' '), Front_Util_StringReplaceChar(fullNameStr, '_', ' '),
												  menuFont, xPos, yPos, autoCenter, displayTitle, centerX,
												  Config_GetBoolOrFalse(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "CanScroll")), anchoredStr);

		Front_Menu_LoadMenuImage(menuSet->menus[i], Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "MenuImage")), true);
		Front_Menu_LoadMenuImage(menuSet->menus[i], Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "MenuImageDark")), false);
		std::sprintf(menuSet->menus[i]->name, "%s", menuPathBuff);
		menuSet->menus[i]->playRandom = Gods98::Config_GetBoolValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuSet->menus[i]->name, "PlayRandom"));

		Gods98::Mem_Free(titleStr);
	}

	for (i = 0; i < menuCount; i++) {
		const bool32 autoCenter = menuSet->menus[i]->autoCenter;
		std::sprintf(menuPathBuff, "%s::Menu%i", menuSetPathBuff, (i + 1));

		Gods98::Font* loFont = Front_Cache_LoadFont(Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "LoFont")));
		Gods98::Font* hiFont = Front_Cache_LoadFont(Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "HiFont")));
		const sint32 itemCount = Config_GetIntValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, "ItemCount"));

		for (overlayNumber = 1; ; overlayNumber++) {
			std::sprintf(itemBuff, "Overlay%i", overlayNumber);
			str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, itemBuff));
			if (str == nullptr) {
				if (Gods98::Graphics_IsReduceFlics()) break;
				std::sprintf(itemBuff, "!Overlay%i", overlayNumber);
				str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, itemBuff));
				if (str == nullptr) break;
			}

			SFX_ID sfxType;
			Gods98::Util_Tokenise(str, stringParts, ":");
			if (!SFX_GetType(stringParts[1], &sfxType)) {
				sfxType = SFX_NULL;
			}
			Front_Menu_CreateOverlay(stringParts[0], &menuSet->menus[i]->overlays, std::atoi(stringParts[2]), std::atoi(stringParts[3]), sfxType);
			if (str != nullptr) {
				Gods98::Mem_Free(str);
			}
		}

		for (j = 0; j < itemCount; j++) {
			std::sprintf(itemBuff, "Item%i", (j + 1));
			if (str != nullptr) {
				Gods98::Mem_Free(str);
			}
			str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, menuPathBuff, itemBuff));
			const sint32 numParts = (sint32)Gods98::Util_Tokenise(str, stringParts, ":");

			switch (Front_MenuItem_ParseTypeString(stringParts[0])) {
			case MenuItem_Type_Cycle:
				{
					sint32* valuePtr = va_arg(args, sint32*);
					MenuItem_CycleCallback callback = va_arg(args, MenuItem_CycleCallback);
					MenuItem_CycleData* cycle = Front_MenuItem_CreateCycle((uint32)std::atoi(stringParts[6]), valuePtr, std::atoi(stringParts[3]), std::atoi(stringParts[4]), callback);
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[5], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Cycle, autoCenter, cycle, false));
					for (k = 0; k < std::atoi(stringParts[6]); k++) {
						Front_MenuItem_AddCycleName(cycle, Front_Util_StringReplaceChar(stringParts[7 + k], '_', ' '));
					}
				}
				break;
			case MenuItem_Type_Slider:
				{
					sint32* valuePtr = va_arg(args, sint32*);
					MenuItem_SliderCallback callback = va_arg(args, MenuItem_SliderCallback);
					Front_Menu_LoadSliderImages(numParts, stringParts, sliderImages);
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[5], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Slider, autoCenter,
											Front_MenuItem_CreateSlider(valuePtr, std::atoi(stringParts[6]), std::atoi(stringParts[7]), std::atoi(stringParts[3]), std::atoi(stringParts[4]), callback,
																		sliderImages[0], sliderImages[1], sliderImages[2], sliderImages[3],
																		sliderImages[4], sliderImages[5], sliderImages[6], sliderImages[7]), false));
				}
				break;
			case MenuItem_Type_Trigger:
				if (numParts == 8) {
					bool32* valuePtr = va_arg(args, bool32*);
					MenuItem_TriggerCallback callback = va_arg(args, MenuItem_TriggerCallback);
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateImageItem("", loFont, hiFont, stringParts[3], stringParts[4],
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Trigger, autoCenter, stringParts[6],
											Front_MenuItem_CreateTrigger(valuePtr, (std::atoi(stringParts[7]) == 1), callback)));
				}
				else if (numParts == 5) {
					bool32* valuePtr = va_arg(args, bool32*);
					MenuItem_TriggerCallback callback = va_arg(args, MenuItem_TriggerCallback);
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[3], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Trigger, autoCenter,
											Front_MenuItem_CreateTrigger(valuePtr, (std::atoi(stringParts[4]) == 1), callback), false));
				}
				break;
			case MenuItem_Type_Next:
				if (numParts == 8) {
					const sint32 menuIndex = std::atoi(stringParts[7] + 4) - 1;
Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateImageItem("", loFont, hiFont, stringParts[3], stringParts[4],
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Next, autoCenter, stringParts[6],
											menuSet->menus[menuIndex]));
				}
				else if (numParts == 6) {
					const sint32 menuIndex = std::atoi(stringParts[4] + 4) - 1;
Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[3], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Next, autoCenter,
											menuSet->menus[menuIndex], true));
				}
				else if (stringParts[4][0] != '\0') {
					const sint32 menuIndex = std::atoi(stringParts[4] + 4) - 1;
Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[3], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_Next, autoCenter,
											menuSet->menus[menuIndex], false));
				}
				else {
					// Original argument order: autoCenter in the type slot, the type in the centered slot.
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[3], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), (MenuItem_Type)autoCenter, MenuItem_Type_Next,
											nullptr, false));
				}
				break;
			case MenuItem_Type_RealSlider:
				{
					real32* valuePtr = va_arg(args, real32*);
					MenuItem_RealSliderCallback callback = va_arg(args, MenuItem_RealSliderCallback);
					Front_Menu_AddMenuItem(menuSet->menus[i], Front_MenuItem_CreateBannerItem(Front_Util_StringReplaceChar(stringParts[5], '_', ' '), loFont, hiFont,
											std::atoi(stringParts[1]), std::atoi(stringParts[2]), MenuItem_Type_RealSlider, autoCenter,
											Front_MenuItem_CreateRealSlider(valuePtr, (real32)std::atof(stringParts[6]), (real32)std::atof(stringParts[7]), (real32)std::atof(stringParts[8]),
																			std::atoi(stringParts[3]), std::atoi(stringParts[4]), callback), false));
				}
				break;
			}
		}

		if (str != nullptr) {
			Gods98::Mem_Free(str);
		}
	}

	return menuSet;
}

// <LegoRR.exe @00414c90>
sint32 __cdecl LegoRR::Front_GetMenuIDByName(MenuSet* menuSet, const char* name)
{
	for (sint32 i = 0; i < (sint32)menuSet->menuCount; i++) {
		if (menuSet->menus[i] != nullptr && ::_stricmp(menuSet->menus[i]->title, name) == 0)
			return i;
	}
	return -1;
}

// <LegoRR.exe @00414ce0>

bool32 __cdecl LegoRR::Front_IsIntrosEnabled(void)
{
	const char *keyPath;
	BoolTri dontPlayAvis;
	
	keyPath = Gods98::Config_BuildStringID(legoGlobs.gameName, "Main", "DontPlayAvis", 0);
	dontPlayAvis = Gods98::Config_GetBoolValue(legoGlobs.config, keyPath);
	if ((dontPlayAvis != BOOL3_TRUE) && (Gods98::Main_ProgrammerMode() < 3)) {
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @00414d30>
void __cdecl LegoRR::Front_Callback_SliderBrightness(sint32 slider_0_10)
{
	real32 b2 = (real32)slider_0_10 * 0.1f;
	real32 colour = (real32)slider_0_10 * 0.1f;
	real32 colourFP = (colour * 0.8f) + 0.2f;

	Gods98::Container_SetColourAlpha(legoGlobs.spotlightTop, colour, colour, colour, 1.0f);
	Gods98::Container_SetColourAlpha(legoGlobs.pointLightFP, colourFP, colourFP, colourFP, 1.0f);
	Gods98::Container_Light_SetSpotPenumbra(legoGlobs.spotlightTop, (b2 * 1.5f) + 0.5f);
	Gods98::Container_Light_SetSpotUmbra(legoGlobs.spotlightTop,    (b2 * 0.8f) + 0.2f);
	VC5_SYMPAD_Y(1, 4784);
}

// <LegoRR.exe @00414de0>
void __cdecl LegoRR::Front_Callback_SliderSoundVolume(sint32 slider_0_10)
{
	Gods98::Sound3D_SetGlobalVolumePrescaled(slider_0_10);
}

// <LegoRR.exe @00414df0>
void __cdecl LegoRR::Front_Callback_SliderMusicVolume(sint32 slider_0_10)
{
	Gods98::Main_SetCDVolume((real32)slider_0_10 * (1.0f / 9.0f), (real32)slider_0_10 * (1.0f / 9.0f));
}

// <LegoRR.exe @00414e10>
sint32 __cdecl LegoRR::Front_CalcSliderCDVolume(void)
{
	real32 leftVol, rightVol;
	sint32 sliderValue = 0;

	if (Gods98::Main_GetCDVolume(&leftVol, &rightVol)) {
		// The original multiplies (leftVol + rightVol) by constants at 0x49f1b0 and 0x49f1e4
		// which corresponds to 0.5 (for average) and 9.0

		real32 fResult = (leftVol + rightVol) * *(real32*)0x49e1b0 * *(real32*)0x49e1e4;

		sliderValue = (sint32)fResult;
	}
	return sliderValue;
}

// <LegoRR.exe @00414e50>
void __cdecl LegoRR::Front_Callback_CycleWallDetail(sint32 cycle_High_Low)
{
	switch (cycle_High_Low) {
	case 0: // "High"
		legoGlobs.flags1 |= GAME1_USEDETAIL;
		break;
	case 1: // "Low"
		legoGlobs.flags1 &= ~GAME1_USEDETAIL;
		break;
	}
}

// <LegoRR.exe @00414e80>
void __cdecl LegoRR::Front_Callback_CycleAutoGameSpeed(sint32 cycle_On_Off)
{
	Info_SetAutoGameSpeed((cycle_On_Off == 0));
}

// <LegoRR.exe @00414ea0>
void __cdecl LegoRR::Front_Callback_CycleMusic(sint32 cycle_On_Off)
{

	Lego_SetMusicPlaying((cycle_On_Off == 0));

}

// <LegoRR.exe @00414ec0>
void __cdecl LegoRR::Front_Callback_CycleSound(sint32 cycle_On_Off)
{
	Lego_SetSoundOn((cycle_On_Off == 0));
}

// <LegoRR.exe @00414ee0>
void __cdecl LegoRR::Front_Callback_CycleHelpWindow(sint32 cycle_Off_On)
{
switch (cycle_Off_On) {
	case 0: // "Off"
		HelpWindow_SetEnabled(false, true);
		break;
	case 1: // "On"
		HelpWindow_SetEnabled(false, false);
		break;
	}
}

// <LegoRR.exe @00414f10>
void __cdecl LegoRR::Front_Callback_TriggerReplayObjective(void)
{
	Objective_SetStatus(LevelStatus::LEVELSTATUS_INCOMPLETE);
}

// <LegoRR.exe @00414f20>
void __cdecl LegoRR::Front_Callback_SliderGameSpeed(sint32 slider_0_5)
{
	switch (slider_0_5) {
	case 0:
		legoGlobs.gameSpeed = (1.0f / 3.0f); // 0.3333333f
		break;
	case 1:
		legoGlobs.gameSpeed = (2.0f / 3.0f); // 0.6666667f
		break;
	default: // 100% is default for invalid value.
	case 2:
		legoGlobs.gameSpeed = (3.0f / 3.0f); // 1.0f
		break;
	case 3:
		legoGlobs.gameSpeed = (4.0f / 3.0f); // 1.333333f
		break;
	case 4:
		legoGlobs.gameSpeed = (5.0f / 3.0f); // 1.666667f
		break;
	case 5:
		legoGlobs.gameSpeed = (6.0f / 3.0f); // 2.0f
		break;
	}
}

// This function can be replaced with:
//  `sliderGameSpeed = Front_CalcSliderGameSpeed();`
// <LegoRR.exe @00414f90>
void __cdecl LegoRR::Front_UpdateSliderGameSpeed(void)
{

	if (legoGlobs.gameSpeed < 0.66666667)
	{
		frontGlobs.sliderGameSpeed = 0;
		return;
	}
	if (legoGlobs.gameSpeed < 1.0)
	{
		frontGlobs.sliderGameSpeed = 1;
		return;
	}
	if (legoGlobs.gameSpeed < 1.33333333)
	{
		frontGlobs.sliderGameSpeed = 2;
		return;
	}
	if (legoGlobs.gameSpeed < 1.66666667)
	{
		frontGlobs.sliderGameSpeed = 3;
		return;
	}
	frontGlobs.sliderGameSpeed = 4;
	if (legoGlobs.gameSpeed >= 2.0)
	{
		frontGlobs.sliderGameSpeed = 5;
	}

}

// <LegoRR.exe @00415030>
sint32 __cdecl LegoRR::Front_CalcSliderGameSpeed(void)
{
	// Game Speed to slider levels is calculated in 3rd's:
	//  0 = below 2/3 (<  66%)
	//  1 = below 3/3 (< 100%)
	//  2 = below 4/3 (< 133%)
	//  3 = below 5/3 (< 166%)
	//  4 = below 6/3 (< 200%)
	//  5 = equal or above (6/3) (>=200%)
	if (legoGlobs.gameSpeed      < 0.66666667)   // 0.66666667 [  0%, 66%)
		return 0;

	else if (legoGlobs.gameSpeed < (3.0f / 3.0f)) // 1.0f        [ 66%,100%)
		return 1;

	else if (legoGlobs.gameSpeed < (4.0f / 3.0f)) // 1.333333f   [100%,133%)
		return 2;

	else if (legoGlobs.gameSpeed < (5.0f / 3.0f)) // 1.666667f   [133%,166%)
		return 3;

	else if (legoGlobs.gameSpeed < (6.0f / 3.0f)) // 2.0f        [166%,200%)
		return 4;

	else                                          //             [200%,...]
		return 5;
}

// <LegoRR.exe @004150b0>
void __cdecl LegoRR::Front_Callback_SelectLoadSave(real32 elapsedAbs, sint32 selectIndex)
{
	Front_Save_SetSaveNumber(selectIndex);

	if (Front_Save_GetCurrentSaveData() != nullptr) {
		Front_Levels_UpdateAvailable(frontGlobs.startMissionLink,
			Front_Save_GetCurrentSaveData()->missionsTable,
			&frontGlobs.missionLevels,
			frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select,
			false);
	}
	else {
		Front_Levels_UpdateAvailable(frontGlobs.startMissionLink,
			nullptr,
			&frontGlobs.missionLevels,
			frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select,
			true);
	}

	Front_Levels_UpdateAvailable(frontGlobs.startTutorialLink,
		nullptr,
		&frontGlobs.tutorialLevels,
		frontGlobs.mainMenuSet->menus[2]->items[1]->itemData.select,
		false);
}

// <LegoRR.exe @00415150>
void __cdecl LegoRR::Front_UpdateOptionsSliders(void)
{
	sint32 saveIndex = Front_Save_GetSaveNumber();
	SaveData* save = Front_Save_GetSaveDataAt(saveIndex);
	if (save != nullptr) {
		Front_Callback_SliderSoundVolume(save->SliderSoundVolume);
		Front_Callback_SliderBrightness(save->SliderBrightness);
		Front_Callback_SliderMusicVolume(save->SliderMusicVolume);
	}
}

// <LegoRR.exe @00415190>
void __cdecl LegoRR::Front_Callback_TriggerBackSave(void)
{
	frontGlobs.saveMenuHasSaved = false;
	frontGlobs.saveMenuKeepOpen = false;
	g_saveMenuSelectedIndex = -1;

	if (Front_Save_GetCurrentSaveData() != nullptr) {
		Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable,
									 &frontGlobs.missionLevels,
									 frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
		return;
	}
	Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr,
								 &frontGlobs.missionLevels,
								 frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, true);
}

// <LegoRR.exe @00415220>

void __cdecl LegoRR::Front_RestartLevel(void)
{
	char tempLevelNameBuff[128];
	sprintf(tempLevelNameBuff, "%s", (char*)legoGlobs.currLevel->name);

	Lego_SetPaused(false, false);

	Level_Free();

	Lego_LoadLevel(Gods98::Util_StrCpy(tempLevelNameBuff));

	// Make sure all menus are closed if we came from Restart Mission in the options menu.
	for (sint32 i = 0; i < (sint32)frontGlobs.pausedMenuSet->menuCount; i++) {

		if (frontGlobs.pausedMenuSet->menus[i] != nullptr) {
			frontGlobs.pausedMenuSet->menus[i]->closed = true;
		}
	}

	frontGlobs.triggerRestartMission = false;
	legoGlobs.flags1 |= GAME1_PAUSED;

	ObjectRecall_Save_CreateNewObjectRecall();
}

// <LegoRR.exe @004152c0>
void __cdecl LegoRR::Front_Save_GetLevelCompleteWithPoints(OPTIONAL SaveData* saveData, OUT char* buffer)
{
	if (saveData != nullptr) {
		sint32 totalScore = 0;
		uint32 totalCompleted = 0;

		for (uint32 i = 0; i < saveData->missionsCount; i++) {
			totalScore += Front_Save_GetLevelScore(i, saveData);
			if (saveData->missionsTable[i].flags & SAVEREWARD_FLAG_COMPLETED) {
				totalCompleted++;
			}
		}

		if (totalCompleted != 0) {
			// Some hardcoded language text here...
			std::sprintf(buffer, "Game %i%% complete with %i points scored",
				(sint32)(((real32)totalCompleted / saveData->missionsCount) * 100.0f), totalScore);
		}
	}
}

// <LegoRR.exe @00415360>
void __cdecl LegoRR::Front_UpdateGameSpeedSliderLevel(void)
{
	frontGlobs.sliderGameSpeed = Front_CalcSliderGameSpeed();
}

// param isOptions: 0 = PausedMenu, 1 = OptionsMenu, 2 = not supported
// <LegoRR.exe @00415370>
bool32 __cdecl LegoRR::Front_Options_Update(real32 elapsed, Menu_ModalType modalType)
{
	MenuSet* menuSet;
	bool32 menuClosed = true;
	int vc5_pad0, vc5_pad1, vc5_pad2, vc5_pad3, vc5_pad4, vc5_pad5, vc5_pad6, vc5_pad7, vc5_pad8, vc5_pad9; // symbol-counter padding (keeps later functions' layout)

	Front_UpdateGameSpeedSliderLevel();

	if (modalType == Menu_Modal_Paused) {
		menuSet = frontGlobs.pausedMenuSet;
	}
	else if (modalType == Menu_Modal_Options) {
		menuSet = frontGlobs.optionsMenuSet;
	}
	else {
		return true;
	}

	if (s_FrontOptionsMenu == nullptr || frontGlobs.triggerRestartMission != FALSE ||
		frontGlobs.triggerQuitMission != FALSE || frontGlobs.triggerReplayObjective != FALSE ||
		s_FrontOptionsMenuSet != menuSet || Objective_IsShowing())
	{
		frontGlobs.triggerQuitMission = false;
		s_FrontOptionsMenu = menuSet->menus[0];
		s_FrontOptionsMenuSet = menuSet;

		if (frontGlobs.triggerReplayObjective != FALSE) {
			if (menuSet->menus[0] != nullptr) menuSet->menus[0]->closed = true;
			if (menuSet->menus[2] != nullptr) menuSet->menus[2]->closed = true;
			if (modalType == Menu_Modal_Paused) {
				frontGlobs.triggerReplayObjective = false;
				return false;
			}
			return false;
		}
		else if (frontGlobs.triggerRestartMission == TRUE) {
			return false;
		}
	}

	if (!Objective_IsShowing()) {
		s_FrontOptionsMenu = Front_Menu_Update(elapsed, s_FrontOptionsMenu, nullptr);
	}

	if (modalType == Menu_Modal_Paused) {
		menuClosed = (menuSet->menus[0]->closed == TRUE || menuSet->menus[2]->closed == TRUE);
		menuSet->menus[0]->closed = false;
		menuSet->menus[2]->closed = false;
	}
	else if (modalType == Menu_Modal_Options) {
		menuClosed = (menuSet->menus[0]->closed == TRUE);
		menuSet->menus[0]->closed = false;
	}

	return menuClosed;
}

// levelKey is either "StartLevel" or "TutorialStartLevel".
// <LegoRR.exe @004154b0>

bool32 __cdecl LegoRR::Front_LoadLevelSet(const Gods98::Config* config, IN OUT LevelSet* levelSet, const char* levelKey)
{
	const char* nextName = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Main", levelKey));
	if (nextName == nullptr)
		return false;

	uint32 count = 1;
	nextName = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, nextName, "NextLevel"));
	while (nextName != nullptr) {
		count++;
		nextName = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, nextName, "NextLevel"));
	}

	uint32 size = count * sizeof(char*);
	levelSet->count = count;
	levelSet->idNames = (char**)Gods98::Mem_Alloc(size);
	levelSet->langNames = (char**)Gods98::Mem_Alloc(size);
	levelSet->levels = (LevelLink**)Gods98::Mem_Alloc(size);
	std::memset(levelSet->levels, 0, size);
	levelSet->visitedList = (bool32*)Gods98::Mem_Alloc(size);
	std::memset(levelSet->visitedList, 0, size);

	if (levelSet->idNames == nullptr)
		return false;
	if (levelSet->langNames == nullptr)
		return false;

	char* name = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Main", levelKey));
	levelSet->idNames[0] = name;
	name = levelSet->idNames[0];
	levelSet->langNames[0] = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, name, "FullName"));
	if (levelSet->langNames[0] == nullptr) {
		levelSet->langNames[0] = Front_Util_StrCpy(levelSet->idNames[0]);
	}
	else {
		Front_Util_StringReplaceChar(levelSet->langNames[0], '_', ' ');
	}

	sint32 i = 1;
	if (1 < levelSet->count) {
		do {
			name = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, name, "NextLevel"));
			levelSet->idNames[i] = name;
			name = levelSet->idNames[i];
			levelSet->langNames[i] = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, name, "FullName"));
			if (levelSet->langNames[i] == nullptr) {
				levelSet->langNames[i] = Front_Util_StrCpy(levelSet->idNames[i]);
			}
			else {
				Front_Util_StringReplaceChar(levelSet->langNames[i], '_', ' ');
			}
			i++;
		} while (i < levelSet->count);
	}
	return true;
}

// Plays an alread-loaded Movie_t from the G98CMovie C wrapper API.
// Allows terminating the movie playback during runtime with isSkippable.
// <LegoRR.exe @00415700>
void __cdecl LegoRR::Front_PlayMovie(Gods98::Movie_t* mov, bool32 skippable)
{

    // NOTE: Speed is not supported by Movie_Update
    const real32 MOVIE_SPEED = 1.0f;

    // HARDCODED SCREEN RESOLUTION!!

    Rect2I destRect = { 0, 0, 640, 480 };

    real32 timer = 0.0;

    while (Gods98::Movie_Update(mov, MOVIE_SPEED, &destRect)) {
        Gods98::Main_LoopUpdate(false);

        timer += MOVIE_SPEED;
        if (timer > (uint32)Gods98::Movie_GetDuration(mov))
            break;

        if (skippable) {
            if (Gods98::Input_AnyKeyPressed() || Gods98::INPUT.msrb || Gods98::INPUT.mslb)
                break;
        }
    }
}

// <LegoRR.exe @004157c0>

void __cdecl LegoRR::Front_PlayIntroSplash(const char* imageKey, bool32 skippable, const char* timeKey)
{
	// Stock form: Win32 timeGetTime/Sleep, an allocated (never freed) file name, and the end time
	// computed by subtracting the negated duration.
	// Config_GetRealValue written out without its (real32) cast: narrowing the double in a separate
	// declaration gives stock's `fld 0; fxch; fstp [s]; fcomp [s]` (compare against the stored float).
	const real64 d = std::atof(Gods98::Config_GetTempStringValue(legoGlobs.config, Main_ID(timeKey)) ?
		Gods98::Config_GetTempStringValue(legoGlobs.config, Main_ID(timeKey)) : "");
	real32 seconds = (real32)d;
	if (0.0f == seconds)
		seconds = 3.0f; // default time, in seconds

	const uint32 endTime = ::timeGetTime() - (sint32)(seconds * -1000.0f);

	if (imageKey != nullptr) {
		const char* fName = Gods98::Config_GetStringValue(legoGlobs.config, Main_ID(imageKey));
		if (fName != nullptr) {
			Gods98::Image* image = Gods98::Image_LoadBMP(fName);
			if (image != nullptr) {
				while (true) {
					Gods98::Image_Display(image, nullptr);
					Gods98::Main_LoopUpdate(false);
					::Sleep(100);

					if (::timeGetTime() >= endTime)
						break;

					if (skippable) {
						if (Gods98::Input_AnyKeyPressed() || Gods98::INPUT.msrb || Gods98::INPUT.mslb)
							break;
					}
				}
				Gods98::Image_Remove(image);
			}
		}
	}
}

VC5_SYMPAD_Y(2, 5393); // symbol-counter phase after the stock-form PlayIntroSplash body (its d local is one symbol)

// <LegoRR.exe @00415910>
void __cdecl LegoRR::Front_PlayIntroMovie(const char* movieKey, bool32 skippable)
{

    if (movieKey != nullptr) {

        char* fName = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, "Main", movieKey, 0));

        if (fName && Gods98::File_Exists(fName)) {
            Gods98::Movie_t* mov = Gods98::Movie_Load(fName);
            Front_PlayMovie(mov, skippable);
            Gods98::Movie_Free(mov);

            Gods98::Mem_Free(fName);

            /// CHANGE: No need to allocate memory for the string
            //Gods98::Mem_Free(fName);
        }
    }
}

// <LegoRR.exe @00415990>

void __cdecl LegoRR::Front_PlayLevelMovie(const char* levelName, bool32 skippable)
{

	if (levelName != nullptr) {

		char* fName = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, levelName, "Video", 0));

		if (fName) {
			if (Gods98::File_Exists(fName)) {
				Gods98::Movie_t* mov = Gods98::Movie_Load(fName);
				Front_PlayMovie(mov, skippable);
				Gods98::Movie_Free(mov);
			}
			Gods98::Mem_Free(fName);
		}

	}
}

// <LegoRR.exe @00415a10>

void __cdecl LegoRR::Front_LoadLevels(MenuSet* unused_mainMenuFull)
{
	char buff[100];

	frontGlobs.startMissionLink = Front_LevelSet_LoadLevelLinks(&frontGlobs.missionLevels, frontGlobs.missionLevels.idNames[0]);
	frontGlobs.startTutorialLink = Front_LevelSet_LoadLevelLinks(&frontGlobs.tutorialLevels, frontGlobs.tutorialLevels.idNames[0]);
	Front_Levels_ResetVisited();

	sint32 menuIDLevels = Front_GetMenuIDByName(frontGlobs.mainMenuSet, "Levels");
	sint32 menuIDTuto = Front_GetMenuIDByName(frontGlobs.mainMenuSet, "Tutorials");
	sint32 menuIDLoadSave = Front_GetMenuIDByName(frontGlobs.mainMenuSet, "Load Level Save");

	MenuItem_SelectData* loadSelectData = Front_MenuItem_CreateSelect(&frontGlobs.selectLoadSaveIndex, "", "",
												 -200, -100, 60, 5, -20, 200, -20, -40,
												 0, Front_Callback_SelectLoadSave,
												 frontGlobs.mainMenuSet->menus[menuIDLevels]);
	MenuItem* menuLoadSave = frontGlobs.mainMenuSet->menus[menuIDLoadSave]->items[0];
	MenuItem* loadSelectItem = Front_MenuItem_CreateBannerItem("", menuLoadSave->fontLo, menuLoadSave->fontHi,
													 0, 0, MenuItem_Type_Select,
													 true, loadSelectData, false);
	Front_Menu_AddMenuItem(frontGlobs.mainMenuSet->menus[menuIDLoadSave], loadSelectItem);

	MenuItem_SelectData* saveSelectData = Front_MenuItem_CreateSelect(&frontGlobs.selectLoadSaveIndex, "", "",
												 -200, -100, 60, 5, -20, 200, -20, -40,
												 0, Front_Callback_SelectLoadSave,
												 nullptr);
	MenuItem* templateItem = frontGlobs.mainMenuSet->menus[menuIDLoadSave]->items[0];
	MenuItem* saveSelectItem = Front_MenuItem_CreateBannerItem("", templateItem->fontLo, templateItem->fontHi,
													 0, 0, MenuItem_Type_Select,
													 true, saveSelectData, false);
	Front_Menu_AddMenuItem(frontGlobs.saveMenuSet->menus[0], saveSelectItem);

	sint32 i = 0;
	SaveData* currSave = frontGlobs.saveData;
	do {
		std::sprintf(buff, "%s %i",
					 Gods98::Config_GetTempStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, "Menu", "Save_Game", 0)),
					 ++i);
		Front_Util_StringReplaceChar(buff, '_', ' ');
		Front_Save_GetLevelCompleteWithPoints(currSave, buff);

		Front_MenuItem_AddSelectItem(loadSelectData, buff, true,
									 frontGlobs.mainMenuSet->menus[menuIDLoadSave]->items[0]->fontHi, 0, 0, false);
		Front_MenuItem_AddSelectItem(saveSelectData, buff, true,
									 frontGlobs.mainMenuSet->menus[menuIDLoadSave]->items[0]->fontHi, 0, 0, false);
		currSave = currSave + 1;
	} while ((sint32)currSave < (sint32)&frontGlobs.saveData[5]);

	Front_Save_LoadAllSaveFiles();

	MainMenuFull_AddMissionsDisplay(4, frontGlobs.startMissionLink, &frontGlobs.missionLevels,
									frontGlobs.mainMenuSet->menus[menuIDLevels],
									Front_Save_GetCurrentSaveData(), nullptr,
									Front_Callback_SelectMissionItem);

	MainMenuFull_AddMissionsDisplay(5, frontGlobs.startTutorialLink, &frontGlobs.tutorialLevels,
									frontGlobs.mainMenuSet->menus[menuIDTuto],
									Front_Save_GetCurrentSaveData(), nullptr,
									Front_Callback_SelectTutorialItem);
}

// Only called during Lego_Initialise.
// <LegoRR.exe @00415cf0>
void __cdecl LegoRR::Front_ResetSaveNumber(void)
{
	frontGlobs.saveNumber = -1;
}

// <LegoRR.exe @00415d00>

void __cdecl LegoRR::Front_LoadMenuTextWindow(const Gods98::Config* config, const char* configPath, MenuTextWindow* menuWnd)
{
	const char* str;
	Area2F area = { 0.0f };
	char* stringParts[5];
	char* value;

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Load", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->LoadText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Save", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->SaveText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Slot", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->SlotText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "SaveSel", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->SaveSelText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "LoadSel", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->LoadSelText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Level", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->LevelText, Front_Util_ReplaceTextSpaces(str));
	}

	str = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Tutorial", 0));
	if (str != nullptr) {
		std::strcpy(menuWnd->TutorialText, Front_Util_ReplaceTextSpaces(str));
	}

	value = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Window", 0));
	if (value != nullptr) {
		const uint32 numParts = Gods98::Util_Tokenise(value, stringParts, "|");
		if (numParts == 4) {
			area.x = (real32)std::atoi(stringParts[0]);
			menuWnd->WindowArea.x = area.x;
			area.y = (real32)std::atoi(stringParts[1]);
			menuWnd->WindowArea.y = area.y;
			area.width = (real32)std::atoi(stringParts[2]);
			menuWnd->WindowArea.width = area.width;
			area.height = (real32)std::atoi(stringParts[3]);
			menuWnd->WindowArea.height = area.height;
			menuWnd->textWindow = Gods98::TextWindow_Create(legoGlobs.fontStandard, &area, 0x200);
		}

	}

	value = Gods98::Config_GetStringValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, configPath, "Panel", 0));
	if (value != nullptr) {
		const uint32 numParts = Gods98::Util_Tokenise(value, stringParts, "|");
		if (numParts == 5 && stringParts[0] != nullptr) {

			menuWnd->PanelImage = Gods98::Image_LoadBMP(stringParts[0]);
			if (menuWnd->PanelImage != nullptr) {
				menuWnd->PanelArea.x = (real32)std::atoi(stringParts[1]);
				menuWnd->PanelArea.y = (real32)std::atoi(stringParts[2]);
				menuWnd->PanelArea.width = (real32)std::atoi(stringParts[3]);
				menuWnd->PanelArea.height = (real32)std::atoi(stringParts[4]);
				Gods98::Image_SetupTransBlack(menuWnd->PanelImage);
			}
		}

	}
}

// <LegoRR.exe @00416150>
bool32 __cdecl LegoRR::Front_LevelSelect_PlayLevelNameSFX(sint32 levelNumber)
{
	bool32 result;
	SFX_ID sfxType;
	char buff[128];
	
	std::sprintf(buff, "Stream_LevelName_Level%d", levelNumber);
	result = SFX_GetType(buff, &sfxType);
	if (result != 0) {
		result = SFX_Random_SetAndPlayGlobalSample(sfxType, nullptr);
	}
	return result;
}

// <LegoRR.exe @004161a0>
bool32 __cdecl LegoRR::Front_LevelSelect_PlayTutoLevelNameSFX(sint32 levelNumber)
{
	bool32 result;
	SFX_ID sfxType;
	char buff[128];
	
	std::sprintf(buff, "Stream_LevelName_TLevel%d", levelNumber);
	result = SFX_GetType(buff, &sfxType);
	if (result != 0) {
		result = SFX_Random_SetAndPlayGlobalSample(sfxType, nullptr);
	}
	return result;
}

// Load MenuSets and LevelSets
// <LegoRR.exe @004161f0>

void __cdecl LegoRR::Front_Initialise(const Gods98::Config* config)
{
	VC5_SYMPAD_Y(2, 5854);
	char* rockWipeFileName;
	if ((rockWipeFileName = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "MenuWipe"))) != nullptr) {
		if (::_strnicmp(rockWipeFileName, "Null", 4) != 0) {
			frontGlobs.rockWipeAnim = Gods98::Container_Load(nullptr, rockWipeFileName, "LWS", true);
		}
		Gods98::Mem_Free(rockWipeFileName);
	}
	else if ((rockWipeFileName = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "!MenuWipe"))) != nullptr) {
		if (!Gods98::Graphics_IsReduceAnimation() && ::_strnicmp(rockWipeFileName, "Null", 4) != 0) {
			frontGlobs.rockWipeAnim = Gods98::Container_Load(nullptr, rockWipeFileName, "LWS", true);
		}
		Gods98::Mem_Free(rockWipeFileName);
	}

	frontGlobs.saveTextWnd = (MenuTextWindow*)Gods98::Mem_Alloc(sizeof(MenuTextWindow));
	std::memset(frontGlobs.saveTextWnd, 0, sizeof(MenuTextWindow));
	Front_LoadMenuTextWindow(config, "Menu::SaveText", frontGlobs.saveTextWnd);

	frontGlobs.saveLevelWnd = (MenuTextWindow*)Gods98::Mem_Alloc(sizeof(MenuTextWindow));
	std::memset(frontGlobs.saveLevelWnd, 0, sizeof(MenuTextWindow));
	Front_LoadMenuTextWindow(config, "Menu::LevelText", frontGlobs.saveLevelWnd);

	char* str;

	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "Save_Game"))) != nullptr) {
		std::strcpy(frontGlobs.langSaveGame, Front_Util_ReplaceTextSpaces(str));
		Gods98::Mem_Free(str);
	}
	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "Load_Game"))) != nullptr) {
		std::strcpy(frontGlobs.langLoadGame, Front_Util_ReplaceTextSpaces(str));
		Gods98::Mem_Free(str);
	}
	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::Overwrite", "Title"))) != nullptr) {
		std::strcpy(frontGlobs.langOverwriteTitle, Front_Util_ReplaceTextSpaces(str));
		Gods98::Mem_Free(str);
	}
	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::Overwrite", "Text"))) != nullptr) {
		std::strcpy(frontGlobs.langOverwriteMessage, Front_Util_ReplaceTextSpaces(str));
		Gods98::Mem_Free(str);
	}
	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::Overwrite", "Ok"))) != nullptr) {
		std::strcpy(frontGlobs.langOverwriteOK, Front_Util_ReplaceTextSpaces(str));
	}
	if ((str = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu::Overwrite", "Cancel"))) != nullptr) {
		std::strcpy(frontGlobs.langOverwriteCancel, Front_Util_ReplaceTextSpaces(str));
	}

	frontGlobs.versionFont = legoGlobs.fontBriefingHi;
	frontGlobs.versionString = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Main", "Version"));
	frontGlobs.strDefaultLevelBMPS = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "DefaultLevelBMPS"));

	frontGlobs.rockWipeLight = Gods98::Container_MakeLight(legoGlobs.rootCont, Gods98::Container_Light::Directional, 0.8f, 0.8f, 0.8f);
	Gods98::Container_Hide(frontGlobs.rockWipeLight, true);

	frontGlobs.mainMenuSet = Front_LoadMenuSet(config, "MainMenuFull",
											   &frontGlobs.triggerCredits, Front_Callback_TriggerPlayCredits,
											   &frontGlobs.triggerQuitApp, nullptr,
											   -1);

	frontGlobs.saveMenuSet = Front_LoadMenuSet(config, "SaveMenu",
											   &frontGlobs.triggerBackSave, Front_Callback_TriggerBackSave,
											   -1);

	Front_LoadLevelSet(legoGlobs.config, &frontGlobs.missionLevels, "StartLevel");
	Front_LoadLevelSet(legoGlobs.config, &frontGlobs.tutorialLevels, "TutorialStartLevel");

	Front_LoadLevels(frontGlobs.mainMenuSet);

	frontGlobs.pausedMenuSet = Front_LoadMenuSet(config, "PausedMenu",
												 &frontGlobs.triggerContinueMission, nullptr,
												 &frontGlobs.sliderGameSpeed, Front_Callback_SliderGameSpeed,
												 &frontGlobs.sliderSFXVolume, Front_Callback_SliderSoundVolume,
												 &frontGlobs.sliderMusicVolume, Front_Callback_SliderMusicVolume,
												 &frontGlobs.sliderBrightness, Front_Callback_SliderBrightness,
												 &frontGlobs.cycleHelpWindow, Front_Callback_CycleHelpWindow,
												 &frontGlobs.triggerReplayObjective, Front_Callback_TriggerReplayObjective,
												 &frontGlobs.triggerQuitMission, nullptr,
												 &frontGlobs.triggerRestartMission, nullptr,
												 &frontGlobs.cycleWallDetail, Front_Callback_CycleWallDetail,
												 &frontGlobs.cycleMusicOn, Front_Callback_CycleMusic,
												 &frontGlobs.cycleSFXOn, Front_Callback_CycleSound,
												 &frontGlobs.cycleAutoGameSpeed, Front_Callback_CycleAutoGameSpeed,
												 -1);

	frontGlobs.optionsMenuSet = Front_LoadMenuSet(config, "OptionsMenu",
												  &frontGlobs.sliderGameSpeed, Front_Callback_SliderGameSpeed,
												  &frontGlobs.sliderSFXVolume, Front_Callback_SliderSoundVolume,
												  &frontGlobs.sliderMusicVolume, Front_Callback_SliderMusicVolume,
												  &frontGlobs.sliderBrightness, Front_Callback_SliderBrightness,
												  &frontGlobs.cycleHelpWindow, Front_Callback_CycleHelpWindow,
												  &frontGlobs.triggerReplayObjective, Front_Callback_TriggerReplayObjective,
												  &frontGlobs.triggerContinueMission, nullptr,
												  -1);

	frontGlobs.sliderSFXVolume = 8;
	frontGlobs.triggerContinueMission = false;
	frontGlobs.sliderBrightness = 5;
	frontGlobs.cycleHelpWindow = 1;
	frontGlobs.triggerReplayObjective = false;
	frontGlobs.sliderGameSpeed = Front_CalcSliderGameSpeed();
	frontGlobs.sliderMusicVolume = Front_CalcSliderCDVolume();
	frontGlobs.saveMenuHasNoData = false;

	frontGlobs.maxLevelScreens = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "MaxLevelScreens")) ?
		Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "MaxLevelScreens")) : "");
	if (frontGlobs.maxLevelScreens == 0)
		frontGlobs.maxLevelScreens = 1;

	frontGlobs.unused_zero_864 = 0;

	frontGlobs.saveImageBigSize.width = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "SaveImage", "BigWidth")) ?
		Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "SaveImage", "BigWidth")) : "");
	if (frontGlobs.saveImageBigSize.width == 0)
		frontGlobs.saveImageBigSize.width = 80;

	frontGlobs.saveImageBigSize.height = std::atoi(Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "SaveImage", "BigHeight")) ?
		Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "Menu", "SaveImage", "BigHeight")) : "");
	if (frontGlobs.saveImageBigSize.height == 0)
		frontGlobs.saveImageBigSize.height = 60;

	Front_Save_SetShouldClearUnlockedLevels(true);
}

// <LegoRR.exe @00416910>
void __cdecl LegoRR::Front_SaveOptionParameters(void)
{
	SaveData* currSave = Front_Save_GetCurrentSaveData();
	if (currSave != nullptr) {
		currSave->SliderGameSpeed = frontGlobs.sliderGameSpeed;
		//currSave->SliderMusicVolume = frontGlobs.sliderMusicVolume;
		currSave->SliderSoundVolume = frontGlobs.sliderSFXVolume;
		currSave->SliderBrightness = frontGlobs.sliderBrightness;
	}
}

// <LegoRR.exe @00416940>
void __cdecl LegoRR::Front_LoadOptionParameters(bool32 loadOptions, bool32 resetFront)
{
	if (resetFront) {
		// Reset frontEnd triggers/selections.
		frontGlobs.triggerQuitApp = false;
		frontGlobs.selectMissionIndex = -1;
		frontGlobs.selectTutorialIndex = -1;
		frontGlobs.triggerContinueMission = false;
	}

	if (loadOptions) {
		// Reset options sliders.
		if (frontGlobs.selectLoadSaveIndex != -1 && Front_Save_GetCurrentSaveData() != nullptr) {

			SaveData* currSave = Front_Save_GetCurrentSaveData();
			frontGlobs.sliderGameSpeed = currSave->SliderGameSpeed;
			frontGlobs.sliderSFXVolume = currSave->SliderSoundVolume;
			frontGlobs.sliderBrightness = currSave->SliderBrightness;
		}
		else {
			// Set defaults
			frontGlobs.sliderGameSpeed = 1; // 100% (out of 200%)
			frontGlobs.sliderSFXVolume = 8; // 80&
			frontGlobs.sliderBrightness = 5; // 100%
		}
	}
}

// <LegoRR.exe @004169c0>
void __cdecl LegoRR::Front_PrepareScreenMenuType(Menu_ScreenType screenType)
{
	switch (screenType) {
	case Menu_Screen_Title:
		frontGlobs.selectLoadSaveIndex = -1;
		Front_LoadOptionParameters(true, true);
		if (Front_Save_GetCurrentSaveData() != nullptr) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
		}
		else if (frontGlobs.shouldClearUnlockedLevels) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, true);
		}
		Front_Levels_UpdateAvailable(frontGlobs.startTutorialLink, nullptr, &frontGlobs.tutorialLevels, frontGlobs.mainMenuSet->menus[2]->items[1]->itemData.select, false);
		break;

	case Menu_Screen_Missions:
		Front_LoadOptionParameters(true, true);
		if (Front_Save_GetCurrentSaveData() != nullptr) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
		}
		else if (frontGlobs.shouldClearUnlockedLevels) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, true);
		}
		Front_Levels_UpdateAvailable(frontGlobs.startTutorialLink, nullptr, &frontGlobs.tutorialLevels, frontGlobs.mainMenuSet->menus[2]->items[1]->itemData.select, false);
		break;

	case Menu_Screen_Training:
		Front_LoadOptionParameters(true, true);
		if (Front_Save_GetCurrentSaveData() != nullptr) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
		}
		else if (frontGlobs.shouldClearUnlockedLevels) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, true);
		}
		Front_Levels_UpdateAvailable(frontGlobs.startTutorialLink, nullptr, &frontGlobs.tutorialLevels, frontGlobs.mainMenuSet->menus[2]->items[1]->itemData.select, false);
		break;

	case Menu_Screen_Load_unused:
		Front_LoadOptionParameters(false, true);
		break;

	case Menu_Screen_Save:
		Front_LoadOptionParameters(false, true);
		if (Front_Save_GetCurrentSaveData() != nullptr) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, Front_Save_GetCurrentSaveData()->missionsTable, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, false);
		}
		else if (frontGlobs.shouldClearUnlockedLevels) {
			Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr, &frontGlobs.missionLevels, frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select, true);
			frontGlobs.saveMenuHasNoData = true;
		}
		Front_Levels_UpdateAvailable(frontGlobs.startTutorialLink, nullptr, &frontGlobs.tutorialLevels, frontGlobs.mainMenuSet->menus[2]->items[1]->itemData.select, false);
		break;
	}

	Front_Save_SetShouldClearUnlockedLevels(true);
}

// <LegoRR.exe @00416c80>
bool32 __cdecl LegoRR::Front_RunScreenMenuType(Menu_ScreenType screenType)
{
	MenuSet* menuSet = frontGlobs.mainMenuSet;
	Front_PrepareScreenMenuType(screenType);
	SFX_AddToQueue(SFX_AmbientMusicLoop, Gods98::SoundMode::Loop);

	switch (screenType) {
	case Menu_Screen_Title:
		// MainMenuFull::Menu1 "Main"
		Front_RunScreenMenu(menuSet, 0);
		break;
	case Menu_Screen_Missions:
		// MainMenuFull::Menu2 "Missions"
		Front_RunScreenMenu(menuSet, 1);
		break;
	case Menu_Screen_Training:
		// MainMenuFull::Menu3 "Training_Missions"
		Front_RunScreenMenu(menuSet, 2);
		break;
	case Menu_Screen_Save:
		// SaveMenu::Menu1 "Load_A_Saved_Game"  (save a game)
		Front_RunScreenMenu(frontGlobs.saveMenuSet, 0);
		break;
	}

	Gods98::Sound3D_Stream_Stop(true);
	Gods98::Sound3D_Stream_Stop(false);
	return false;
}

// <LegoRR.exe @00416d00>

bool32 __cdecl LegoRR::Front_IsFrontEndEnabled(void)
{
	const char *keyPath;
	BoolTri frontEndSetting;
	
	keyPath = Gods98::Config_BuildStringID(legoGlobs.gameName, "Main", "FrontEnd", 0);
	frontEndSetting = Gods98::Config_GetBoolValue(legoGlobs.config, keyPath);
	if ((frontEndSetting == BOOL3_TRUE) && (Gods98::Main_ProgrammerMode() < 3)) {
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @00416d50>
bool32 __cdecl LegoRR::Front_IsMissionSelected(void)
{
	return (frontGlobs.selectMissionIndex != -1);
}

// <LegoRR.exe @00416d60>
bool32 __cdecl LegoRR::Front_IsTutorialSelected(void)
{
	return (frontGlobs.selectTutorialIndex != -1);
}

// <LegoRR.exe @00416d70>
const char* __cdecl LegoRR::Front_GetSelectedLevel(void)
{
	sint32 setIndex;

	if (Front_IsMissionSelected()) {
		setIndex = Front_LevelLink_FindSetIndexOf(frontGlobs.startMissionLink, frontGlobs.selectMissionIndex);
		if (setIndex != -1) {
			return frontGlobs.missionLevels.idNames[setIndex];
		}
		setIndex = 0;
	}
	else {
		// The original (C) falls off the end when no tutorial is selected: eax still holds the false result.
		setIndex = Front_IsTutorialSelected();
		if (setIndex != 0) {
			setIndex = Front_LevelLink_FindSetIndexOf(frontGlobs.startTutorialLink, frontGlobs.selectTutorialIndex);
			if (setIndex != -1) {
				return frontGlobs.tutorialLevels.idNames[setIndex];
			}
			setIndex = 0;
		}
	}
	return (const char*)setIndex;
}

// <LegoRR.exe @00416dd0>
bool32 __cdecl LegoRR::Front_IsTriggerAppQuit(void)
{

	return frontGlobs.triggerQuitApp;

}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Front_IsTriggerMissionQuit(void)
{
	return (frontGlobs.triggerQuitMission != 0);
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Front_IsTriggerMissionRestart(void)
{
	return frontGlobs.triggerRestartMission != 0;
}

// <LegoRR.exe @00416e00>
LegoRR::LevelSet* __cdecl LegoRR::Front_Levels_GetTutoOrMissions(void)
{
	return (Front_IsTutorialSelected() ? &frontGlobs.tutorialLevels : &frontGlobs.missionLevels);
}

// <LegoRR.exe @00416e20>
sint32 __cdecl LegoRR::Front_LevelSet_IndexOf(LevelSet* levelSet, const char* levelName)
{
	for (sint32 i = 0; i < levelSet->count; i++) {

		/// TODO: Case-insensitive comparison here, but case-sensitive comparisons are used by all other functions.
		if (!(::_stricmp(levelName, levelSet->idNames[i])))
			return i;
	}
	return -1;
}

// Resets links and recurse callback states. Required after RunThroughRecurse function.
// <LegoRR.exe @00416e70>
void __cdecl LegoRR::Front_Levels_ResetVisited(void)
{
	for (sint32 i = 0; i < frontGlobs.missionLevels.count; i++) {

		if (frontGlobs.missionLevels.levels[i]) {
			frontGlobs.missionLevels.levels[i]->visited = false;
			frontGlobs.missionLevels.visitedList[i] = false;
		}
	}

	for (sint32 i = 0; i < frontGlobs.tutorialLevels.count; i++) {

		if (frontGlobs.tutorialLevels.levels[i]) {
			frontGlobs.tutorialLevels.levels[i]->visited = false;
			frontGlobs.tutorialLevels.visitedList[i] = false;
		}
	}
}

// <LegoRR.exe @00416ed0>
void __cdecl LegoRR::Front_LevelSet_SetLinkVisited(LevelSet* levelSet, const char* levelName, bool32 visited)
{
	for (sint32 i = 0; i < levelSet->count; i++) {

		if (std::strcmp(levelSet->idNames[i], levelName) == 0) {
			levelSet->visitedList[i] = visited;
			return;
		}
	}
}

// <LegoRR.exe @00416f40>
bool32 __cdecl LegoRR::Front_LevelSet_IsLinkVisited(LevelSet* levelSet, const char* levelName)
{
	for (sint32 i = 0; i < levelSet->count; i++) {

		if (std::strcmp(levelSet->idNames[i], levelName) == 0) {
			return levelSet->visitedList[i];
		}
	}
	return false;
}

// <LegoRR.exe @00416fb0>
void __cdecl LegoRR::Front_LevelSet_SetLevelLink(LevelSet* levelSet, const char* levelName, LevelLink* link)
{
	for (sint32 i = 0; i < levelSet->count; i++) {
		if (std::strcmp(levelSet->idNames[i], levelName) == 0) {
			levelSet->levels[i] = link;
			return;
		}
	}
}

// <LegoRR.exe @00417020>
LegoRR::LevelLink* __cdecl LegoRR::Front_LevelSet_GetLevelLink(LevelSet* levelSet, const char* levelName)
{
	for (sint32 i = 0; i < levelSet->count; i++) {

		if (std::strcmp(levelSet->idNames[i], levelName) == 0) {
			return levelSet->levels[i];
		}
	}
	return nullptr;
}

// <LegoRR.exe @00417090>

LegoRR::LevelLink* __cdecl LegoRR::Front_LevelSet_LoadLevelLinks(LevelSet* levelSet, OPTIONAL const char* levelName)
{
	if (levelName != nullptr) {
		if (!Front_LevelSet_IsLinkVisited(levelSet, levelName)) {
			LevelLink* link = (LevelLink*)Gods98::Mem_Alloc(0x14);
			Front_LevelSet_SetLinkVisited(levelSet, levelName, true);
			Front_LevelSet_SetLevelLink(levelSet, levelName, link); // Null can safely be passed to this function
			if (link != nullptr) {
				sint32 setIndex = Front_LevelSet_IndexOf(levelSet, levelName);
				if (setIndex != -1) {
					uint32 numParts;
					char* linkNames[15]; // Maximum of 15 linked levels
					char* levelLinksStr = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "LevelLinks"));
					link->setIndex = setIndex;

					if (levelLinksStr != nullptr) {
						if ((numParts = Gods98::Util_Tokenise(levelLinksStr, linkNames, ",")) != 0) {
							link->linkLevels = (LevelLink**)Gods98::Mem_Alloc(numParts * sizeof(LevelLink*));

							uint32 i;
							for (i = 0; i < numParts; i++) {
								link->linkLevels[i] = Front_LevelSet_LoadLevelLinks(levelSet, linkNames[i]);
							}
							link->linkCount = i;
							return link;
						}
					}
					else {
						link->linkLevels = nullptr;
						link->linkCount = 0;
						return link;
					}
				}
				Gods98::Mem_Free(link);
				return nullptr;
			}
		}
		else {
			return Front_LevelSet_GetLevelLink(levelSet, levelName);
		}
	}
	return nullptr;
}

// <LegoRR.exe @004171c0>
bool32 __cdecl LegoRR::Front_LevelLink_RunThroughLinks(LevelLink* startLink, LevelLink_RunThroughLinksCallback callback, void* data)
{
	if (startLink != nullptr && !startLink->visited) {
		startLink->visited = true;

		if (callback(startLink, data)) {
			return true;
		}

		// linkLevels is null if there are no links.
		if (startLink->linkLevels) {
			for (uint32 i = 0; i < startLink->linkCount; i++) {

				if (Front_LevelLink_RunThroughLinks(startLink->linkLevels[i], callback, data)) {
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00417240>
bool32 __cdecl LegoRR::Front_LevelLink_Callback_IncCount(LevelLink* link, void* pCount)
{
	(*(sint32*)pCount)++;
	return false;
}

// <LegoRR.exe @00417250>
bool32 __cdecl LegoRR::Front_LevelLink_Callback_FindByLinkIndex(LevelLink* link, void* data)
{
	SearchLevelIdentifier_10* search = (SearchLevelIdentifier_10*)data;
	if (search->searchIndex == search->currentIndex) {
		search->resultLink = link;
		search->resultIndex = search->currentIndex;
		return true;
	}

	search->currentIndex++;
	return false;
}

// <LegoRR.exe @00417280>
LegoRR::LevelLink* __cdecl LegoRR::Front_LevelLink_FindByLinkIndex(LevelLink* startLink, sint32 linkIndex)
{
	SearchLevelIdentifier_10 search;
	search.resultLink = nullptr;
	search.searchIndex = linkIndex;
	search.currentIndex = 0;
	search.resultIndex = 0;

	if (Front_LevelLink_RunThroughLinks(startLink, Front_LevelLink_Callback_FindByLinkIndex, &search)) {
		Front_Levels_ResetVisited();
		return search.resultLink;
	}
	Front_Levels_ResetVisited();
	return nullptr;
}

// <LegoRR.exe @004172d0>
sint32 __cdecl LegoRR::Front_LevelLink_FindSetIndexOf(LevelLink* startLink, sint32 linkIndex)
{
	LevelLink* link = Front_LevelLink_FindByLinkIndex(startLink, linkIndex);

	return (link ? link->setIndex : -1);
}

// <LegoRR.exe @004172f0>

void __cdecl LegoRR::Front_Levels_UpdateAvailable_Recursive(LevelLink* link, SearchLevelSelectInfo_14* search, bool32 unlocked)
{
	if (link != nullptr && !link->visited) {
		SaveRewardFlags completed;
		VC5_SYMPAD_Y(1, 6614);

		if (Gods98::Main_ProgrammerMode() >= 2 || Gods98::Main_IsLevelsOpen()) {
			search->keepLocked = false;
		}
		link->visited = true;

		if (search->saveReward != nullptr && Gods98::Main_ProgrammerMode() < 2 && !Gods98::Main_IsLevelsOpen()) {
			completed = (SaveRewardFlags)(search->saveReward[link->setIndex].flags & SAVEREWARD_FLAG_COMPLETED);
		}
		else {
			completed = (SaveRewardFlags)(search->keepLocked == 0);
		}

		if (!completed && !unlocked && !search->selectData->selItemList[search->index].frontEndOpen) {
			search->selectData->selItemList[search->index].flags &= ~SELECTITEM_FLAG_ENABLED;
		}
		else {
			search->selectData->selItemList[search->index].flags |= SELECTITEM_FLAG_ENABLED;
		}
		search->index++;

		for (uint32 i = 0; i < link->linkCount; i++) {
			Front_Levels_UpdateAvailable_Recursive(link->linkLevels[i], search, completed);
		}
	}
}

// <LegoRR.exe @004173e0>
void __cdecl LegoRR::Front_Levels_UpdateAvailable(LevelLink* startLink, OPTIONAL SaveReward* saveReward,
                                                   LevelSet* levelSet, MenuItem_SelectData* selectData, bool32 keepLocked)
{
	SearchLevelSelectInfo_14 search;
	
	search.saveReward = saveReward;
	search.levelSet = levelSet;
	search.selectData = selectData;
	search.index = 0;
	search.keepLocked = keepLocked;
	Front_Levels_UpdateAvailable_Recursive(startLink, &search, true);
	Front_Levels_ResetVisited();
}

// <LegoRR.exe @00417460>

void __cdecl LegoRR::Front_Callback_SelectMissionItem(real32 elapsedAbs, sint32 selectIndex)
{
	char buffMsg[300];

	MenuTextWindow* menuTextWnd = frontGlobs.saveLevelWnd;
	Gods98::Font* font = (frontGlobs.mainMenuSet)->menus[1]->menuFont;
	LevelLink* link = Front_LevelLink_FindByLinkIndex(frontGlobs.startMissionLink, selectIndex);
	const char* langName = frontGlobs.missionLevels.langNames[link->setIndex];

	char buffLevel[64] = { 0 };

	SaveData* currSave = Front_Save_GetCurrentSaveData();
	frontGlobs.levelSelectLastNumber = frontGlobs.levelSelectHoverNumber;
	frontGlobs.levelSelectHoverNumber = link->setIndex + 1; // 1-indexed

	if (Gods98::Main_IsTesterCall()) {
		std::sprintf(buffLevel, " (Level %d)", (sint32)(link->setIndex + 1));
	}

	// Fallback to ID name when language name (cfg: FullName) isn't defined.
	if (langName == nullptr || *langName == '\0') {
		langName = frontGlobs.missionLevels.idNames[link->setIndex];
	}

	if (menuTextWnd->textWindow != nullptr) {
		if (g_levelSelectPrinting) {
			Gods98::TextWindow_PrintF(menuTextWnd->textWindow, langName);

			if (Gods98::Main_IsTesterCall()) {
				Gods98::TextWindow_PrintF(menuTextWnd->textWindow, buffLevel);
			}
		}
	}
	else {
		uint32 strWidth = Gods98::noinline(Font_GetStringWidth)(font, langName);
		sint32 nameX = ((sint32)Gods98::appWidth() / 2) - ((sint32)strWidth / 2);
		sint32 nameY = 390;

		Front_LevelSelect_LevelNamePrintF(font, nameX, nameY, langName);
	}

	if (currSave != nullptr &&
		(currSave->missionsTable[link->setIndex].flags & SAVEREWARD_FLAG_COMPLETED) &&
		!(currSave->missionsTable[link->setIndex].flags & SAVEREWARD_FLAG_TUTORIAL))
	{
		VC5_SYMPAD_Y(2, 6772);
		std::sprintf(buffMsg, " %s (%i)", Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "Level_Completed")), Front_Save_GetLevelScore(link->setIndex, currSave));
		Front_Util_StringReplaceChar(buffMsg, '_', ' ');
	}
	else {
		const char* incompleteText = Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, "Menu", "Level_Incomplete"));

		std::sprintf(buffMsg, " %s", incompleteText);
		Front_Util_StringReplaceChar(buffMsg, '_', ' ');
	}

	if (menuTextWnd->textWindow != nullptr && g_levelSelectPrinting) {
		/* Ahhh, lovely... nested printf calls without sanitization,
			it may be possible to intentionally corrupt memory with this. */
		Gods98::TextWindow_PrintF(menuTextWnd->textWindow, buffMsg);
		if (frontGlobs.levelSelectHoverNumber != frontGlobs.levelSelectLastNumber) {
			frontGlobs.levelSelectSFXStopped = true;
			frontGlobs.levelSelectSFXTimer = 0.0f;
		}

		if (frontGlobs.levelSelectSFXStopped) {
			frontGlobs.levelSelectSFXTimer += elapsedAbs;

			if ((frontGlobs.levelSelectSFXTimer * STANDARD_FRAMERATE) > 500.0f) {
				if ((sint32)frontGlobs.levelSelectHoverNumber > 8) {
					if (Front_LevelSelect_PlayLevelNameSFX(frontGlobs.levelSelectHoverNumber - 8)) {
						frontGlobs.levelSelectSFXStopped = false;
					}
				}
				else {
					if (Front_LevelSelect_PlayTutoLevelNameSFX(frontGlobs.levelSelectHoverNumber)) {
						frontGlobs.levelSelectSFXStopped = false;
					}
				}
			}
		}
	}

	g_levelSelectPrinting = false;
}

// <LegoRR.exe @00417700>
void __cdecl LegoRR::Front_Callback_SelectTutorialItem(real32 elapsedAbs, sint32 selectIndex)
{
	MenuTextWindow* saveLevelWnd = frontGlobs.saveLevelWnd;
	const LevelLink* link = Front_LevelLink_FindByLinkIndex(frontGlobs.startTutorialLink, selectIndex);
	const char* langLevelName = frontGlobs.tutorialLevels.langNames[link->setIndex];

	frontGlobs.levelSelectLastNumber = frontGlobs.levelSelectHoverNumber;
	frontGlobs.levelSelectHoverNumber = (link->setIndex + 1);

	// Fallback to config level ID name if no language name is defined.
	// Note that normally langName will be replaced with its idName if langName is null (but not empty).
	if (langLevelName == nullptr || langLevelName[0] == '\0') {
		langLevelName = frontGlobs.tutorialLevels.idNames[link->setIndex];
	}

	if (saveLevelWnd->textWindow != nullptr && g_levelSelectPrinting) {
		Gods98::TextWindow_PrintF(saveLevelWnd->textWindow, langLevelName);

		if (frontGlobs.levelSelectHoverNumber != frontGlobs.levelSelectLastNumber) {
			frontGlobs.levelSelectSFXStopped = true;
			frontGlobs.levelSelectSFXTimer = 0.0f;
		}

		// See if we've hovered long enough to play the level name SFX.
		if (frontGlobs.levelSelectSFXStopped) {
			frontGlobs.levelSelectSFXTimer += elapsedAbs;
			if (frontGlobs.levelSelectSFXTimer * STANDARD_FRAMERATE > 500.0f) {

				if (Front_LevelSelect_PlayTutoLevelNameSFX(frontGlobs.levelSelectHoverNumber)) {
					frontGlobs.levelSelectSFXStopped = false;
				}
			}
		}
	}

	g_levelSelectPrinting = false;
}

VC5_SYMPAD_Y(1, 6946);
// <LegoRR.exe @004177e0>

bool32 __cdecl LegoRR::Front_LevelInfo_Callback_AddItem(LevelLink* link, void* data)
{
	SearchLevelSelectAdd* search = (SearchLevelSelectAdd*)data;

	const char* levelName = search->levelSet->idNames[link->setIndex];

	const char* str;
	sint32 frontEndX;
	sint32 frontEndY;
	sint32 frontEndOpen;

	if (Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FrontEndX")) != nullptr) {
		str = Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FrontEndX"));
	}
	else {
		str = "";
	}
	frontEndX = std::atoi(str);

	if (Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FrontEndY")) != nullptr) {
		str = Gods98::Config_GetTempStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FrontEndY"));
	}
	else {
		str = "";
	}
	frontEndY = std::atoi(str);

	frontEndOpen = Gods98::Config_GetBoolValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FrontEndOpen"));
	if (frontEndOpen == 2) {
		frontEndOpen = 0;
	}

	char* menuBMP = Gods98::Config_GetStringValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "MenuBMP"));

	if (menuBMP != nullptr) {
		Front_MenuItem_AddSelectItem(search->itemData, menuBMP, false, nullptr, frontEndX, frontEndY, (bool32)frontEndOpen);
		Gods98::Mem_Free(menuBMP);
		return false;
	}

	char buff[1024];
	std::strcpy(buff, frontGlobs.strDefaultLevelBMPS);
	Front_MenuItem_AddSelectItem(search->itemData, buff, false, nullptr, frontEndX, frontEndY, (bool32)frontEndOpen);
	return false;
}

// <LegoRR.exe @004179b0>
void __cdecl LegoRR::MainMenuFull_AddMissionsDisplay(sint32 valueOffset, LevelLink* startLink, LevelSet* levelSet, Menu* menu,
													 SaveData* saveData, OPTIONAL Menu* nextMenu, MenuItem_SelectCallback callback)
{
	SearchLevelSelectAdd search;
	MenuItem_SelectData* select;
	uint32 count;

	search.levelSet = levelSet;
	search.menu_4 = menu;
	search.itemData = nullptr;
	search.saveData = saveData;
	count = 0;

	Front_LevelLink_RunThroughLinks(startLink, Front_LevelLink_Callback_IncCount, &count);
	Front_Levels_ResetVisited();

	select = Front_MenuItem_CreateSelect(&((sint32*)&frontGlobs.triggerCredits)[valueOffset], "", "", 0, 0, 0, count, 0, 0, 0, 0, 0, callback, nextMenu);
	Front_Menu_AddMenuItem(menu, Front_MenuItem_CreateBannerItem("Levels!!!", nullptr, nullptr, 0, 0, MenuItem_Type_Select, true, select, false));

	search.itemData = select;
	Front_LevelLink_RunThroughLinks(startLink, Front_LevelInfo_Callback_AddItem, &search);
	Front_Levels_ResetVisited();
}

// <LegoRR.exe @00417a90>

bool32 __cdecl LegoRR::Front_Save_ReadSaveFile(uint32 saveIndex, OUT SaveData* saveData, bool32 readOnly)
{
	if (saveIndex < _countof(frontGlobs.saveData)) {
		char buff[100];
		std::sprintf(buff, "%s\\%i.sav", "Saves", saveIndex);

		Gods98::File* file = Gods98::File_Open(buff, "rb");
		if (file != nullptr) {
			uint32 tutorialCount;
			uint32 missionsCount;
			missionsCount = 0;
			tutorialCount = 0;

			// Read the save header.
			Gods98::File_Read(saveData, (sizeof(SaveData) - 0x8), 1, file);

			// Count the actual number of missions.
			Front_LevelLink_RunThroughLinks(frontGlobs.startMissionLink, Front_LevelLink_Callback_IncCount, &missionsCount);

			Front_Levels_ResetVisited();

			Front_LevelLink_RunThroughLinks(frontGlobs.startTutorialLink, Front_LevelLink_Callback_IncCount, &tutorialCount);

			Front_Levels_ResetVisited();

			// Check if the mission count is correct.
			if (saveData->missionsCount != missionsCount && !readOnly) {
				Front_Save_WriteSaveFiles(saveIndex, nullptr);

				// Clear the corrupt save data.
				std::memset(saveData, 0, sizeof(SaveData));

				return false;
			}

			// Allocate and read the save missions table.
			saveData->missionsTable = (SaveReward*)Gods98::Mem_Alloc(saveData->missionsCount * sizeof(SaveReward));
			Gods98::File_Read(saveData->missionsTable, sizeof(SaveReward), saveData->missionsCount, file);

			Gods98::File_Close(file);
			return true;
		}

		// File doesn't exist, so write an empty save file.
		if (!readOnly) {
			Front_Save_WriteSaveFiles(saveIndex, nullptr);
		}
	}
	return false;
}

// <LegoRR.exe @00417bd0>

bool32 __cdecl LegoRR::Front_Save_WriteSaveFiles(uint32 saveIndex, OPTIONAL const SaveData* saveData)
{
	if (saveIndex < _countof(frontGlobs.saveData)) {
		char buff[100];
		std::sprintf(buff, "%s\\%i.sav", "Saves", saveIndex);

		if (saveData != nullptr) {
			uint32 missionsCount = 0;
			Front_LevelLink_RunThroughLinks(frontGlobs.startMissionLink, Front_LevelLink_Callback_IncCount, &missionsCount);
			Front_Levels_ResetVisited();

			if (missionsCount != saveData->missionsCount) {
				Front_Save_WriteSaveFiles(saveIndex, nullptr);
				return true;
			}

			Gods98::File* file = Gods98::File_Open(buff, "wb");
			if (file != nullptr) {
				Gods98::File_Write(saveData, (sizeof(SaveData) - 0x8), 1, file);

				if (saveData->missionsCount != 0) {
					Gods98::File_Write(saveData->missionsTable, sizeof(SaveReward), saveData->missionsCount, file);
				}

				Gods98::File_Close(file);

				std::sprintf(buff, "%s\\%i.osf", "Saves", saveIndex);
				ObjectRecall_SaveRROSFile(buff);

				return true;
			}
		}
		else {
			Gods98::File_MakeDir("Saves");

			Gods98::File* file = Gods98::File_Open(buff, "wb");
			if (file != nullptr) {
				SaveData save = { 0 };
				SaveReward mission = { SAVEREWARD_FLAG_NONE };

				save.SliderSoundVolume = 7;
				save.SliderMusicVolume = 5;
				save.SliderBrightness = 5;
				save.SliderGameSpeed = 1;

				save.missionsCount = 0;
				Front_LevelLink_RunThroughLinks(frontGlobs.startMissionLink, Front_LevelLink_Callback_IncCount, &save.missionsCount);
				Front_Levels_ResetVisited();

				Gods98::File_Write(&save, (sizeof(SaveData) - 0x4), 1, file);

				for (uint32 i = 0; i < save.missionsCount; i++) {
					Gods98::File_Write(&mission, sizeof(SaveReward), 1, file);
				}

				Gods98::File_Close(file);
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @00417df0>
void __cdecl LegoRR::Front_Save_LoadAllSaveFiles(void)
{
	for (uint32 i = 0; i < _countof(frontGlobs.saveData); i++) {

		if (!(Gods98::Main_GetFlags() & Gods98::MainFlags::MAIN_FLAG_CLEANSAVES)) {
			// Read the save file into the save data table.
			if (!Front_Save_ReadSaveFile(i, &frontGlobs.saveData[i], false)) {
				// Calling the same function again may look dumb,
				//  but Front_Save_ReadSaveFile will create a blank save file on failure if !readOnly.
				Front_Save_ReadSaveFile(i, &frontGlobs.saveData[i], false);
			}
		} else {
			// Overwrite the save file with an empty save.
			Front_Save_WriteSaveFiles(i, nullptr);
			// Read the empty save file into the save data table.
			Front_Save_ReadSaveFile(i, &frontGlobs.saveData[i], false);
		}
	}
}

// <LegoRR.exe @00417e50>
LegoRR::SaveData* __cdecl LegoRR::Front_Save_GetSaveDataAt(sint32 saveIndex)
{

	if (saveIndex < 6 && saveIndex >= 0) {

		return &frontGlobs.saveData[saveIndex];
	}
	return nullptr;
}

// <LegoRR.exe @00417e70>
LegoRR::SaveData* __cdecl LegoRR::Front_Save_GetCurrentSaveData(void)
{
	if (frontGlobs.saveNumber != -1) {
		return Front_Save_GetSaveDataAt(frontGlobs.saveNumber);
	}
	return nullptr;
}

// <LegoRR.exe @00417e90>
sint32 __cdecl LegoRR::Front_Save_GetSaveNumber(void)
{
	return frontGlobs.saveNumber;
}

// <LegoRR.exe @00417ea0>
void __cdecl LegoRR::Front_Save_SetSaveNumber(sint32 saveNumber)
{
	frontGlobs.saveNumber = saveNumber;
}

// <LegoRR.exe @00417f20>
void __cdecl LegoRR::Front_Save_SetSaveStruct18(const SaveStruct_18* savestruct18)
{
	SaveData* currSave = Front_Save_GetCurrentSaveData();
	if (currSave != nullptr) {
		std::memcpy(&currSave->saveStruct18_1c, savestruct18, sizeof(SaveStruct_18));
	}
}

// <LegoRR.exe @00417fc0>
bool32 __cdecl LegoRR::Front_Save_WriteCurrentSaveFiles(void)
{
	SaveData* currSave = Front_Save_GetCurrentSaveData();
	return Front_Save_WriteSaveFiles(frontGlobs.saveNumber, currSave);
}

// <LegoRR.exe @00417fe0>
bool32 __cdecl LegoRR::Front_Save_GetHasNoSaveData(void)
{
	return frontGlobs.saveMenuHasNoData;
}

// <LegoRR.exe @00417ff0>
void __cdecl LegoRR::Front_Save_SetHasNoSaveData(bool32 state)
{
	frontGlobs.saveMenuHasNoData = state;
}

// <LegoRR.exe @00418000>
void __cdecl LegoRR::Front_Save_WriteEmptySaveFiles(void)
{
	// Clear the current save file.
	Front_Save_WriteSaveFiles(Front_Save_GetSaveNumber(), nullptr);

	// Reset all levels to their default locked state.
	MenuItem_SelectData* select = frontGlobs.mainMenuSet->menus[1]->items[1]->itemData.select;
	Front_Levels_UpdateAvailable(frontGlobs.startMissionLink, nullptr, &frontGlobs.missionLevels, select, true);
}

// <LegoRR.exe @00418040>
void __cdecl LegoRR::Front_Save_CopySaveData(OUT SaveData* saveData)
{
	if (Front_Save_GetCurrentSaveData() != nullptr) {
		std::memcpy(saveData, Front_Save_GetCurrentSaveData(), sizeof(SaveData));

		saveData->missionsTable = (SaveReward*)Gods98::Mem_Alloc(saveData->missionsCount * sizeof(SaveReward));
		if (saveData->missionsTable != nullptr) {
			std::memcpy(saveData->missionsTable, Front_Save_GetCurrentSaveData()->missionsTable, saveData->missionsCount * sizeof(SaveReward));
		}
	}
}

// <LegoRR.exe @004180c0>
void __cdecl LegoRR::Front_Save_SetSaveData(const SaveData* saveData)
{
	if (Front_Save_GetCurrentSaveData() != nullptr) {
		if (Front_Save_GetCurrentSaveData()->missionsTable != nullptr) {
			Gods98::Mem_Free(Front_Save_GetCurrentSaveData()->missionsTable);
		}

		std::memcpy(Front_Save_GetCurrentSaveData(), saveData, sizeof(SaveData));

		Front_Save_GetCurrentSaveData()->missionsTable = saveData->missionsTable;
	}
}

// <LegoRR.exe @00418110>
void __cdecl LegoRR::Front_Save_SetShouldClearUnlockedLevels(bool32 state)
{
	frontGlobs.shouldClearUnlockedLevels = state;
}

// <LegoRR.exe @00418120>
bool32 __cdecl LegoRR::Front_Save_IsGame100Percented(void)
{
	SaveData* currSave = Front_Save_GetCurrentSaveData();
	if (currSave != nullptr) {
		uint32 completion = 0;
		uint32 i = 8;
		if (i < Front_Save_GetCurrentSaveData()->missionsCount) {
			do {
				completion += (sint32)Front_Save_GetCurrentSaveData()->missionsTable[i].reward.items[Reward_Score].percentFloat;
				i++;
			} while (i < Front_Save_GetCurrentSaveData()->missionsCount);
		}

		if ((completion / (Front_Save_GetCurrentSaveData()->missionsCount - 8)) > 99) {
			return true;
		}
	}
	return false;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004a1f40> 'Samples.'
__declspec(selectany) unsigned char unused_004a1f40[8] = { 0x53, 0x61, 0x6d, 0x70, 0x6c, 0x65, 0x73, 0x00 };
// <LegoRR.exe @004d7908>
__declspec(selectany) char unused_004d7908[512] = { 0 };
// <LegoRR.exe @004db848>
__declspec(selectany) char unused_004db848[8] = { 0 };
// <LegoRR.exe @004db8d8>
__declspec(selectany) char unused_004db8d8[4] = { 0 };
// <LegoRR.exe @00557844>
__declspec(selectany) char unused_00557844[12] = { 0 };
}
