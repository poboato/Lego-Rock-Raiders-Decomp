/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"
#define UMI_P1(p) extern int p
#define UMI_P2(p) UMI_P1(p##a); UMI_P1(p##b)
#define UMI_P4(p) UMI_P2(p##a); UMI_P2(p##b)
#define UMI_P8(p) UMI_P4(p##a); UMI_P4(p##b)
#define UMI_P16(p) UMI_P8(p##a); UMI_P8(p##b)
#define UMI_P32(p) UMI_P16(p##a); UMI_P16(p##b)
#define UMI_P64(p) UMI_P32(p##a); UMI_P32(p##b)
#define UMI_P128(p) UMI_P64(p##a); UMI_P64(p##b)


/* vcmatch-c @00410670 */
#include <stdlib.h>
struct AS_Image { char _pad0[0x4 - 0x0]; uint32 width; uint32 height; char _pad1[0x20 - 0xc]; };
struct AS_MenuItem_SelectItem { uint32 flags; char * banner; struct AS_Image * images[3]; sint32 frontEndX; sint32 frontEndY; bool32 frontEndOpen; };
struct AS_MenuItem_SelectData { struct AS_MenuItem_SelectItem * selItemList; uint32 * widths[3]; uint32 * heights[3]; sint32 selItemCount; char _pad0[0x5c - 0x20]; };
// <LegoRR.exe @00410740>
void __cdecl Front_MenuItem_AddSelectItem(struct AS_MenuItem_SelectData* selectData, char* bannerOrBMPName, bool32 flag4,
										  void* hiFont, sint32 frontEndX, sint32 frontEndY, bool32 frontEndOpen)
{
	extern void* __cdecl Util_StrIStr(char * str1, char * str2);
	extern uint32 __cdecl Util_Tokenise(char * str, char ** argv, char * sep);
	extern void* __cdecl Front_Cache_LoadImage(const char* filename);
	extern void __cdecl Image_SetPenZeroTrans(void * image);
	extern void* __cdecl Front_Util_StrCpy(char * str);
	extern uint32 __cdecl _noinline_Font_GetStringWidth(void* font, const char* msg, ...);
	extern uint32 __cdecl Font_GetHeight(void * font);
	struct AS_MenuItem_SelectItem* newSelItems;
	uint32* newWidths[3];
	uint32* newHeights[3];
	sint32 i;

	if (selectData->selItemList != NULL) {
		newSelItems = (struct AS_MenuItem_SelectItem*)realloc(selectData->selItemList, (selectData->selItemCount + 1) * sizeof(struct AS_MenuItem_SelectItem));
		for (i = 0; i < 3; i++) {
			newWidths[i]  = (uint32*)realloc(selectData->widths[i], selectData->selItemCount * sizeof(uint32) + sizeof(uint32));
			newHeights[i] = (uint32*)realloc(selectData->heights[i], selectData->selItemCount * sizeof(uint32) + sizeof(uint32));
		}
	}
	else {
		newSelItems = (struct AS_MenuItem_SelectItem*)malloc((selectData->selItemCount + 1) * sizeof(struct AS_MenuItem_SelectItem));
		for (i = 0; i < 3; i++) {
			newWidths[i]  = (uint32*)malloc(selectData->selItemCount * sizeof(uint32) + sizeof(uint32));
			newHeights[i] = (uint32*)malloc(selectData->selItemCount * sizeof(uint32) + sizeof(uint32));
		}
	}

	if (newSelItems != NULL) {
		selectData->selItemList = newSelItems;
		selectData->selItemList[selectData->selItemCount].banner = NULL;
		selectData->selItemList[selectData->selItemCount].flags = (flag4 ? 0x4 : 0);
		for (i = 0; i < 3; i++) {
			selectData->widths[i]  = newWidths[i];
			selectData->heights[i] = newHeights[i];
		}

		if (bannerOrBMPName != NULL && Util_StrIStr(bannerOrBMPName, ".bmp")) {
			char* stringParts[3];
			Util_Tokenise(bannerOrBMPName, stringParts, ",");
			selectData->selItemList[selectData->selItemCount].flags |= 0x2;

			for (i = 0; i < 3; i++) {
				struct AS_Image* image = (struct AS_Image*)Front_Cache_LoadImage(stringParts[i]);
				selectData->selItemList[selectData->selItemCount].images[i] = image;
				image = selectData->selItemList[selectData->selItemCount].images[i];
				if (image != NULL) Image_SetPenZeroTrans(image);

				selectData->widths[i][selectData->selItemCount]  = image->width;
				selectData->heights[i][selectData->selItemCount] = image->height;
			}
			selectData->selItemList[selectData->selItemCount].frontEndX = frontEndX;
			selectData->selItemList[selectData->selItemCount].frontEndY = frontEndY;
			selectData->selItemList[selectData->selItemCount].frontEndOpen = frontEndOpen;
			selectData->selItemCount++;
			return;
		}

		selectData->selItemList[selectData->selItemCount].flags |= 0x1;
		selectData->selItemList[selectData->selItemCount].banner = (char*)Front_Util_StrCpy(bannerOrBMPName);
		selectData->selItemList[selectData->selItemCount].frontEndX = frontEndX;
		selectData->selItemList[selectData->selItemCount].frontEndY = frontEndY;
		selectData->selItemList[selectData->selItemCount].frontEndOpen = frontEndOpen;

		selectData->widths[2][selectData->selItemCount] = _noinline_Font_GetStringWidth(hiFont, bannerOrBMPName);
		selectData->widths[1][selectData->selItemCount] = selectData->widths[2][selectData->selItemCount];
		selectData->widths[0][selectData->selItemCount] = selectData->widths[1][selectData->selItemCount];
		selectData->heights[2][selectData->selItemCount] = Font_GetHeight(hiFont);
		selectData->heights[1][selectData->selItemCount] = selectData->heights[2][selectData->selItemCount];
		selectData->heights[0][selectData->selItemCount] = selectData->heights[1][selectData->selItemCount];

		selectData->selItemCount++;
	}
}
/* end @00410670 */


