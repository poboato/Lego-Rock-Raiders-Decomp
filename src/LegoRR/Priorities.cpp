// Priorities.cpp : 
//

#include "Priorities.h"
#include "SFX.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Input.h"
#include "AITask.h"
#include "Panels.h"
#include "ToolTip.h"
#include "Text.h"
#include "Interface.h"
#include "Lego.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a8ee8>
uint32 s_PriorityList_Index = AI_Priority_Count;
// <LegoRR.exe @004a8eec>
AI_Priority s_PriorityList_Type = AI_Priority_Count;
// <LegoRR.exe @00500f00>
Priorities_Globs prioritiesGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0045cdc0>
/* <PriorityType> <LangName>[|LangSFX]:<NormalImage>:<Pressedmage>:<OffImage> */

void __cdecl LegoRR::Priorities_LoadImages(const Gods98::Config* config, const char* gameName)
{
	AI_Priority priorityType;
	char* stringParts[10];
	char* stringPartsSub[10];
	char buff[512];
	
	const char* arrayID = Config_ID(gameName, "PriorityImages");
	const Gods98::Config* prop = Config_FindArray(config, arrayID);
	while (prop != nullptr) {
		if (AIPriority_GetType(prop->itemName, &priorityType)) {
			std::sprintf(buff, "%s", prop->dataString);
			Gods98::Util_Tokenise(buff, stringParts, ":");
			int numSubParts = Gods98::Util_Tokenise(stringParts[0], stringPartsSub, "|");
			prioritiesGlobs.langPriorityName[priorityType] = Gods98::Util_StrCpy(stringPartsSub[0]);

			if (numSubParts == 2) {
				SFX_GetType(stringPartsSub[1], &prioritiesGlobs.sfxPriorityName[priorityType]);
			}

			prioritiesGlobs.priorityImage[priorityType] =      Gods98::Image_LoadBMPScaled(stringParts[1], 0, 0);
			prioritiesGlobs.priorityPressImage[priorityType] = Gods98::Image_LoadBMPScaled(stringParts[2], 0, 0);
			prioritiesGlobs.priorityOffImage[priorityType] =   Gods98::Image_LoadBMPScaled(stringParts[3], 0, 0);
		}
		prop = Config_GetNextItem(prop);
	}
}

// <LegoRR.exe @0045cf00>
void __cdecl LegoRR::Priorities_Reset(void)
{
	for (uint32 i = 0; i < prioritiesGlobs.count; i++) {
		prioritiesGlobs.buttonTypes[i] = prioritiesGlobs.initialTypes[i];
		AITask_Game_SetPriorityValue(prioritiesGlobs.buttonTypes[i], prioritiesGlobs.initialValues[i]);
		AITask_Game_SetPriorityOff(prioritiesGlobs.buttonTypes[i], prioritiesGlobs.initialOff[i]);
	}
}

// <LegoRR.exe @0045cf50>
bool32 __cdecl LegoRR::Priorities_LoadLevel(const Gods98::Config* config, const char* gameName, const char* levelName)
{
	const char* arrayID;
	const Gods98::Config* prop;
	prioritiesGlobs.count = 0;
	arrayID = Config_ID(gameName, levelName, "Priorities");
	// -FC, create this instead of reusing levelName pointer 10 times
	AI_Priority locAiPro;
	for (prop = Config_FindArray(config, arrayID); prop != nullptr; prop = Config_GetNextItem(prop)) {
		if (AIPriority_GetType(Gods98::Config_GetItemName(prop), &locAiPro)) {
			prioritiesGlobs.buttonTypes[prioritiesGlobs.count] = locAiPro;
			prioritiesGlobs.initialTypes[prioritiesGlobs.count] = locAiPro;
			// -FC, prios start at 80 and dec by 5 each
			prioritiesGlobs.initialValues[prioritiesGlobs.count] =	(prioritiesGlobs.count * -PRIO_INC) + MAX_PRIO;
			AITask_Game_SetPriorityValue(locAiPro,prioritiesGlobs.initialValues[prioritiesGlobs.count]);
			if (Gods98::Util_GetBoolFromString(Gods98::Config_GetDataString(prop)) == BOOL3_TRUE) {
				/* Priority needs to be explicitly defined as ON in Lego.cfg */
				AITask_Game_SetPriorityOff(locAiPro, FALSE);
				prioritiesGlobs.initialOff[prioritiesGlobs.count] = FALSE;
			}
			else {
				AITask_Game_SetPriorityOff(locAiPro, TRUE);
				prioritiesGlobs.initialOff[prioritiesGlobs.count] = TRUE;
			}
			prioritiesGlobs.count++;
		}
	}
	return TRUE;
}

