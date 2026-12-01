// HelpWindow.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Fonts.h"
#include "../Gods98/Images.h"
#include "../Gods98/TextWindow.h"

#include "Lego.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "Dependencies.h"
#include "LegoObject.h"
#include "Interface.h"
#include "ToolTip.h"

#include "HelpWindow.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004db8e8>
HelpWindow_Globs helpwindowGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00418190>
/// Sets the font used by the help window's text and unlocked object names.
void __cdecl LegoRR::HelpWindow_SetFont(Gods98::Font* font)
{
	helpwindowGlobs.font = font;
}

// <LegoRR.exe @004181a0>
/// Clears the help window's "showing" state flag.
void __cdecl LegoRR::HelpWindow_ClearFlag1(void)
{
	helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_UNK_1;
}

// <LegoRR.exe @004181b0>
/// Loads the help window's info texts, background, buttons, text area and unlock messages from the config.
void __cdecl LegoRR::HelpWindow_Initialise(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[16];

	HelpWindow_LoadLevelsInfo(config, gameName);

	char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "BackGroundImage"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		helpwindowGlobs.BackgroundImage = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
		if (helpwindowGlobs.BackgroundImage != nullptr) {
			Gods98::Image_SetupTrans(helpwindowGlobs.BackgroundImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
		helpwindowGlobs.BackgroundPosition.x = (real32)std::atoi(stringParts[1]);
		helpwindowGlobs.BackgroundPosition.y = (real32)std::atoi(stringParts[2]);
		Gods98::Mem_Free(str);
	}

	HelpWindow_LoadButtons(config, gameName);

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "TextWindowArea"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		Area2F rect;
		rect.x      = (real32)std::atoi(stringParts[0]);
		rect.y      = (real32)std::atoi(stringParts[1]);
		rect.width  = (real32)std::atoi(stringParts[2]);
		rect.height = (real32)std::atoi(stringParts[3]);
		helpwindowGlobs.textWnd = Gods98::TextWindow_Create(helpwindowGlobs.font, &rect, 0x400);
		helpwindowGlobs.TextWindowBottom = rect.y + rect.height;
		helpwindowGlobs.TextWindowPosition.x = rect.x;
		helpwindowGlobs.TextWindowPosition.y = rect.y;
		Gods98::Mem_Free(str);
	}

	// Underscores -> spaces.
	helpwindowGlobs.CanBuildMessage = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "CanBuildMessage"));
	if (helpwindowGlobs.CanBuildMessage != nullptr) {
		for (char* s = helpwindowGlobs.CanBuildMessage; *s != '\0'; s++) {
			if (*s == '_') *s = ' ';
		}
	}
	helpwindowGlobs.CanTransportMessage = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "CanTransportMessage"));
	if (helpwindowGlobs.CanTransportMessage != nullptr) {
		for (char* s = helpwindowGlobs.CanTransportMessage; *s != '\0'; s++) {
			if (*s == '_') *s = ' ';
		}
	}
	helpwindowGlobs.CanBuildAndTransportMessage = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "CanBuildAndTransportMessage"));
	if (helpwindowGlobs.CanBuildAndTransportMessage != nullptr) {
		for (char* s = helpwindowGlobs.CanBuildAndTransportMessage; *s != '\0'; s++) {
			if (*s == '_') *s = ' ';
		}
	}

	helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_UNK_4;
	helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_UNK_2;
	HelpWindow_SetEnabled(false, false);
}