/* vcmatch-c @00411460 */
/* VC5 symbol-counter phase: 19-29 file-scope declarations here (24 used) keep the default case's
   rcX sum in stock order (15-17 and 31-33 also do; other counts swap two loads). */
UMI_P16(gib_pad_a); UMI_P8(gib_pad_b);
struct GIB_Image { char _pad0[4]; uint32 width; uint32 height; };
struct GIB_Slider { char _pad0[0xc]; sint32 x2; sint32 y2; char _pad1[0x24 - 0x14]; struct GIB_Image* imageCapRight; struct GIB_Image* imagePlusLo; };
struct GIB_Item { char* banner; uint32 length; void* fontHi; void* fontLo; struct GIB_Slider* slider; sint32 itemType;
	sint32 x1; sint32 y1; sint32 centerOffLo; sint32 centerOffHi; bool32 isImageItem; struct GIB_Image* imageLo; struct GIB_Image* imageHi; };
struct GIB_Menu { char _pad0[0x18]; struct GIB_Item** items; sint32 itemCount; sint32 itemCapacity; sint32 itemFocus; bool32 closed; sint32 x; sint32 y; };
// <LegoRR.exe @00411530>
bool32 __cdecl Front_Menu_GetItemBounds(struct GIB_Menu* menu, sint32 itemIndex, sint32* rcX, sint32* rcY, sint32* rcWidth, sint32* rcHeight)
{
	/* Stock form: upper bound only, Select returns FALSE, image sizes are field reads, and the item is
	   re-read through menu->items[itemIndex] after every store through an out pointer. Reading x1/y1
	   through menu->items[itemIndex] (VC5 CSEs it with `item`) gives stock's operand order in the sums. */
	extern uint32 __cdecl _noinline_Font_GetStringWidth(void* font, const char* msg, ...);
	extern uint32 __cdecl Font_GetHeight(void* font);
	struct GIB_Item* item;
	struct GIB_Slider* slider;
	sint32 sw, itemX, itemY, sliderX, sliderY, bannerWidth, fontHeight, capWidth, plusWidth;

	if (itemIndex >= menu->itemCount) {
		return FALSE;
	}

	item = menu->items[itemIndex];
	switch (item->itemType) {
	case 3: /* MenuItem_Type_Slider */
		slider = item->slider;
		itemX = item->centerOffHi + menu->x + menu->items[itemIndex]->x1;
		itemY = menu->y + menu->items[itemIndex]->y1;
		bannerWidth = (sint32)_noinline_Font_GetStringWidth((menu->itemFocus == itemIndex) ? item->fontHi : item->fontLo, item->banner);
		fontHeight = (sint32)Font_GetHeight((menu->itemFocus == itemIndex) ? menu->items[itemIndex]->fontHi : menu->items[itemIndex]->fontLo);
		sliderX = slider->x2 + item->x1 + menu->x;
		sliderY = slider->y2 + item->y1 + menu->y;
		capWidth  = (slider->imageCapRight ? slider->imageCapRight->width : 0);
		plusWidth = (slider->imagePlusLo   ? slider->imagePlusLo->width   : 0);
		sw = plusWidth + capWidth + 104; /* HARDCODED slider bar width */
		*rcX = (itemX < sliderX) ? itemX : sliderX;
		*rcY = (itemY < sliderY) ? itemY : sliderY;
		*rcWidth = (itemX + bannerWidth > sliderX + sw) ? (itemX + bannerWidth) : (sliderX + sw);
		*rcHeight = (fontHeight + itemY > sliderY + 20) ? (fontHeight + itemY) : (sliderY + 20);
		*rcWidth  -= *rcX;
		*rcHeight -= *rcY;
		return TRUE;

	case 6: /* MenuItem_Type_Select */
		return FALSE;

	default:
		*rcX = menu->items[itemIndex]->x1 + item->centerOffHi + menu->x;
		*rcY = menu->items[itemIndex]->y1 + menu->y;
		if (menu->items[itemIndex]->isImageItem) {
			*rcWidth  = ((menu->itemFocus == itemIndex) ? menu->items[itemIndex]->imageHi : menu->items[itemIndex]->imageLo)->width;
			*rcHeight = (menu->itemFocus == itemIndex) ? menu->items[itemIndex]->imageHi->height : menu->items[itemIndex]->imageLo->height;
		}
		else {
			*rcWidth  = (sint32)_noinline_Font_GetStringWidth((menu->itemFocus == itemIndex) ? menu->items[itemIndex]->fontHi : menu->items[itemIndex]->fontLo, menu->items[itemIndex]->banner);
			*rcHeight = (sint32)Font_GetHeight((menu->itemFocus == itemIndex) ? menu->items[itemIndex]->fontHi : menu->items[itemIndex]->fontLo);
		}
		return TRUE;
	}
}
/* end @00411460 */