// <LegoRR.exe @0045d060>

void __cdecl LegoRR::Priorities_LoadPositions(const Gods98::Config* config, const char* gameName)
{
	const char* keyPath;
	char* parts[16];

	for (uint32 i = 0; i < AI_Priority_Count; i++) {
		char orderName[4];
		_itoa((int)i+1, orderName, 10);
		keyPath = Config_ID(gameName, "PrioritiesImagePositions", &orderName);

		char* positionStr = (char*)Gods98::Config_GetTempStringValue(config, keyPath);
		if (positionStr != nullptr) {
			Gods98::Util_Tokenise(positionStr, parts, ",");
			prioritiesGlobs.buttonPoints[i].x = (float)std::atoi(parts[0]);
			prioritiesGlobs.buttonPoints[i].y = (float)std::atoi(parts[1]);
		}

	}
}

// <LegoRR.exe @0045d110>
bool32 __cdecl LegoRR::Priorities_HandleInput(uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftButtonLast, bool32 leftReleased)
{
	Point2F panelPos;
	Point2F hoverPt;
	uint32 hoverHeight;
	uint32 hoverWidth;
	Gods98::Image* image;
	// -FC, if panel is closed and not sliding we can activate it
	if (!Panel_IsFullyClosed(Panel_PriorityList) && !Panel_IsSliding(Panel_PriorityList)) {
		Panel_GetPosition(Panel_PriorityList, &panelPos.x, &panelPos.y);
		for(uint32 i = 0; i < prioritiesGlobs.count; i++){
			AI_Priority type = prioritiesGlobs.buttonTypes[i];
			image = prioritiesGlobs.priorityImage[type];
			if (image != nullptr) {
				hoverHeight = Gods98::Image_GetHeight(image);
				hoverWidth  = Gods98::Image_GetWidth(image);
				hoverPt.x = prioritiesGlobs.buttonPoints[i].x + panelPos.x;
				hoverPt.y = panelPos.y + prioritiesGlobs.buttonPoints[i].y;
				/* if (mouseX >= hoverPt.x && mouseX < (hoverPt.x + hoverHeight)) */
				if (mouseX >= hoverPt.x && mouseX <= hoverWidth + hoverPt.x) {
					/* if (mouseY >= hoverPt.y && mouseY < (hoverPt.y + hoverHeight)) */
					if (mouseY >= hoverPt.y && mouseY <= hoverHeight + hoverPt.y) {
						prioritiesGlobs.flags |= PRIORITIES_GLOB_FLAG_HOVER;
						Priorities_SetHoverArea(&hoverPt, hoverWidth - 1, hoverHeight - 1);
						if (!leftButton) {
							if (s_PriorityList_Index == i && s_PriorityList_Type == type) {
								ToolTip_SetContent(ToolTip_Priority, prioritiesGlobs.langPriorityName[type]);
								ToolTip_Activate(ToolTip_Priority);
								Interface_SetSFX_004df1f4(prioritiesGlobs.sfxPriorityName[type]);
							}
							else {
								ToolTip_Activate(ToolTip_Null);
								s_PriorityList_Index = i;
								s_PriorityList_Type = type;
							}
						}
						if (Priorities_ChangePriorityPressed(i, leftButton, leftButtonLast) && leftReleased) {
							Priorities_MovePriorityUpOrTop(i);
						}
						return TRUE;
					}
				}
			}
		}
		// -FC, indicate that the prioties have changed
		Priorities_ChangePriorityPressed(AI_Priority_Count, leftButton, leftButtonLast);
	}
	return FALSE;
}

// <LegoRR.exe @0045d300>
bool32 __cdecl LegoRR::Priorities_ChangePriorityPressed(uint32 orderIndex, bool32 leftButton, bool32 leftButtonLast)
{
	uint32 origPressIndex = prioritiesGlobs.pressIndex;
	if (leftButton) {
		if (prioritiesGlobs.pressIndex == AI_Priority_Count) {
			if (!leftButtonLast) {
				prioritiesGlobs.pressIndex = orderIndex;
				prioritiesGlobs.flags |= PRIORITIES_GLOB_FLAG_PRESSED;
			}
		}
		else if (prioritiesGlobs.pressIndex == orderIndex) {
			prioritiesGlobs.flags |= PRIORITIES_GLOB_FLAG_PRESSED;
		}
	}
	else {
		prioritiesGlobs.pressIndex = AI_Priority_Count;
	}
	return origPressIndex == orderIndex;
}