// <LegoRR.exe @00418450>
/// Loads the per-level help texts (HelpWindowInfo::<Name>L<level>) for every vehicle, minifigure and building.
void __cdecl LegoRR::HelpWindow_LoadLevelsInfo(const Gods98::Config* config, const char* gameName)
{
	char buff[1024];

	for (uint32 id = 0; id < legoGlobs.vehicleCount; id++) {
		for (uint32 lvl = 0; lvl < OBJECT_MAXLEVELS; lvl++) {
			std::sprintf(buff, "HelpWindow::HelpWindowInfo::%sL%i", legoGlobs.vehicleName[id], lvl);
			char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, buff));
			helpwindowGlobs.VehicleInfos[id][lvl] = str;
			if (str != nullptr) {
				// Underscores -> spaces.
				for (; *str != '\0'; str++) {
					if (*str == '_') *str = ' ';
				}
			}
		}
	}
	for (uint32 id = 0; id < legoGlobs.miniFigureCount; id++) {
		for (uint32 lvl = 0; lvl < OBJECT_MAXLEVELS; lvl++) {
			std::sprintf(buff, "HelpWindow::HelpWindowInfo::%sL%i", legoGlobs.miniFigureName[id], lvl);
			char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, buff));
			helpwindowGlobs.MiniFigureInfos[id][lvl] = str;
			if (str != nullptr) {
				for (; *str != '\0'; str++) {
					if (*str == '_') *str = ' ';
				}
			}
		}
	}
	for (uint32 id = 0; id < legoGlobs.buildingCount; id++) {
		for (uint32 lvl = 0; lvl < OBJECT_MAXLEVELS; lvl++) {
			std::sprintf(buff, "HelpWindow::HelpWindowInfo::%sL%i", legoGlobs.buildingName[id], lvl);
			char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, buff));
			helpwindowGlobs.BuildingInfos[id][lvl] = str;
			if (str != nullptr) {
				for (; *str != '\0'; str++) {
					if (*str == '_') *str = ' ';
				}
			}
		}
	}
}

// <LegoRR.exe @004185f0>
/// Loads the Continue and CancelFuture buttons (position relative to the background, images, tooltip text).
void __cdecl LegoRR::HelpWindow_LoadButtons(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[16];
	char* str;

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "ContinueButton"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		HelpWindowButton* button = &helpwindowGlobs.Buttons[0];
		button->window.x      = (real32)std::atoi(stringParts[0]) + helpwindowGlobs.BackgroundPosition.x;
		button->window.y      = (real32)std::atoi(stringParts[1]) + helpwindowGlobs.BackgroundPosition.y;
		button->window.width  = (real32)std::atoi(stringParts[2]);
		button->window.height = (real32)std::atoi(stringParts[3]);
		button->hiImage = Gods98::Image_LoadBMPScaled(stringParts[4], 0, 0);
		button->loImage = Gods98::Image_LoadBMPScaled(stringParts[5], 0, 0);
		button->text = Gods98::Util_RemoveUnderscores(stringParts[6]);
		ToolTip_SetContent(ToolTip_InfoMenuContinue, button->text);
		/// NOTE: Vanilla never frees the config string (it is tokenised in place and kept).
	}

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "HelpWindow", "CancelFutureButton"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		HelpWindowButton* button = &helpwindowGlobs.Buttons[1];
		button->window.x      = (real32)std::atoi(stringParts[0]) + helpwindowGlobs.BackgroundPosition.x;
		button->window.y      = (real32)std::atoi(stringParts[1]) + helpwindowGlobs.BackgroundPosition.y;
		button->window.width  = (real32)std::atoi(stringParts[2]);
		button->window.height = (real32)std::atoi(stringParts[3]);
		button->hiImage = Gods98::Image_LoadBMPScaled(stringParts[4], 0, 0);
		button->loImage = Gods98::Image_LoadBMPScaled(stringParts[5], 0, 0);
		button->text = Gods98::Util_RemoveUnderscores(stringParts[6]);
		ToolTip_SetContent(ToolTip_InfoMenuDisableFuture, button->text);
		/// NOTE: Vanilla never frees the config string (it is tokenised in place and kept).
	}
}

// <LegoRR.exe @00418800>
/// When the help window is available, turns it on (ready, not showing) or off entirely.
void __cdecl LegoRR::HelpWindow_IfFlag4_AndParam_Clear1_Set2_Else_Clear3(bool32 state)
{
	struct FlagBits { uint32 unk1 : 1; uint32 unk2 : 1; uint32 unk4 : 1; };
	FlagBits* bits = (FlagBits*)&helpwindowGlobs.flags;

	if (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_4) {
		if (state) {
			bits->unk2 = 1;
			bits->unk1 = 0;
		}
		else {
			bits->unk2 = 0;
			bits->unk1 = 0;
		}
	}
}