/* vcmatch-c @00411930 */
/* VC5 symbol-counter phase: 259-290 file-scope declarations here (274 used; 170-201 before the sidecar was put
   in disc order, 2026-11-29) give stock's base/index
   order in the typed-character store (valuePtr loaded before caretPos); other counts swap them. */
UMI_P128(umi_pad_a); UMI_P128(umi_pad_b); UMI_P16(umi_pad_c); UMI_P2(umi_pad_d);
// <LegoRR.exe @00411a00>
void* __cdecl Front_Menu_UpdateMenuItemsInput(real32 elapsed, void* menuArg)
{
	/* C: VC5 orders the text-shift loops' address as base + index here, as stock does (C++ gives index + base). */
	struct UMI_Item { char* banner; uint32 length; void* fontHi; void* fontLo; void* itemData; sint32 itemType; };
	struct UMI_Menu { char _pad0[0x18]; struct UMI_Item** items; sint32 itemCount; sint32 itemCapacity; sint32 itemFocus; bool32 closed; };
	struct UMI_Cycle { char** nameList; uint32 cycleCount; sint32 nameCount; sint32* valuePtr; sint32 x2, y2; void (__cdecl* callback)(sint32); };
	struct UMI_TextInput { char* valuePtr; sint32 length; sint32 caretPos; sint32 bufferLength; };
	struct UMI_Slider { sint32* valuePtr; sint32 valueMin; sint32 valueMax; sint32 x2, y2; void (__cdecl* callback)(sint32); };
	struct UMI_RealSlider { real32* valuePtr; real32 valueMin; real32 valueMax; real32 valueStep; sint32 x2, y2; void (__cdecl* callback)(real32); };
	struct UMI_Trigger { bool32* valuePtr; bool32 end; void (__cdecl* callback)(void); };
	struct UMI_Select { char _pad0[0x28]; sint32* valuePtr; char _pad1[0x4c - 0x2c]; sint32 scrollStart; char _pad2[0x54 - 0x50];
		void (__cdecl* callback)(real32, sint32); void* nextMenu; };
	struct UMI_SelectCounts { char _pad0[0x1c]; sint32 selItemCount; char _pad1[0x38 - 0x20]; sint32 scrollCount; };
	struct UMI_MenuSet { void** menus; };
	struct UMI_Globs { char _pad0[4]; struct UMI_MenuSet* mainMenuSet; char _pad1[0xc - 8]; struct UMI_MenuSet* saveMenuSet; char _pad2[0x530 - 0x10]; uint32 rockWipeFlags; };
	struct UMI_Input { char prevKey_Map[256]; char _pad0[0x180 - 0x100]; char Key_Map[256]; };
	extern struct UMI_Globs frontGlobs;
	extern struct UMI_Input INPUT;
	extern const uint32 c_keyCharMap[256];
	extern sint32 g_saveMenuSelectedIndex;
	extern sint32 g_saveMenuOutputSelectedIndex;
	extern bool32 __cdecl Front_Menu_FindItemUnderMouse(void* menu, sint32* index);
	extern bool32 __cdecl Front_MenuItem_CheckNotInTutoAnyTutorialFlags(struct UMI_Item* item);
	extern bool32 __cdecl Front_GetMousePressedState(void);
	extern bool32 __cdecl SFX_Random_PlaySoundNormal(sint32 sfxID, bool32 loop);
	extern bool32 __cdecl Front_MenuItem_SliderHandleInput(void* menu, struct UMI_Item* item, void* slider);
	extern sint32 __cdecl Front_MenuItem_Select_TestStringCollision(void* menu, struct UMI_Item* item, void* select);
#define UMI_KEYPRESSED(k) (INPUT.Key_Map[(k)] && (INPUT.prevKey_Map[(k)] ^ INPUT.Key_Map[(k)]))
	struct UMI_Menu* menu = (struct UMI_Menu*)menuArg;
	sint32 findIndex = -1;
	bool32 isHandled = FALSE;
	struct UMI_Item* menuItem;
	bool32 isPressed;
	sint32 i, j;
	char* buf;

	if (menu->itemFocus >= 0) {
		menuItem = menu->items[menu->itemFocus];
	}
	else {
		menuItem = NULL;
	}

	if (frontGlobs.rockWipeFlags & 0x2) {
		return menu;
	}

	isPressed = TRUE;
	if (menuItem == NULL && menu->itemFocus >= 0) {
		menu->closed = TRUE;
	}

	if (Front_Menu_FindItemUnderMouse(menu, &findIndex)) {
		menu->itemFocus = findIndex;
		menuItem = menu->items[findIndex];
	}

	if (Front_MenuItem_CheckNotInTutoAnyTutorialFlags(menuItem)) {
		return menu;
	}

	if (!Front_GetMousePressedState() || !Front_Menu_FindItemUnderMouse(menu, &findIndex)) {
		isPressed = FALSE;
	}

	if (menuItem == NULL && menu->itemFocus < 0) {
		return menu;
	}

	if (UMI_KEYPRESSED(0xcd) || isPressed) {
		SFX_Random_PlaySoundNormal(0x13, FALSE);

		switch (menuItem->itemType) {
		case 3:
			{
				struct UMI_Slider* slider = (struct UMI_Slider*)menuItem->itemData;
				if (!isPressed) {
					(*slider->valuePtr)++;
					if (*slider->valuePtr > slider->valueMax) {
						*slider->valuePtr = slider->valueMax;
					}
					isHandled = FALSE;
					if (slider->callback != NULL) {
						slider->callback(*slider->valuePtr);
					}
				}
				else {
					Front_MenuItem_SliderHandleInput(menu, menuItem, slider);
					if (slider->callback != NULL) {
						slider->callback(*slider->valuePtr);
					}
				}
			}
			break;
		case 4:
			{
				struct UMI_RealSlider* realSlider = (struct UMI_RealSlider*)menuItem->itemData;
				*realSlider->valuePtr = realSlider->valueStep + *realSlider->valuePtr;
				if (*realSlider->valuePtr > realSlider->valueMax) {
					*realSlider->valuePtr = realSlider->valueMax;
				}
				isHandled = isPressed;
				if (realSlider->callback != NULL) {
					realSlider->callback(*realSlider->valuePtr);
				}
			}
			break;
		case 2:
			{
				struct UMI_TextInput* textInput = (struct UMI_TextInput*)menuItem->itemData;
				textInput->caretPos++;
				if (textInput->caretPos > textInput->length - 1) {
					textInput->caretPos = textInput->length - 1;
				}
				isHandled = isPressed;
			}
			break;
		case 0:
			{
				struct UMI_Cycle* cycle;
				isHandled = isPressed;
				cycle = (struct UMI_Cycle*)menuItem->itemData;
				*cycle->valuePtr = (*cycle->valuePtr + 1) % cycle->nameCount;
				if (cycle->callback != NULL) {
					cycle->callback(*cycle->valuePtr);
				}
			}
			break;
		case 6:
			{
				struct UMI_Select* select = (struct UMI_Select*)menuItem->itemData;
				const sint32 selIndex = Front_MenuItem_Select_TestStringCollision(menu, menuItem, select);
				if (isPressed) {
					switch (selIndex) {
					case -2:
						if (select->scrollStart < (sint32)(((struct UMI_SelectCounts*)select)->selItemCount - ((struct UMI_SelectCounts*)select)->scrollCount)) {
							select->scrollStart++;
						}
						break;
					case -3:
						if (select->scrollStart > 0) {
							select->scrollStart--;
						}
						break;
					case -1:
						break;
					default:
						if (select->nextMenu != NULL) {
							*select->valuePtr = selIndex;
							if (select->callback != NULL) {
								select->callback(elapsed, selIndex);
							}
							if (((void*)menu == frontGlobs.mainMenuSet->menus[3]) || ((void*)menu == frontGlobs.saveMenuSet->menus[0])) {
								g_saveMenuSelectedIndex = selIndex;
								g_saveMenuOutputSelectedIndex = selIndex;
							}
							return select->nextMenu;
						}
						else {
							*select->valuePtr = selIndex;
							if (select->callback != NULL) {
								select->callback(elapsed, selIndex);
							}
							menu->closed = TRUE;
							if (((void*)menu == frontGlobs.mainMenuSet->menus[3]) || ((void*)menu == frontGlobs.saveMenuSet->menus[0])) {
								g_saveMenuSelectedIndex = selIndex;
								g_saveMenuOutputSelectedIndex = selIndex;
							}
						}
						break;
					}
				}
			}
			break;
		}
	}

	if (UMI_KEYPRESSED(0xcb)) {
		switch (menuItem->itemType) {
		case 3:
			{
				struct UMI_Slider* slider = (struct UMI_Slider*)menuItem->itemData;
				(*slider->valuePtr)--;
				if (*slider->valuePtr < slider->valueMin) {
					*slider->valuePtr = slider->valueMin;
				}
				if (slider->callback != NULL) {
					slider->callback(*slider->valuePtr);
				}
			}
			break;
		case 4:
			{
				struct UMI_RealSlider* realSlider = (struct UMI_RealSlider*)menuItem->itemData;
				*realSlider->valuePtr -= realSlider->valueStep;
				if (*realSlider->valuePtr < realSlider->valueMin) {
					*realSlider->valuePtr = realSlider->valueMin;
				}
				if (realSlider->callback != NULL) {
					realSlider->callback(*realSlider->valuePtr);
				}
			}
			break;
		case 2:
			{
				struct UMI_TextInput* textInput = (struct UMI_TextInput*)menuItem->itemData;
				textInput->caretPos--;
				if (textInput->caretPos < 0) {
					textInput->caretPos = 0;
				}
			}
			break;
		case 0:
			{
				struct UMI_Cycle* cycle = (struct UMI_Cycle*)menuItem->itemData;
				(*cycle->valuePtr)--;
				if (*cycle->valuePtr < 0) {
					*cycle->valuePtr = cycle->nameCount - 1;
				}
			}
			break;
		}
	}

	if (isPressed && !isHandled) {
		switch (menuItem->itemType) {
		case 5:
			return menuItem->itemData;
		case 1:
			{
				struct UMI_Trigger* trigger = (struct UMI_Trigger*)menuItem->itemData;
				if (trigger->callback != NULL) {
					trigger->callback();
				}
				if (trigger->end) {
					menu->closed = TRUE;
					*trigger->valuePtr = TRUE;
				}
			}
			break;
		case 0:
			{
				struct UMI_Cycle* cycle = (struct UMI_Cycle*)menuItem->itemData;
				*cycle->valuePtr = (*cycle->valuePtr + 1) % cycle->nameCount;
			}
			break;
		}
	}

	if (menuItem->itemType == 2) {
		struct UMI_TextInput* textInput = (struct UMI_TextInput*)menuItem->itemData;
		for (i = 0; i < 256; i++) {
			if (UMI_KEYPRESSED(i)) {
				if (i == 0x0e && textInput->caretPos > 0) {
					for (j = textInput->caretPos; j < textInput->length; j++) {
						textInput->valuePtr[j - 1] = textInput->valuePtr[j];
					}
					textInput->caretPos--;
					textInput->length--;
				}
				if (textInput->length != textInput->bufferLength && textInput->caretPos < textInput->bufferLength - 1 &&
					c_keyCharMap[i] != 0)
				{
					for (j = textInput->length - 1; j >= textInput->caretPos; j--) {
						textInput->valuePtr[j + 1] = textInput->valuePtr[j];
					}
					buf = textInput->valuePtr;
					buf[textInput->caretPos] = (char)c_keyCharMap[i];
					if (INPUT.Key_Map[0x2a] || INPUT.Key_Map[0x36]) {
						buf = textInput->valuePtr;
						buf[textInput->caretPos] -= 32;
					}
					textInput->caretPos++;
					textInput->length++;
				}
			}
		}
	}
#undef UMI_KEYPRESSED
	return menu;
}
/* end @00411930 */