// <LegoRR.exe: address not established>
/* Sets the area used to draw a green rectangle around the current moused-over priority.
   Hover is only drawn when PRIORITIES_GLOB_FLAG_HOVER flag is set. */
void __cdecl LegoRR::Priorities_SetHoverArea(const Point2F* point, uint32 widthM1, uint32 heightM1)
{
	prioritiesGlobs.hoverArea.x = point->x;
	prioritiesGlobs.hoverArea.y = point->y;
	prioritiesGlobs.hoverArea.width = widthM1;
	prioritiesGlobs.hoverArea.height = heightM1;
}

// <LegoRR.exe @0045d3c0>
void __cdecl LegoRR::Priorities_MovePriorityUpOrTop(uint32 orderIndex)
{
	if (panelGlobs.flags & PANEL_GLOB_FLAG_PRIORITIES_TOP) {
		Priorities_MovePriorityTop(orderIndex);
	}
	else if (panelGlobs.flags & PANEL_GLOB_FLAG_PRIORITIES_UP) {
		Priorities_MovePriorityUp(orderIndex);
	}
}

// <LegoRR.exe @0045d3f0>
void __cdecl LegoRR::Priorities_MovePriorityTop(uint32 orderIndex)
{
	AI_Priority priorityType;
	uint32 index;
	uint32 i;
	AI_Priority currPriorityType;

	if ((orderIndex != 0) && (orderIndex < prioritiesGlobs.count)) {
		currPriorityType = prioritiesGlobs.buttonTypes[orderIndex];
		i = 0;
		if (i < orderIndex) {
			do {
				index = orderIndex - i;
				priorityType = prioritiesGlobs.buttonTypes[index - 1];
				prioritiesGlobs.buttonTypes[index] = priorityType;
				AITask_Game_SetPriorityValue(priorityType, MAX_PRIO + i * PRIO_INC - orderIndex * PRIO_INC);
				i++;
			} while (orderIndex - i != 0);
		}
		prioritiesGlobs.buttonTypes[0] = currPriorityType;
		AITask_Game_SetPriorityValue(currPriorityType, MAX_PRIO);
	}
	Lego_SetPointerSFX(PointerSFX_Okay_TopPriority);
}

// <LegoRR.exe @0045d470>
void __cdecl LegoRR::Priorities_MovePriorityUp(uint32 orderIndex)
{
	AI_Priority currPriorityType;
	AI_Priority prevPriorityType;
	if (orderIndex && orderIndex < prioritiesGlobs.count) {
		currPriorityType = prioritiesGlobs.buttonTypes[orderIndex];
		prevPriorityType = prioritiesGlobs.buttonTypes[orderIndex-1];
		/* prioritiesGlobs.priorityTypeTable_1[orderIndex - 1] */
		// -FC, swap prev and current priority
		prioritiesGlobs.buttonTypes[orderIndex] = prevPriorityType;
		prioritiesGlobs.buttonTypes[orderIndex-1] = currPriorityType;
		AITask_Game_SetPriorityValue(prioritiesGlobs.buttonTypes[orderIndex], (orderIndex * -PRIO_INC) + MAX_PRIO);
		AITask_Game_SetPriorityValue(prioritiesGlobs.buttonTypes[orderIndex-1], ((orderIndex - 1) * -PRIO_INC) + MAX_PRIO);
		Priorities_MoveCursorToPriorityUpButton(orderIndex - 1);
	}
	Lego_SetPointerSFX(PointerSFX_Okay);
}

// <LegoRR.exe @0045d4f0>
void __cdecl LegoRR::Priorities_TurnPriorityOff(uint32 orderIndex)
{
	bool32 turnOff;

	if (orderIndex < prioritiesGlobs.count) {
		turnOff = !AITask_Game_IsPriorityOff(prioritiesGlobs.buttonTypes[orderIndex]);
		AITask_Game_SetPriorityOff(prioritiesGlobs.buttonTypes[orderIndex], turnOff);
		/* Hardcoded handling to warn player about turning off things they don't know
		   anything about. */
		if (turnOff && (prioritiesGlobs.buttonTypes[orderIndex] == AI_Priority_Crystal || prioritiesGlobs.buttonTypes[orderIndex] == AI_Priority_Ore)) {
			Text_DisplayMessage(Text_CrystalOreDisabled, TRUE, FALSE);
		}
	}
}