// <LegoRR.exe @00418830>
/// Marks an object level as seen and, the first time only, opens the help window describing it and what it unlocks.
void __cdecl LegoRR::HelpWindow_RecallDependencies(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, bool32 noHelpWindow)
{
	Dependencies_UpdateAll();
	if (!Dependencies_Object_GetLevelFlag_100(objType, objID, objLevel)) {
		Dependencies_Object_AddLevelFlag_100(objType, objID, objLevel);
		if (!noHelpWindow) {
			helpwindowGlobs.activeObjType  = objType;
			helpwindowGlobs.activeObjID    = objID;
			helpwindowGlobs.activeObjLevel = objLevel;
			switch (objType) {
			case LegoObject_Vehicle:
				helpwindowGlobs.activeObjName = helpwindowGlobs.VehicleInfos[objID][objLevel];
				break;
			case LegoObject_MiniFigure:
				helpwindowGlobs.activeObjName = helpwindowGlobs.MiniFigureInfos[objID][objLevel];
				break;
			case LegoObject_Building:
				helpwindowGlobs.activeObjName = helpwindowGlobs.BuildingInfos[objID][objLevel];
				break;
			}
			Gods98::TextWindow_Clear(helpwindowGlobs.textWnd);
			helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_UNK_8;
			HelpWindow_Object_Unlock(objType, objID, objLevel);
			helpwindowGlobs.float_d58 = 0.0f;
			helpwindowGlobs.float_d5c = 0.0f;
			helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_UNK_1;
		}
	}
}

// <LegoRR.exe @00418920>
/// Collects the objects newly unlocked by this object level (those with level flag 4) into the help window's list.
void __cdecl LegoRR::HelpWindow_Object_Unlock(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	DependencyUnlocks unlocks;

	helpwindowGlobs.unlockedCount = 0;
	Dependencies_Object_Unlock(objType, objID, objLevel, &unlocks);
	for (uint32 i = 0; i < unlocks.count; i++) {
		if (Dependencies_Object_IsLevelFlag4(unlocks.objTypes[i], unlocks.objIDs[i], unlocks.objLevels[i])) {
			helpwindowGlobs.unlockedObjTypes[helpwindowGlobs.unlockedCount]  = unlocks.objTypes[i];
			helpwindowGlobs.unlockedObjIDs[helpwindowGlobs.unlockedCount]    = unlocks.objIDs[i];
			helpwindowGlobs.unlockedObjLevels[helpwindowGlobs.unlockedCount] = unlocks.objLevels[i];
			helpwindowGlobs.unlockedCount++;
		}
	}
}

// <LegoRR.exe @004189d0>
/// Closes the showing help window and unpauses the game.
void __cdecl LegoRR::HelpWindow_Close(void)
{
	if ((helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_2) && (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_1)) {
		Lego_SetPaused(false, false);
		Lego_SetMenuNextPosition(nullptr);
		helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_UNK_1;
	}
}