/* vcmatch-c @00412900 */
// <LegoRR.exe @004129d0>
void __cdecl Front_MenuItem_DrawSelectTextWindow(void** pMenu)
{
	/* The original reads *pMenu into a local for the outer test, then re-reads it after the calls. */
	struct Point2F { real32 x; real32 y; };
	struct DSTW_Wnd { void* textWindow; void* PanelImage; real32 WindowArea[4]; real32 x, y, width, height;
		char _pad0[0x528 - 0x28]; char LevelText[256]; char TutorialText[256]; };
	struct DSTW_MenuSet { void** menus; uint32 menuCount; };
	struct DSTW_Globs { char _pad0[4]; struct DSTW_MenuSet* mainMenuSet; char _pad1[0x5d8 - 8]; struct DSTW_Wnd* saveLevelWnd; };
	extern struct DSTW_Globs frontGlobs;
	extern bool32 g_levelSelectPrinting;
	extern void __cdecl Image_DisplayScaled(void* img, void* src, struct Point2F* pos, struct Point2F* size);
	extern void __cdecl TextWindow_Update(void* w, uint32 pos, real32 counter, sint32* lpLines);
	extern void __cdecl TextWindow_Clear(void* w);
	extern void __cdecl TextWindow_PrintF(void* w, const char* msg, ...);
	struct DSTW_Wnd* menuWnd = frontGlobs.saveLevelWnd;

	void* menu = *pMenu;
	if (menu == frontGlobs.mainMenuSet->menus[1] || menu == frontGlobs.mainMenuSet->menus[2]) {
		void* image = menuWnd->PanelImage;
		if (image) {
			struct Point2F destPos;
			struct Point2F destSize;
			destPos.x = menuWnd->x;
			destPos.y = menuWnd->y;
			destSize.x = menuWnd->width;
			destSize.y = menuWnd->height;
			Image_DisplayScaled(image, NULL, &destPos, &destSize);
		}
		if (menuWnd->textWindow) {
			TextWindow_Update(menuWnd->textWindow, 0, 1.0f, NULL);
			TextWindow_Clear(menuWnd->textWindow);
			TextWindow_PrintF(menuWnd->textWindow, "\n");
			if (*pMenu == frontGlobs.mainMenuSet->menus[1] && menuWnd->LevelText) {
				TextWindow_PrintF(menuWnd->textWindow, menuWnd->LevelText);
				TextWindow_PrintF(menuWnd->textWindow, "\n");
			}
			if (*pMenu == frontGlobs.mainMenuSet->menus[2] && menuWnd->TutorialText) {
				TextWindow_PrintF(menuWnd->textWindow, menuWnd->TutorialText);
				TextWindow_PrintF(menuWnd->textWindow, "\n");
			}
			g_levelSelectPrinting = TRUE;
		}
	}
}
/* end @00412900 */