// <LegoRR.exe @0045d550>
void __cdecl LegoRR::Priorities_MoveCursorToPriorityUpButton(uint32 orderIndex)
{
	PanelButton_Type buttonType;
	Point2F pos;
	Area2F buttonArea;

	switch (orderIndex) {
		case 0:
			Priorities_MoveCursorToPriorityImage(0);
			return;
		case 1: buttonType = PanelButton_PriorityList_UpOne1; break;
		case 2: buttonType = PanelButton_PriorityList_UpOne2; break;
		case 3: buttonType = PanelButton_PriorityList_UpOne3; break;
		case 4: buttonType = PanelButton_PriorityList_UpOne4; break;
		case 5: buttonType = PanelButton_PriorityList_UpOne5; break;
		case 6: buttonType = PanelButton_PriorityList_UpOne6; break;
		case 7: buttonType = PanelButton_PriorityList_UpOne7; break;
		case 8: buttonType = PanelButton_PriorityList_UpOne8; break;
		default:
			return;
	}
	Panel_GetPosition(Panel_PriorityList, &pos.x, &pos.y);
	Panel_Button_GetArea(Panel_PriorityList, buttonType, &buttonArea);
	real32 halfH = buttonArea.height * 0.5f;
	sint32 y = (sint32)(halfH + buttonArea.y + pos.y);
	real32 halfW = buttonArea.width * 0.5f;
	Gods98::Input_SetCursorPos((sint32)(halfW + buttonArea.x + pos.x), y);
}

// <LegoRR.exe @0045d640>

void __cdecl LegoRR::Priorities_MoveCursorToPriorityImage(uint32 orderIndex)
{
	Point2F panelPos;
	uint32 centerSize;
	Gods98::Image* priorityImage;
	AI_Priority priorityType;

	priorityType = prioritiesGlobs.buttonTypes[orderIndex];
	if (prioritiesGlobs.priorityImage[priorityType] != nullptr) {
		Panel_GetPosition(Panel_PriorityList, &panelPos.x, &panelPos.y);
		priorityImage = prioritiesGlobs.priorityImage[priorityType];

		real32 buttonY = prioritiesGlobs.buttonPoints[orderIndex].y + panelPos.y;
		centerSize = priorityImage->height >> 1;
		sint32 y = (sint32)((real32)centerSize + buttonY);

		real32 buttonX = prioritiesGlobs.buttonPoints[orderIndex].x + panelPos.x;
		centerSize = priorityImage->width >> 1;
		Gods98::Input_SetCursorPos((sint32)((real32)centerSize + buttonX), y);
	}
}

// <LegoRR.exe @0045d6d0>
void __cdecl LegoRR::Priorities_Draw(void)
{
	Gods98::Image* image;
	Point2F destPos;
	Point2F panelPos;
	AI_Priority priorityType;

	if (!Panel_IsFullyClosed(Panel_PriorityList)) {
		Panel_GetPosition(Panel_PriorityList, &panelPos.x, &panelPos.y);
		for (uint32 i = 0; i < prioritiesGlobs.count; i++) {
			priorityType = prioritiesGlobs.buttonTypes[i];
			destPos.x = prioritiesGlobs.buttonPoints[i].x + panelPos.x;
			destPos.y = panelPos.y + prioritiesGlobs.buttonPoints[i].y;
			if (AITask_Game_IsPriorityOff(priorityType)) {
				image = prioritiesGlobs.priorityOffImage[priorityType];
				if (image != nullptr) {
					Image_DisplayScaled(image, nullptr, &destPos, nullptr);
				}
			}
			else if ((prioritiesGlobs.flags & PRIORITIES_GLOB_FLAG_PRESSED) && prioritiesGlobs.pressIndex == i) {
				image = prioritiesGlobs.priorityPressImage[priorityType];
				if (image != nullptr) {
					Image_DisplayScaled(image, nullptr, &destPos, nullptr);
				}
			}
			else {
				image = prioritiesGlobs.priorityImage[priorityType];
				if (image != nullptr) {
					Image_DisplayScaled(image, nullptr, &destPos, nullptr);
				}
			}
		}
		/* Hover and pressed flags are handled/assigned every tick, rather than updated
		   as needed. */
		if (prioritiesGlobs.flags & PRIORITIES_GLOB_FLAG_HOVER) {
			Interface_DrawHoverOutline(&prioritiesGlobs.hoverArea);
			prioritiesGlobs.flags &= ~PRIORITIES_GLOB_FLAG_HOVER;
		}
		prioritiesGlobs.flags &= ~PRIORITIES_GLOB_FLAG_PRESSED;
	}
}

#pragma endregion