// <LegoRR.exe @00418a00>
/// Draws the showing help window: background, info text, "can build/transport" message, the scrolled list of
/// unlocked objects (icon and name), and the buttons. Pauses the game while shown.
void __cdecl LegoRR::HelpWindow_Draw(void)
{
	if (!HelpWindow_IsEnabled()) {
		HelpWindow_Close();
	}
	if (!HelpWindow_IsEnabled()) return;
	if (!(helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_2)) return;
	if (!(helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_1)) return;
	if (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOHELPWINDOW) return;

	Lego_SetPaused(false, true);

	if (helpwindowGlobs.activeObjName == nullptr && helpwindowGlobs.unlockedCount <= 0) {
		HelpWindow_Close();
		return;
	}

	if (helpwindowGlobs.BackgroundImage != nullptr) {
		Gods98::Image_DisplayScaled(helpwindowGlobs.BackgroundImage, nullptr, &helpwindowGlobs.BackgroundPosition, nullptr);
	}

	if (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_8) {
		if (helpwindowGlobs.activeObjName != nullptr) {
			Gods98::TextWindow_PrintF(helpwindowGlobs.textWnd, "%s", helpwindowGlobs.activeObjName);
		}
		helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_UNK_8;
	}

	sint32 lowestPoint;
	if (helpwindowGlobs.activeObjName != nullptr) {
		Gods98::TextWindow_Update(helpwindowGlobs.textWnd, 0, 0.0f, &lowestPoint);
	}
	else {
		lowestPoint = (sint32)helpwindowGlobs.TextWindowPosition.y;
	}

	if (helpwindowGlobs.unlockedCount > 0) {
		Point2F pos;
		pos.x = helpwindowGlobs.TextWindowPosition.x;
		pos.y = (real32)(uint32)lowestPoint - -10.0f;

		uint32 buildingCount = 0, vehicleCount = 0;
		for (uint32 i = 0; i < helpwindowGlobs.unlockedCount; i++) {
			switch (helpwindowGlobs.unlockedObjTypes[i]) {
			case LegoObject_Vehicle:
				vehicleCount++;
				break;
			case LegoObject_Building:
				buildingCount++;
				break;
			}
		}

		if (vehicleCount == 0) {
			if (helpwindowGlobs.CanBuildMessage != nullptr) {
				Gods98::Font_PrintF(helpwindowGlobs.font, (sint32)pos.x, (sint32)pos.y, "%s", helpwindowGlobs.CanBuildMessage);
			}
		}
		else if (buildingCount == 0) {
			if (helpwindowGlobs.CanTransportMessage != nullptr) {
				Gods98::Font_PrintF(helpwindowGlobs.font, (sint32)pos.x, (sint32)pos.y, "%s", helpwindowGlobs.CanTransportMessage);
			}
		}
		else {
			if (helpwindowGlobs.CanBuildAndTransportMessage != nullptr) {
				Gods98::Font_PrintF(helpwindowGlobs.font, (sint32)pos.x, (sint32)pos.y, "%s", helpwindowGlobs.CanBuildAndTransportMessage);
			}
		}

		pos.y += (real32)(uint32)(Gods98::Font_GetHeight(helpwindowGlobs.font) + 10);
		pos.y -= (helpwindowGlobs.float_d58 - (real32)std::floor(helpwindowGlobs.float_d58)) * 45.0f;

		for (uint32 i = (uint32)std::floor(helpwindowGlobs.float_d58); i < helpwindowGlobs.unlockedCount; i++) {
			pos.x = helpwindowGlobs.TextWindowPosition.x;
			Gods98::Image* image = Interface_GetObjectBuildImage(helpwindowGlobs.unlockedObjTypes[i], helpwindowGlobs.unlockedObjIDs[i], true);
			if (image != nullptr) {
				if (!((real32)(sint32)image->height + pos.y < helpwindowGlobs.TextWindowBottom)) {
					if (0.0f == helpwindowGlobs.float_d5c) {
						helpwindowGlobs.float_d5c = (real32)((helpwindowGlobs.unlockedCount - i) - 1);
					}
					if (helpwindowGlobs.float_d58 < helpwindowGlobs.float_d5c) {
						const Point2F menuPos = { 345.0f, 350.0f };
						Lego_SetMenuNextPosition(&menuPos);
					}
					break;
				}
				Gods98::Image_DisplayScaled(image, nullptr, &pos, nullptr);
			}
			pos.x += 50.0f;
			pos.y += 10.0f;
			const char* name = Object_GetLangTheName(helpwindowGlobs.unlockedObjTypes[i], helpwindowGlobs.unlockedObjIDs[i]);
			Gods98::Font_PrintF(helpwindowGlobs.font, (sint32)pos.x, (sint32)pos.y, "%s", name);
			pos.y += 35.0f;
		}
	}

	HelpWindow_DrawButtons();
}