/* vcmatch-c @00417360 */
struct FS_RewardLevelItem { char _pad0[0x38]; real32 percentFloat; char _pad1[0x210 - 0x3c]; };
struct FS_RewardLevel { char _pad0[0x1cec]; struct FS_RewardLevelItem items[10]; };
struct FS_SaveReward { uint32 flags; struct FS_RewardLevel reward; };
struct FS_SaveData { char _pad0[0x34]; struct FS_SaveReward* missionsTable; };
// <LegoRR.exe @00417430>
sint32 __cdecl Front_Save_GetLevelScore(uint32 index, const struct FS_SaveData* saveData)
{
	return (sint32)saveData->missionsTable[index].reward.items[9].percentFloat;
}
/* end @00417360 */


/* vcmatch-c @00417de0 */
// <LegoRR.exe @00417eb0>
void __cdecl Front_Save_SetLevelCompleted(uint32 levelIndex)
{
	struct SaveReward { uint32 flags; char reward[0x318c]; };
	struct SaveData { char _pad0[0x18]; uint32 missionsCount; char _pad1[0x34 - 0x1c]; struct SaveReward* missionsTable; };
	extern void* __cdecl Front_Save_GetCurrentSaveData(void);
	extern bool32 __cdecl Front_IsTutorialSelected(void);
	struct SaveData* currSave = (struct SaveData*)Front_Save_GetCurrentSaveData();
	if (currSave != NULL) {
		if (!Front_IsTutorialSelected() && levelIndex >= 8) {
			if (levelIndex <= currSave->missionsCount)
				currSave->missionsTable[levelIndex].flags |= 0x1;
		}
		else if (levelIndex < 8) {
			currSave->missionsTable[levelIndex].flags |= 0x1;
			currSave->missionsTable[levelIndex].flags |= 0x2;
		}
	}
}
/* end @00417de0 */