// <LegoRR.exe @00418da0>
/// Handles mouse input over the showing help window (the "more" scroll button and the window buttons).
/// Returns true when the mouse is over one of the window buttons.

/// Stock 0x00418da0: image width/height converted up front into an Area2F local (only its width
/// and height are used; as a struct it takes stock's frame slot, packed over `window`), mouseY
/// converted at each use, unsigned button index, parenthesised upper bounds.
bool32 __cdecl LegoRR::HelpWindow_HandleMouse(uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftLast, bool32 leftReleased, real32 elapsed)
{
	if ((helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_2) && (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_1)) {
		helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_UNK_10;
		helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_UNK_20;

		real32 mx = (real32)mouseX;
		Area2F more;
		more.width = (real32)(sint32)legoGlobs.NextButtonImage->width;
		more.height = (real32)(sint32)legoGlobs.NextButtonImage->height;
		if (mx >= 345.0f && mx <= (more.width + 345.0f) &&
			(real32)mouseY >= 350.0f && (real32)mouseY <= more.height + 350.0f)
		{
			ToolTip_Activate(ToolTip_More);
			if (leftReleased) {
				HelpWindow_DoButtonAction(3, 5.0f);
				Lego_SetPointerSFX(PointerSFX_Okay);
			}
		}

		for (uint32 i = 0; i < 2; i++) {
			const Area2F window = helpwindowGlobs.Buttons[i].window;
			if (mx >= window.x && mx <= (window.x + window.width) &&
				(real32)mouseY >= window.y && (real32)mouseY <= (window.y + window.height))
			{
				helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_UNK_10;
				helpwindowGlobs.count_d60 = i;
				if (HelpWindow_TrackPressedButton(i, leftButton, leftLast) && leftReleased) {
					HelpWindow_DoButtonAction(i, elapsed);
					Lego_SetPointerSFX(PointerSFX_Okay);
				}
				if (!leftButton && !leftReleased) {
					HelpWindow_ShowButtonToolTip(i);
				}
				return true;
			}
		}
		HelpWindow_TrackPressedButton(4, leftButton, leftLast);
	}
	return false;
}

// <LegoRR.exe @00418f80>
/// Shows the tooltip for a help window button.
void __cdecl LegoRR::HelpWindow_ShowButtonToolTip(sint32 buttonIndex)
{
	switch (buttonIndex) {
	case 0:
		ToolTip_Activate(ToolTip_InfoMenuContinue);
		break;
	case 1:
		ToolTip_Activate(ToolTip_InfoMenuDisableFuture);
		break;
	case 2:
		return;
	case 3:
		return;
	}
}

// <LegoRR.exe @00418fc0>
/// Tracks which button the mouse was pressed on (4 = none). Returns true if the pressed button is buttonIndex.
bool32 __cdecl LegoRR::HelpWindow_TrackPressedButton(sint32 buttonIndex, sint32 leftButton, sint32 leftButtonLast)
{
	sint32 pressed = (sint32)helpwindowGlobs.pressedButton;
	if (leftButton != 0) {
		if (helpwindowGlobs.pressedButton == 4) {
			if (leftButtonLast == 0) {
				helpwindowGlobs.pressedButton = buttonIndex;
				helpwindowGlobs.flags = helpwindowGlobs.flags | HELPWINDOW_GLOB_FLAG_UNK_20;
				return (pressed == buttonIndex);
			}
		}
		else if (helpwindowGlobs.pressedButton == buttonIndex) {
			helpwindowGlobs.flags = helpwindowGlobs.flags | HELPWINDOW_GLOB_FLAG_UNK_20;
		}
	}
	else {
		helpwindowGlobs.pressedButton = 4;
	}
	return (pressed == buttonIndex);
}

// <LegoRR.exe @00419030>
/// Performs a help window button action: 0 = continue, 1 = disable future help and continue,
/// 2 = scroll the unlock list back, 3 = scroll it forward.
void __cdecl LegoRR::HelpWindow_DoButtonAction(undefined4 buttonIndex, real32 elapsed)
{
	switch (buttonIndex) {
	case 0:
		HelpWindow_Close();
		break;
	case 1:
		HelpWindow_SetEnabled(true, false);
		HelpWindow_Close();
		break;
	case 2:
		if (helpwindowGlobs.float_d58 > 0.0f) {
			helpwindowGlobs.float_d58 -= elapsed * 0.2f;
			if (helpwindowGlobs.float_d58 < 0.0f) {
				helpwindowGlobs.float_d58 = 0.0f;
			}
		}
		break;
	case 3:
		if (helpwindowGlobs.float_d58 < helpwindowGlobs.float_d5c) {
			helpwindowGlobs.float_d58 -= elapsed * -0.2f;
			if (!(helpwindowGlobs.float_d58 < helpwindowGlobs.float_d5c)) {
				helpwindowGlobs.float_d58 = helpwindowGlobs.float_d5c;
				Lego_SetMenuNextPosition(nullptr);
			}
		}
		break;
	}
}

// <LegoRR.exe @00419100>
/// Draws the highlighted/pressed (or disabled CancelFuture) help window button images.
void __cdecl LegoRR::HelpWindow_DrawButtons(void)
{
	for (uint32 i = 0; i < 2; i++) {
		const Point2F position = { helpwindowGlobs.Buttons[i].window.x, helpwindowGlobs.Buttons[i].window.y };
		Gods98::Image* image = HelpWindow_GetButtonImage(i);
		if (image != nullptr) {
			Gods98::Image_DisplayScaled(image, nullptr, &position, nullptr);
		}
	}
}

// <LegoRR.exe @00419150>
/// Returns the image to draw for a help window button, or null to draw nothing.
Gods98::Image* __cdecl LegoRR::HelpWindow_GetButtonImage(sint32 buttonIndex)
{
	if (buttonIndex == 1 && !(helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_4)) {
		return helpwindowGlobs.Buttons[1].loImage;
	}
	if ((helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_10) && helpwindowGlobs.count_d60 == (uint32)buttonIndex) {
		if (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_20) {
			return helpwindowGlobs.Buttons[buttonIndex].loImage;
		}
		return helpwindowGlobs.Buttons[buttonIndex].hiImage;
	}
	return nullptr;
}

// <LegoRR.exe @004191a0>
/// Returns true while the help window is enabled and showing, and no tutorial flags are set.
bool32 __cdecl LegoRR::HelpWindow_IsEnabled_AndFlags_3_AndNoTutorialFlags(void)
{
	const bool32 enabled = HelpWindow_IsEnabled();
	const bool32 flag2 = (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_2);
	const bool32 flag1 = (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_UNK_1);
	const bool32 noTutorial = (NERPFunc__GetTutorialFlags(nullptr) == 0);
	return (enabled && flag2 && flag1 && noTutorial);
}

// <LegoRR.exe @004191f0>
/// Returns the help window enabled flag.
bool32 __cdecl LegoRR::HelpWindow_IsEnabled(void)
{
	return (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_ENABLED);
}

// <LegoRR.exe @00419200>
/// Toggles the help window enabled flag, or sets it.
/// NOTE: Vanilla sets the flag when enable is FALSE and clears it when enable is TRUE (inverted naming kept).
void __cdecl LegoRR::HelpWindow_SetEnabled(bool32 toggle, bool32 enable)
{
	if (toggle) {
		enable = (helpwindowGlobs.flags & HELPWINDOW_GLOB_FLAG_ENABLED);
	}
	if (enable) {
		helpwindowGlobs.flags &= ~HELPWINDOW_GLOB_FLAG_ENABLED;
	}
	else {
		helpwindowGlobs.flags |= HELPWINDOW_GLOB_FLAG_ENABLED;
	}
}

#pragma endregion