/* vcmatch-c @00417e70 */
#include <string.h>
// <LegoRR.exe @00417f40>
bool32 __cdecl Front_Save_SetRewardLevel(sint32 levelIndex, const void* rewardLevel)
{
	struct SaveReward { uint32 flags; char reward[0x318c]; };
	struct SaveData { char _pad0[0x18]; uint32 missionsCount; char _pad1[0x34 - 0x1c]; struct SaveReward* missionsTable; };
	extern void* __cdecl Front_Save_GetCurrentSaveData(void);
	struct SaveData* currSave = (struct SaveData*)Front_Save_GetCurrentSaveData();
	if (currSave != NULL && levelIndex < (sint32)currSave->missionsCount) {
		memcpy(&currSave->missionsTable[levelIndex].reward, rewardLevel, 0x318c);
		return TRUE;
	}
	return FALSE;
}
/* end @00417e70 */


/* vcmatch-c @00417ec0 */
// <LegoRR.exe @00417f90>
void* __cdecl Front_Save_GetRewardLevel(sint32 levelIndex)
{
	struct SaveReward { uint32 flags; char reward[0x318c]; };
	struct SaveData { char _pad0[0x18]; uint32 missionsCount; char _pad1[0x34 - 0x1c]; struct SaveReward* missionsTable; };
	extern void* __cdecl Front_Save_GetCurrentSaveData(void);
	struct SaveData* currSave = (struct SaveData*)Front_Save_GetCurrentSaveData();
	if (currSave) {
		if (levelIndex < (sint32)currSave->missionsCount) {
			return &currSave->missionsTable[levelIndex].reward;
		}
	}
	return NULL;
}
/* end @00417ec0 */
