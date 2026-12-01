// Panels.cpp : 
//

#include <cmath>
#include <cstdarg>
#include <cstdlib>

#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Flic.h"
#include "../Gods98/Input.h"

#include "Message.h"
#include "NERPs_Functions.h"
#include "LegoObject.h"
#include "LegoCamera.h"
#include "Lego.h"

#include "Advisor.h"
#include "Info.h"
#include "Interface.h"
#include "Priorities.h"
#include "ScrollInfo.h"
#include "ToolTip.h"

#include "Panels.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @005000e0>
Panel_Globs panelGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0045a030>
/// Resets the current pressed button and registers the panel and panel button names.
void __cdecl LegoRR::Panel_Initialise(void)
{
	panelGlobs.currentPanel = Panel_Type_Count;
	panelGlobs.currentButton = PanelButton_Type_Count;

	Panel_RegisterName(Panel_Encyclopedia);
	Panel_RegisterName(Panel_Radar);
	Panel_RegisterName(Panel_RadarFill);
	Panel_RegisterName(Panel_RadarOverlay);
	Panel_RegisterName(Panel_Messages);
	Panel_RegisterName(Panel_MessagesSide);
	Panel_RegisterName(Panel_CrystalSideBar);
	Panel_RegisterName(Panel_TopPanel);
	Panel_RegisterName(Panel_Information);
	Panel_RegisterName(Panel_PriorityList);
	Panel_RegisterName(Panel_CameraControl);
	Panel_RegisterName(Panel_InfoDock);

	Panel_RegisterButtonName(Panel_Radar, PanelButton_Radar_Toggle);
	Panel_RegisterButtonName(Panel_Radar, PanelButton_Radar_TaggedObjectView);
	Panel_RegisterButtonName(Panel_Radar, PanelButton_Radar_ZoomIn);
	Panel_RegisterButtonName(Panel_Radar, PanelButton_Radar_ZoomOut);
	Panel_RegisterButtonName(Panel_Radar, PanelButton_Radar_MapView);

	Panel_RegisterButtonName(Panel_InfoDock, PanelButton_InfoDock_Goto);
	Panel_RegisterButtonName(Panel_InfoDock, PanelButton_InfoDock_Close);

	Panel_RegisterButtonName(Panel_TopPanel, PanelButton_TopPanel_Options);
	Panel_RegisterButtonName(Panel_TopPanel, PanelButton_TopPanel_Priorities);
	Panel_RegisterButtonName(Panel_TopPanel, PanelButton_TopPanel_CallToArms);

	Panel_RegisterButtonName(Panel_Information, PanelButton_Information_Toggle);
	Panel_RegisterButtonName(Panel_Information, PanelButton_Information_Function);

	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable1);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable2);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable3);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable4);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable5);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable6);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable7);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable8);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Disable9);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne1);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne2);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne3);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne4);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne5);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne6);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne7);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_UpOne8);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Close);
	Panel_RegisterButtonName(Panel_PriorityList, PanelButton_PriorityList_Reset);

	Panel_RegisterButtonName(Panel_Encyclopedia, PanelButton_Encyclopedia_Close);

	Panel_RegisterButtonName(Panel_CameraControl, PanelButton_CameraControl_ZoomIn);
	Panel_RegisterButtonName(Panel_CameraControl, PanelButton_CameraControl_ZoomOut);
	Panel_RegisterButtonName(Panel_CameraControl, PanelButton_CameraControl_CycleBuildings);
	Panel_RegisterButtonName(Panel_CameraControl, PanelButton_CameraControl_Rotate);

	Panel_RegisterButtonName(Panel_CrystalSideBar, PanelButton_CrystalSideBar_Ore);
	Panel_RegisterButtonName(Panel_CrystalSideBar, PanelButton_CrystalSideBar_Crystals);
}

// <LegoRR.exe @0045a240>
/// Sets up the info scroll and encyclopedia text windows, and makes the Priorities and CallToArms buttons toggleable.
void __cdecl LegoRR::Panel_LoadInterfaceButtons_ScrollInfo(void)
{
	Panel_ScrollInfo_Initialise();
	Panel_Encyclopedia_Initialise();
	Panel_Button_SetToggleable(Panel_TopPanel, PanelButton_TopPanel_Priorities, true);
	Panel_Button_SetToggleable(Panel_TopPanel, PanelButton_TopPanel_CallToArms, true);
}

// <LegoRR.exe @0045a270>
/// Snaps all panels to their closed position and clears button click counts and toggled states.
void __cdecl LegoRR::Panel_ResetAll(void)
{
	for (uint32 i = 0; i < Panel_Type_Count; i++) {
		PanelData* panel = &panelGlobs.panelTable[i];
		panel->flags = (PanelDataFlags)((panel->flags & ~(PANEL_FLAG_SLIDING|PANEL_FLAG_OPEN)) | PANEL_FLAG_CLOSED);
		panel->position.x = panel->closedPos.x;
		panel->position.y = panel->closedPos.y;
		for (uint32 j = 0; j < panel->buttonCount; j++) {
			PanelButtonData* button = &panel->buttonList[j];
			button->clickCount = 0;
			button->flags &= ~(PANELBUTTON_FLAG_TOGGLED|PANELBUTTON_FLAG_UNUSED_HOVERFLASH);
		}
	}
	panelGlobs.cryOreMeterValue = 0.0f;
}

// <LegoRR.exe @0045a2e0>
/// Loads a panel's image (black transparent), falling back to a looping flic.
void __cdecl LegoRR::Panel_LoadImage(const char* filename, Panel_Type panelType, PanelDataFlags flags)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];

	panel->buttonCount = 0;
	panel->flags = flags;
	panel->imageOrFlic = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	if (panel->imageOrFlic != nullptr) {
		panel->isFlic = false;
		Gods98::Image_SetupTrans(panel->imageOrFlic, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		panel->flags |= PANEL_FLAG_HASIMAGE;
		return;
	}

	if (Gods98::Flic_Setup(filename, reinterpret_cast<Gods98::Flic**>(&panel->imageOrFlic),
						   static_cast<Gods98::FlicUserFlags>(Gods98::FlicUserFlags::FLICMEMORY|Gods98::FlicUserFlags::FLICLOOPINGON)))
	{
		panel->isFlic = true;
		panel->flags |= PANEL_FLAG_HASIMAGE;
	}
}

// <LegoRR.exe @0045a370>
/// Looks up a panel type by name (case-insensitive).
bool32 __cdecl LegoRR::Panel_GetPanelType(const char* panelName, OUT Panel_Type* panelType)
{
	for (uint32 i = 0; i < Panel_Type_Count; i++) {
		if (::_stricmp(panelName, panelGlobs.panelName[i]) == 0) {
			*panelType = static_cast<Panel_Type>(i);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0045a3b0>
/// Tests if a screen point lands on a non-black pixel of the panel image. Flic panels always count as hit.
bool32 __cdecl LegoRR::Panel_TestPointInsideImage(Panel_Type panelType, sint32 screenX, sint32 screenY)
{
	const PanelData* panel = &panelGlobs.panelTable[panelType];

	if (!panel->isFlic) {
		uint32 colour;
		const sint32 y = screenY - static_cast<sint32>(panel->position.y);
		const sint32 x = screenX - static_cast<sint32>(panel->position.x);
		if (Gods98::Image_GetPixel(panel->imageOrFlic, x, y, &colour)) {
			return (colour == 0);
		}
	}
	return true;
}

// <LegoRR.exe @0045a410>
/// Looks up a panel button type by name (case-insensitive) within the given panel.
bool32 __cdecl LegoRR::Panel_GetButtonType(Panel_Type panelType, const char* buttonName, OUT PanelButton_Type* buttonType)
{
	const char* const* names = panelGlobs.panelButtonName[panelType];
	for (uint32 i = 0; i < PanelButton_Type_Count; i++) {
		const char* name = names[i];
		if (name != nullptr && ::_stricmp(buttonName, name) == 0) {
			*buttonType = static_cast<PanelButton_Type>(i);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0045a460>
/// Prints formatted text relative to the panel's position, optionally centered on x.

uint32 __cdecl LegoRR::Panel_PrintF(Panel_Type panelType, Gods98::Font* font, sint32 x, sint32 y, bool32 center, const char* msg, ...)
{
	const PanelData* panel = &panelGlobs.panelTable[panelType];
	std::va_list args;
	va_start(args, msg);

	if (center) {
		uint32 width;
		Gods98::Font_VGetStringInfo(font, &width, nullptr, msg, args);
		x -= (width >> 1);
	}
	return Gods98::Font_VPrintF(font, (sint32)std::floor((real64)((real32)x + panel->position.x)), (sint32)std::floor((real64)((real32)y + panel->position.y)), msg, args);
}

// <LegoRR.exe @0045a500>
/// Creates a text window positioned relative to a panel.
LegoRR::PanelTextWindow* __cdecl LegoRR::Panel_TextWindow_Create(Panel_Type panelType, Gods98::Font* font, const Area2F* rect, uint32 size)
{
	Area2F area;
	area.x = 0.0f;
	area.y = 0.0f;
	area.width = rect->width;
	area.height = rect->height;

	PanelTextWindow* panelWnd = static_cast<PanelTextWindow*>(Gods98::Mem_Alloc(sizeof(PanelTextWindow)));
	if (panelWnd) {
		std::memset(panelWnd, 0, sizeof(PanelTextWindow));
		panelWnd->textWindow = Gods98::TextWindow_Create(font, &area, size);
		panelWnd->position.x = (sint32)rect->x;
		panelWnd->position.y = (sint32)rect->y;
		panelWnd->panel = &panelGlobs.panelTable[panelType];
	}
	return panelWnd;
}

// <LegoRR.exe @0045a590>
/// Appends formatted text to a panel text window.
void __cdecl LegoRR::Panel_TextWindow_PrintF(PanelTextWindow* panelWnd, const char* msg, ...)
{
	std::va_list args;
	va_start(args, msg);
	Gods98::TextWindow_VPrintF(panelWnd->textWindow, 0, msg, args);
	va_end(args);
}

// <LegoRR.exe @0045a5b0>
/// Moves the text window along with its panel and updates/draws it.
void __cdecl LegoRR::Panel_TextWindow_Update(PanelTextWindow* textWnd, uint32 posFromEnd, real32 elapsed)
{
	Gods98::TextWindow_ChangePosition(textWnd->textWindow,
		static_cast<sint32>(std::floor(static_cast<real64>(textWnd->position.x) + static_cast<real64>(textWnd->panel->position.x))),
		static_cast<sint32>(std::floor(static_cast<real64>(textWnd->position.y) + static_cast<real64>(textWnd->panel->position.y))));
	Gods98::TextWindow_Update(textWnd->textWindow, posFromEnd, elapsed, nullptr);
}

// <LegoRR.exe @0045a620>
/// Clears a panel text window.
void __cdecl LegoRR::Panel_TextWindow_Clear(PanelTextWindow* panelWnd)
{
	Gods98::TextWindow_Clear(panelWnd->textWindow);
}

// <LegoRR.exe @0045a630>
/// Gets the used and visible line counts of a panel text window.
void __cdecl LegoRR::Panel_TextWindow_GetInfo(PanelTextWindow* panelWnd, OUT uint32* linesCount, OUT uint32* linesCapacity)
{
	Gods98::TextWindow_GetInfo(panelWnd->textWindow, linesCount, linesCapacity);
}

// <LegoRR.exe @0045a650>
/// Sets a panel's open and closed positions and snaps it to the one matching its current state.
void __cdecl LegoRR::Panel_SetSlidingPositions(Panel_Type panelType, sint32 xOpen, sint32 yOpen, sint32 xClosed, sint32 yClosed)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];
	Point2F openPos, closedPos;
	openPos.x = (real32)xOpen;
	openPos.y = (real32)yOpen;
	closedPos.x = (real32)xClosed;
	closedPos.y = (real32)yClosed;
	panel->openPos = openPos;
	panel->closedPos = closedPos;
	panel->reserved1 = 0;
	if (panel->flags & PANEL_FLAG_OPEN) {
		panel->position.x = (real32)xOpen;
		panel->position.y = (real32)yOpen;
	}
	else {
		panel->position.x = (real32)xClosed;
		panel->position.y = (real32)yClosed;
	}
}

// <LegoRR.exe: no separate copy>
/// Sets a panel's current position.
void __cdecl LegoRR::Panel_SetPosition(Panel_Type panelType, real32 x, real32 y)
{
	panelGlobs.panelTable[panelType].position.x = x;
	panelGlobs.panelTable[panelType].position.y = y;
}

// <LegoRR.exe @0045a700>
/// Gets a panel's current position.
void __cdecl LegoRR::Panel_GetPosition(Panel_Type panelType, OUT real32* x, OUT real32* y)
{
	PanelData* panel = panelGlobs.panelTable + panelType;
	*x = panel->position.x;
	*y = panel->position.y;
}

// <LegoRR.exe @0045a730>
/// Slides a panel towards its open/closed position, draws it and its buttons, and the rotation arrows for the camera panel.
void __cdecl LegoRR::Panel_Draw(Panel_Type panelType, real32 elapsedAbs)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];

	Point2F finalPos;
	if (panel->flags & PANEL_FLAG_CLOSED) {
		finalPos = panel->closedPos;
	}
	else {
		finalPos = panel->openPos;
	}

	if (elapsedAbs != 0.0f) {
		if (std::fabs(panel->position.x - finalPos.x) > 1.0) {
			panel->position.x = ((4.0f / elapsedAbs) * panel->position.x + finalPos.x) / ((4.0f / elapsedAbs) - -1.0f);
		}
		else {
			panel->position.x = finalPos.x;
		}

		if (std::fabs(panel->position.y - finalPos.y) > 1.0) {
			panel->position.y = ((4.0f / elapsedAbs) * panel->position.y + finalPos.y) / ((4.0f / elapsedAbs) - -1.0f);
		}
		else {
			panel->position.y = finalPos.y;
		}
	}

	Point2F destPos;
	Area2F destArea;
	destArea.x = destPos.x = static_cast<real32>(std::floor(static_cast<real64>(panel->position.x)));
	destArea.y = destPos.y = static_cast<real32>(std::floor(static_cast<real64>(panel->position.y)));

	if (panel->isFlic == 0) {
		Gods98::Image_DisplayScaled(panel->imageOrFlic, nullptr, &destPos, nullptr);
	}
	else if (panel->isFlic == 1) {
		destArea.width  = static_cast<real32>(Gods98::Flic_GetWidth(reinterpret_cast<Gods98::Flic*>(panel->imageOrFlic)));
		destArea.height = static_cast<real32>(Gods98::Flic_GetHeight(reinterpret_cast<Gods98::Flic*>(panel->imageOrFlic)));
		Gods98::Flic_Animate(reinterpret_cast<Gods98::Flic*>(panel->imageOrFlic), &destArea, !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE), true);
	}

	if (panelType == Panel_CameraControl) {
		if (panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_UP) {
			Gods98::Image_DisplayScaled(panelGlobs.rotateUpImage, nullptr, &panelGlobs.rotateUpOffset, nullptr);
			panelGlobs.flags &= ~PANEL_GLOB_FLAG_ROTATECONTROL_UP;
		}
		if (panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_DOWN) {
			Gods98::Image_DisplayScaled(panelGlobs.rotateDownImage, nullptr, &panelGlobs.rotateDownOffset, nullptr);
			panelGlobs.flags &= ~PANEL_GLOB_FLAG_ROTATECONTROL_DOWN;
		}
		if (panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_LEFT) {
			Gods98::Image_DisplayScaled(panelGlobs.rotateLeftImage, nullptr, &panelGlobs.rotateLeftOffset, nullptr);
			panelGlobs.flags &= ~PANEL_GLOB_FLAG_ROTATECONTROL_LEFT;
		}
		if (panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_RIGHT) {
			Gods98::Image_DisplayScaled(panelGlobs.rotateRightImage, nullptr, &panelGlobs.rotateRightOffset, nullptr);
			panelGlobs.flags &= ~PANEL_GLOB_FLAG_ROTATECONTROL_RIGHT;
		}
	}

	if (std::abs(static_cast<sint32>(panel->position.x - finalPos.x)) <= 1 &&
		std::abs(static_cast<sint32>(panel->position.y - finalPos.y)) <= 1)
	{
		panel->flags &= ~PANEL_FLAG_SLIDING;
	}

	Panel_DrawButtons(panelType);
}

// <LegoRR.exe @0045a9c0>
/// Draws each visible button of a panel using its normal, hover or pressed image.
void __cdecl LegoRR::Panel_DrawButtons(Panel_Type panelType)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];

	for (uint32 i = 0; i < panel->buttonCount; i++) {
		PanelButtonData* button = &panel->buttonList[i];
		Gods98::Image* image;

		Point2F destPos;
		destPos.x = button->rect.left + panel->position.x;
		destPos.y = button->rect.top + panel->position.y;

		const PanelButtonFlags flags = button->flags;
		if (flags & PANELBUTTON_FLAG_HIDDEN)
			continue;

		const PanelButtonFlags hoverFlash = (PanelButtonFlags)(flags & PANELBUTTON_FLAG_UNUSED_HOVERFLASH);
		if (!(flags & PANELBUTTON_FLAG_TOGGLED) && (flags & PANELBUTTON_FLAG_HOVER)) {
			if (hoverFlash && !Interface_GetFlashingState())
				continue;
			if (image = button->imageHover) Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
		}
		else if (!(flags & PANELBUTTON_FLAG_DOWN) && !(flags & PANELBUTTON_FLAG_TOGGLED)) {
			if (hoverFlash && Interface_GetFlashingState()) {
				if (image = button->imageHover) Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
			}
			else {
				if (image = button->image) Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
			}
		}
		else {
			if (hoverFlash && Interface_GetFlashingState()) {
				if (image = button->imageHover) Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
			}
			else {
				if (image = button->imagePressed) Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
			}
		}
	}
}

// <LegoRR.exe @0045aac0>
/// Hides or shows a panel button.
void __cdecl LegoRR::Panel_Button_Hide(Panel_Type panelType, PanelButton_Type buttonType, bool32 hide)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];
	if (hide) panel->buttonList[buttonType].flags |= PANELBUTTON_FLAG_HIDDEN;
	else panel->buttonList[buttonType].flags &= ~PANELBUTTON_FLAG_HIDDEN;
}

// <LegoRR.exe @0045ab00>
/// Starts sliding a panel to the opposite open/closed state.
void __cdecl LegoRR::Panel_ToggleOpenClosed(Panel_Type panelType)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];
	if (panel->flags & PANEL_FLAG_OPEN)
		panel->flags = (panel->flags & ~PANEL_FLAG_OPEN) | (PANEL_FLAG_CLOSED|PANEL_FLAG_SLIDING);
	else
		panel->flags = (panel->flags & ~PANEL_FLAG_CLOSED) | (PANEL_FLAG_OPEN|PANEL_FLAG_SLIDING);
}

// <LegoRR.exe @0045ab30>
/// Returns true if the panel is closed and not sliding.
bool32 __cdecl LegoRR::Panel_IsFullyClosed(Panel_Type panelType)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];
	if ((panel->flags & PANEL_FLAG_CLOSED) && !(panel->flags & PANEL_FLAG_SLIDING)) return true;
	return false;
}

// <LegoRR.exe @0045ab60>
/// Returns true if the panel is open and not sliding.
bool32 __cdecl LegoRR::Panel_IsFullyOpen(Panel_Type panelType)
{
	PanelData* panel = &panelGlobs.panelTable[panelType];
	if ((panel->flags & PANEL_FLAG_OPEN) && !(panel->flags & PANEL_FLAG_SLIDING)) return true;
	return false;
}

// <LegoRR.exe: no separate copy>
/// Returns non-zero (the sliding flag value) if the panel is sliding.
bool32 __cdecl LegoRR::Panel_IsSliding(Panel_Type panelType)
{
	return (panelGlobs.panelTable[panelType].flags & PANEL_FLAG_SLIDING);
}

// <LegoRR.exe @0045abb0>
/// Sets whether a panel button can be toggled.
void __cdecl LegoRR::Panel_Button_SetToggleable(Panel_Type panelType, PanelButton_Type buttonType, bool32 toggleable)
{
	PanelButtonData* button = &panelGlobs.panelTable[panelType].buttonList[buttonType];
	if (toggleable)
		button->flags |= PANELBUTTON_FLAG_TOGGLEABLE;
	else
		button->flags &= ~PANELBUTTON_FLAG_TOGGLEABLE;
}

// <LegoRR.exe @0045abf0>
/// Sets the toggled state of a toggleable panel button. Untoggling also clears the down state.
void __cdecl LegoRR::Panel_Button_SetToggled(Panel_Type panelType, PanelButton_Type buttonType, bool32 toggled)
{
	PanelButtonData* button = &panelGlobs.panelTable[panelType].buttonList[buttonType];
	if (button->flags & PANELBUTTON_FLAG_TOGGLEABLE) {
		if (toggled)
			button->flags |= PANELBUTTON_FLAG_TOGGLED;
		else
			button->flags &= ~(PANELBUTTON_FLAG_TOGGLED|PANELBUTTON_FLAG_DOWN);
	}
}

// <LegoRR.exe @0045ac30>
/// Allocates a panel's buttons and loads their areas, images (black transparent) and tooltips.
void __cdecl LegoRR::Panel_CreateButtons(Panel_Type panelType, uint32 count, const PanelButton_Type* buttonTypes, const Area2F* areas, char** imageNames, char** imageHoverNames, char** imagePressedNames, const ToolTip_Type* toolTips)
{
	if (count == 0)
		return;

	PanelData* panel = &panelGlobs.panelTable[panelType];
	panel->buttonList = static_cast<PanelButtonData*>(Gods98::Mem_Alloc(count * sizeof(PanelButtonData)));
	panel->buttonCount = count;

	/// NOTE: Vanilla does not initialise reserved1 or clickCount.
	for (uint32 i = 0; i < count; i++) {
		PanelButtonData* button = &panel->buttonList[buttonTypes[i]];

		button->rect.left   = areas[i].x;
		button->rect.top    = areas[i].y;
		button->rect.right  = areas[i].width + areas[i].x;
		button->rect.bottom = areas[i].height + areas[i].y;
		button->image = nullptr;
		button->imageHover = nullptr;
		button->imagePressed = nullptr;
		button->toolTipType = toolTips[i];

		if (imageNames != nullptr && imageNames[i] != nullptr) {
			button->image = Gods98::Image_LoadBMPScaled(imageNames[i], 0, 0);
			if (button->image != nullptr) {
				Gods98::Image_SetupTrans(button->image, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
		if (imageHoverNames != nullptr && imageHoverNames[i] != nullptr) {
			button->imageHover = Gods98::Image_LoadBMPScaled(imageHoverNames[i], 0, 0);
			if (button->imageHover != nullptr) {
				Gods98::Image_SetupTrans(button->imageHover, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
		if (imagePressedNames != nullptr && imagePressedNames[i] != nullptr) {
			button->imagePressed = Gods98::Image_LoadBMPScaled(imagePressedNames[i], 0, 0);
			if (button->imagePressed != nullptr) {
				Gods98::Image_SetupTrans(button->imagePressed, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
		button->flags = PANELBUTTON_FLAG_NONE;
	}
}

// <LegoRR.exe: address not established>
/// Handles mouse interaction with all panel buttons and the info scroll. Returns true if the mouse is over a panel control.

// <LegoRR.exe @0045b310>
/// Finds the panel button under the mouse and updates button hover/down/toggled states. Returns true if over a button.
bool32 __cdecl LegoRR::Panel_CheckButtonCollision(OUT Panel_Type* panelType, OUT PanelButton_Type* panelButton, sint32 mouseX, sint32 mouseY, bool32 leftButton, bool32 leftButtonLast, OPTIONAL OUT bool32* outClicked, OPTIONAL OUT bool32* panelCollision)
{
	bool32 isOverButton = false;

	if (outClicked != nullptr) {
		*outClicked = false;
	}
	*panelButton = PanelButton_Type_Count;
	*panelType = Panel_Type_Count;

	// While dragging the rotation control, keep it captured.
	if (panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_ACTIVE) {
		*panelType = Panel_CameraControl;
		*panelButton = PanelButton_CameraControl_Rotate;
		return true;
	}

	for (uint32 p = 0; p < Panel_Type_Count; p++) {
		const Panel_Type type = static_cast<Panel_Type>(p);
		PanelData* panel = &panelGlobs.panelTable[type];

		if (!(panel->flags & PANEL_FLAG_HASIMAGE))
			continue;

		if (panelCollision != nullptr && type != Panel_RadarFill && type != Panel_RadarOverlay &&
			!Panel_TestPointInsideImage(type, mouseX, mouseY))
		{
			*panelCollision = true;
		}

		for (uint32 b = 0; b < panel->buttonCount; b++) {
			PanelButtonData* button = &panel->buttonList[b];

			bool32 hit = false;
			if (!isOverButton) {
				if (type == Panel_CameraControl && b == PanelButton_CameraControl_Rotate) {
					hit = Panel_TestPointInsideCircle(mouseX, mouseY, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, panelGlobs.rotateRadius);
				}
				else {
					hit = Panel_TestPointInsideRect(panel, &button->rect, mouseX, mouseY);
				}
			}

			if (isOverButton || !hit) {
				// Not over this button: drop hover, and keep it down only if toggled.
				button->flags &= ~PANELBUTTON_FLAG_HOVER;
				if (button->flags & PANELBUTTON_FLAG_TOGGLED)
					button->flags |= PANELBUTTON_FLAG_DOWN;
				else
					button->flags &= ~PANELBUTTON_FLAG_DOWN;
				continue;
			}

			*panelType = type;

			if (leftButton) {
				if (panelGlobs.currentButton == PanelButton_Type_Count) {
					if (!leftButtonLast) {
						// Button pressed this frame.
						panelGlobs.currentPanel = type;
						panelGlobs.currentButton = static_cast<PanelButton_Type>(b);
						*panelButton = static_cast<PanelButton_Type>(b);
						button->flags = (button->flags & ~PANELBUTTON_FLAG_HOVER) | PANELBUTTON_FLAG_DOWN;
					}
				}
				else if (type == panelGlobs.currentPanel && b == static_cast<uint32>(panelGlobs.currentButton)) {
					*panelButton = static_cast<PanelButton_Type>(b);
					button->flags = (button->flags & ~PANELBUTTON_FLAG_HOVER) | PANELBUTTON_FLAG_DOWN;
				}
			}
			else {
				ToolTip_Type toolTipType = button->toolTipType;
				if (toolTipType == ToolTip_CamControlCycle && objectGlobs.cycleBuildingCount == 0 &&
					(objectGlobs.flags & LegoObject_GlobFlags::OBJECT_GLOB_FLAG_CYCLEUNITS))
				{
					ToolTip_Activate(ToolTip_CamControlCycleMinifigures);
				} else {
					ToolTip_Activate(toolTipType);
				}

				if (panelGlobs.currentButton == PanelButton_Type_Count) {
					*panelButton = static_cast<PanelButton_Type>(b);
					button->flags = (button->flags & ~PANELBUTTON_FLAG_DOWN) | PANELBUTTON_FLAG_HOVER;
				}
				else if (type == panelGlobs.currentPanel && b == static_cast<uint32>(panelGlobs.currentButton)) {
					// Button released over the same button it was pressed on.
					*panelButton = static_cast<PanelButton_Type>(b);
					if (button->flags & PANELBUTTON_FLAG_TOGGLEABLE) {
						if (button->flags & PANELBUTTON_FLAG_TOGGLED)
							button->flags &= ~PANELBUTTON_FLAG_TOGGLED;
						else
							button->flags |= PANELBUTTON_FLAG_TOGGLED;
					}
					if (outClicked != nullptr) {
						*outClicked = true;
					}
					button->flags = (button->flags & ~PANELBUTTON_FLAG_DOWN) | PANELBUTTON_FLAG_HOVER;
				}
			}
			isOverButton = true;
		}
	}

	if (!leftButton) {
		panelGlobs.currentPanel = Panel_Type_Count;
		panelGlobs.currentButton = PanelButton_Type_Count;
	}
	return isOverButton;
}

// <LegoRR.exe @0045b590>
/// Tests if the mouse is inside a rect relative to the panel's position.
bool32 __cdecl LegoRR::Panel_TestPointInsideRect(PanelData* panel, const Rect2F* rect, sint32 mouseX, sint32 mouseY)
{
	mouseX -= static_cast<sint32>(panel->position.x);
	mouseY -= static_cast<sint32>(panel->position.y);

	if (static_cast<real32>(mouseX) >= rect->left && static_cast<real32>(mouseY) < rect->bottom &&
		static_cast<real32>(mouseY) >= rect->top && static_cast<real32>(mouseX) < rect->right)
	{
		return true;
	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// Clears the priority list top/up button flags.
void __cdecl LegoRR::Panel_PriorityList_ResetButtons(void)
{
	panelGlobs.flags &= ~(PANEL_GLOB_FLAG_PRIORITIES_TOP|PANEL_GLOB_FLAG_PRIORITIES_UP);
}

// <LegoRR.exe @0045b620>
/// Turns off or moves up a priority for the priority list Disable/UpOne buttons.
void __cdecl LegoRR::Panel_PriorityList_HandleButton(PanelButton_Type buttonType)
{
	switch (buttonType) {
	case PanelButton_PriorityList_Disable1: Priorities_TurnPriorityOff(0); break;
	case PanelButton_PriorityList_Disable2: Priorities_TurnPriorityOff(1); break;
	case PanelButton_PriorityList_Disable3: Priorities_TurnPriorityOff(2); break;
	case PanelButton_PriorityList_Disable4: Priorities_TurnPriorityOff(3); break;
	case PanelButton_PriorityList_Disable5: Priorities_TurnPriorityOff(4); break;
	case PanelButton_PriorityList_Disable6: Priorities_TurnPriorityOff(5); break;
	case PanelButton_PriorityList_Disable7: Priorities_TurnPriorityOff(6); break;
	case PanelButton_PriorityList_Disable8: Priorities_TurnPriorityOff(7); break;
	case PanelButton_PriorityList_Disable9: Priorities_TurnPriorityOff(8); break;
	case PanelButton_PriorityList_UpOne1:   Priorities_MovePriorityUp(1); break;
	case PanelButton_PriorityList_UpOne2:   Priorities_MovePriorityUp(2); break;
	case PanelButton_PriorityList_UpOne3:   Priorities_MovePriorityUp(3); break;
	case PanelButton_PriorityList_UpOne4:   Priorities_MovePriorityUp(4); break;
	case PanelButton_PriorityList_UpOne5:   Priorities_MovePriorityUp(5); break;
	case PanelButton_PriorityList_UpOne6:   Priorities_MovePriorityUp(6); break;
	case PanelButton_PriorityList_UpOne7:   Priorities_MovePriorityUp(7); break;
	case PanelButton_PriorityList_UpOne8:   Priorities_MovePriorityUp(8); break;
	default: break;
	}
}

// <LegoRR.exe @0045b740>
/// Sets up the Information panel's scroll bar and its text window.
void __cdecl LegoRR::Panel_ScrollInfo_Initialise(void)
{
	Area2F rect;

	ScrollInfo_Initialise("Interface\\InfoPanel\\scrollInfo.bmp", false, 0, Panel_Information, nullptr);
	ScrollInfo_SetPanelOffset(false, 8, 33);

	rect.x = 0.0f;
	rect.y = 0.0f;
	rect.width = 18.0f;
	rect.height = 11.0f;
	ScrollInfo_AddStruct1C(false, true, &rect, nullptr, nullptr);

	rect.x = 0.0f;
	rect.y = 11.0f;
	rect.width = 18.0f;
	rect.height = 11.0f;
	ScrollInfo_AddStruct1C(false, false, &rect, nullptr, nullptr);

	rect.x = 0.0f;
	rect.y = 0.0f;
	rect.width = 0.0f;
	rect.height = 0.0f;
	ScrollInfo_AddCreateStruct28(false, &rect, 1, 0, "Interface\\Buttons\\scrollInfoSld.bmp");

	rect.x = 40.0f;
	rect.y = 12.0f;
	rect.width = 180.0f;
	rect.height = 43.0f;
	panelGlobs.infoTextWnd = Panel_TextWindow_Create(Panel_Information, legoGlobs.fontStandard, &rect, 256);
}

// <LegoRR.exe @0045b850>
/// Creates the Encyclopedia panel's text window.
void __cdecl LegoRR::Panel_Encyclopedia_Initialise(void)
{
	const Area2F rect = { 21.0f, 11.0f, 221.0f, 227.0f };
	panelGlobs.encyclopediaTextWnd = Panel_TextWindow_Create(Panel_Encyclopedia, legoGlobs.fontStandard, &rect, 1024);
}

// <LegoRR.exe: address not established>
/// Tests if a point is strictly inside a circle.
VC5_SYMPAD_Y(34, 8997);
#include "../Gods98/Maths.h"
bool32 __cdecl LegoRR::Panel_TestPointInsideCircle(sint32 x, sint32 y, sint32 centerX, sint32 centerY, sint32 radius)
{
	Point2F vec;

	vec.x = (real32)(centerX - x);
	vec.y = (real32)(centerY - y);

	if (Gods98::Maths_Vector2DModulus(&vec) < (real32)radius) return true;
	return false;
}

// <LegoRR.exe @0045b900>
/// Divides a point by the radius.
void __cdecl LegoRR::Panel_RotationControl_NormalizePointRadius(sint32 x, sint32 y, sint32 radius, OUT real32* out_x, OUT real32* out_y)
{
	*out_x = static_cast<real32>(x) / static_cast<real32>(radius);
	*out_y = static_cast<real32>(y) / static_cast<real32>(radius);
}

// <LegoRR.exe @0045b930>
/// Projects the mouse position onto a circle of (radius - 1) around the center.
void __cdecl LegoRR::Panel_RotationControl_ClampPointInsideCircle(IN OUT sint32* mouseX, IN OUT sint32* mouseY, sint32 centerX, sint32 centerY, sint32 radius)
{

	Point2F mouse, center, vec;
	real32 dist;

	mouse.x = (real32)*mouseX;
	mouse.y = (real32)*mouseY;
	center.x = (real32)centerX;
	center.y = (real32)centerY;
	Gods98::Maths_Vector2DSubtract(&vec, &mouse, &center);
	dist = (real32)radius - 1.0f;
	Gods98::Maths_Vector2DNormalize(&vec);
	Gods98::Maths_Vector2DScale(&vec, &vec, dist);

	*mouseX = (sint32)(vec.x + center.x);
	*mouseY = (sint32)(vec.y + center.y);

}

// <LegoRR.exe @0045b9d0>
/// Loads the camera rotation control center, radius and arrow images from the config.
void __cdecl LegoRR::Panel_RotationControl_Initialise(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[10];
	const char* value;
	char* str;

	value = Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PanelRotationControl", "CenterPositionX"));
	panelGlobs.rotateCenter.x = (value != nullptr ? std::atoi(value) : 1);

	value = Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PanelRotationControl", "CenterPositionY"));
	panelGlobs.rotateCenter.y = (value != nullptr ? std::atoi(value) : 1);

	value = Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "PanelRotationControl", "Radius"));
	panelGlobs.rotateRadius = (value != nullptr ? std::atoi(value) : 1);

	/// NOTE: Vanilla does not check the number of parts, and calls Image_SetPenZeroTrans even if the image fails to load.
	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "PanelRotationControl", "LeftImage"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		panelGlobs.rotateLeftImage = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
		Gods98::Image_SetPenZeroTrans(panelGlobs.rotateLeftImage);
		panelGlobs.rotateLeftOffset.x = static_cast<real32>(std::atof(stringParts[1]));
		panelGlobs.rotateLeftOffset.y = static_cast<real32>(std::atof(stringParts[2]));
		Gods98::Mem_Free(str);
	}
	else {
		panelGlobs.rotateLeftImage = nullptr;
	}

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "PanelRotationControl", "RightImage"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		panelGlobs.rotateRightImage = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
		Gods98::Image_SetPenZeroTrans(panelGlobs.rotateRightImage);
		panelGlobs.rotateRightOffset.x = static_cast<real32>(std::atof(stringParts[1]));
		panelGlobs.rotateRightOffset.y = static_cast<real32>(std::atof(stringParts[2]));
		Gods98::Mem_Free(str);
	}
	else {
		panelGlobs.rotateRightImage = nullptr;
	}

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "PanelRotationControl", "UpImage"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		panelGlobs.rotateUpImage = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
		Gods98::Image_SetPenZeroTrans(panelGlobs.rotateUpImage);
		panelGlobs.rotateUpOffset.x = static_cast<real32>(std::atof(stringParts[1]));
		panelGlobs.rotateUpOffset.y = static_cast<real32>(std::atof(stringParts[2]));
		Gods98::Mem_Free(str);
	}
	else {
		panelGlobs.rotateUpImage = nullptr;
	}

	str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "PanelRotationControl", "DownImage"));
	if (str != nullptr) {
		Gods98::Util_Tokenise(str, stringParts, ",");
		panelGlobs.rotateDownImage = Gods98::Image_LoadBMPScaled(stringParts[0], 0, 0);
		Gods98::Image_SetPenZeroTrans(panelGlobs.rotateDownImage);
		panelGlobs.rotateDownOffset.x = static_cast<real32>(std::atof(stringParts[1]));
		panelGlobs.rotateDownOffset.y = static_cast<real32>(std::atof(stringParts[2]));
		Gods98::Mem_Free(str);
	}
	else {
		panelGlobs.rotateDownImage = nullptr;
	}
}

// <LegoRR.exe @0045bcd0>
/// Rotates/tilts the main camera from the mouse offset within the rotation control, and flags which arrows to draw.
bool32 __cdecl LegoRR::Panel_RotationControl_HandleRotation(sint32 mouseX, sint32 mouseY, real32 elapsedAbs)
{
	bool32 inside = Panel_TestPointInsideCircle(mouseX, mouseY, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, panelGlobs.rotateRadius);

	if (!inside) {
    if (!(panelGlobs.flags & PANEL_GLOB_FLAG_ROTATECONTROL_ACTIVE)) {
      return inside;
    }
  }

	if (!inside) {
		// Still dragging outside of the control: pull the cursor back to its edge.
		Panel_RotationControl_ClampPointInsideCircle(&mouseX, &mouseY, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, panelGlobs.rotateRadius);
		Gods98::Input_SetCursorPos(mouseX, mouseY);
	}
	else if (Panel_TestPointInsideCircle(mouseX, mouseY, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, 4)) {
		return true; // Inside the dead zone.
	}

	panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_ACTIVE;

	real32 x, y;
	Panel_RotationControl_NormalizePointRadius(panelGlobs.rotateCenter.x - mouseX, mouseY - panelGlobs.rotateCenter.y,
											   panelGlobs.rotateRadius, &x, &y);

	if (Panel_TestPointInsideCircle(mouseX, panelGlobs.rotateCenter.y, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, 3)) {
		// Horizontally centered: tilt only.
		Camera_AddTilt(legoGlobs.cameraMain, y * elapsedAbs * 0.04f);
		if (y < 0.0f)
			panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_UP;
		else
			panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_DOWN;
		return true;
	}

	if (Panel_TestPointInsideCircle(panelGlobs.rotateCenter.x, mouseY, panelGlobs.rotateCenter.x, panelGlobs.rotateCenter.y, 3)) {
		// Vertically centered: rotate only.
		Camera_AddRotation(legoGlobs.cameraMain, x * elapsedAbs * 0.04f);
		if (x < 0.0f)
			panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_RIGHT;
		else
			panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_LEFT;
		return true;
	}

	Camera_AddRotation(legoGlobs.cameraMain, x * elapsedAbs * 0.04f);
	Camera_AddTilt(legoGlobs.cameraMain, y * elapsedAbs * 0.04f);
	if (y < 0.0f)
		panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_UP;
	else
		panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_DOWN;

	if (x < 0.0f)
		panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_RIGHT;
	else
		panelGlobs.flags |= PANEL_GLOB_FLAG_ROTATECONTROL_LEFT;
	return true;
}

// <LegoRR.exe @0045bf20>
/// Zooms the main camera for the camera control zoom buttons.
void __cdecl LegoRR::Panel_RotationControl_HandleButtons(PanelButton_Type buttonType, real32 elapsedAbs)
{
	if (buttonType == PanelButton_CameraControl_ZoomIn) {
		Camera_AddZoom(legoGlobs.cameraMain, elapsedAbs * -3.0f);
	}
	else if (buttonType == PanelButton_CameraControl_ZoomOut) {
		Camera_AddZoom(legoGlobs.cameraMain, elapsedAbs * 3.0f);
	}
}

// <LegoRR.exe @0045bf70>
/// Gets a panel button's area (relative to its panel).
void __cdecl LegoRR::Panel_Button_GetArea(Panel_Type panelType, PanelButton_Type buttonType, OUT Area2F* area)
{
	const PanelButtonData* button = &panelGlobs.panelTable[panelType].buttonList[buttonType];
	area->x = button->rect.left;
	area->y = button->rect.top;
	area->width  = button->rect.right - button->rect.left;
	area->height = button->rect.bottom - button->rect.top;
}

// <LegoRR.exe @0045bfb0>
/// Loads the crystal sidebar images with black transparency.
void __cdecl LegoRR::Panel_Crystals_Initialise(const char* smallCrystal, const char* usedCrystal, const char* noSmallCrystal)
{
	panelGlobs.crystalSmallImage = Gods98::Image_LoadBMPScaled(smallCrystal, 0, 0);
	if (panelGlobs.crystalSmallImage != nullptr) {
		Gods98::Image_SetupTrans(panelGlobs.crystalSmallImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	panelGlobs.crystalUsedImage = Gods98::Image_LoadBMPScaled(usedCrystal, 0, 0);
	if (panelGlobs.crystalUsedImage != nullptr) {
		Gods98::Image_SetupTrans(panelGlobs.crystalUsedImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	panelGlobs.crystalNoSmallImage = Gods98::Image_LoadBMPScaled(noSmallCrystal, 0, 0);
	if (panelGlobs.crystalNoSmallImage != nullptr) {
		Gods98::Image_SetupTrans(panelGlobs.crystalNoSmallImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
}

// <LegoRR.exe @0045c040>
/// Loads the level's crystal quota for the sidebar, limited to 1..26.

void __cdecl LegoRR::Panel_Crystals_LoadRewardQuota(const Gods98::Config* config, const char* gameName, const char* levelName)
{
	const char* str = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, levelName, "Reward", "Quota", "Crystals", 0));
	if (str != nullptr) {
		str = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, levelName, "Reward", "Quota", "Crystals", 0));
	} else {
		str = "";
	}
	panelGlobs.crystalQuota = std::atoi(str);
	if (panelGlobs.crystalQuota > 26) panelGlobs.crystalQuota = 26;
	else if (panelGlobs.crystalQuota == 0) panelGlobs.crystalQuota = 26;
}

// <LegoRR.exe @0045c0d0>
/// Draws the crystal count and the sidebar crystal column, using the most common count over the last 6 frames.
void __cdecl LegoRR::Panel_Crystals_Draw(uint32 crystals, uint32 usedCrystals, real32 elapsedGame_unused)
{
	struct CrystalTally {
		uint32 value;
		uint32 count;
	};
	CrystalTally tallies[2][6] = { 0 };
	uint32 tallySizes[2] = { 0 };

	// Shift the history of both counts down by one and add the new values.
	for (uint32 i = 0; i < 5; i++) {
		for (uint32 r = 0; r < 2; r++) {
			panelGlobs.s_crystalShifts[r][i] = panelGlobs.s_crystalShifts[r][i + 1];
		}
	}
	panelGlobs.s_crystalShifts[0][5] = crystals;
	panelGlobs.s_crystalShifts[1][5] = usedCrystals;

	// Tally how often each value occurs.
	for (uint32 r = 0; r < 2; r++) {
		for (uint32 k = 0; k < 6; k++) {
			uint32 i;
			for (i = 0; i < tallySizes[r]; i++) {
				if (tallies[r][i].value == panelGlobs.s_crystalShifts[r][k]) {
					tallies[r][i].count++;
					break;
				}
			}
			if (i == tallySizes[r]) {
				tallies[r][i].value = panelGlobs.s_crystalShifts[r][k];
				tallies[r][i].count = 1;
				tallySizes[r]++;
			}
		}
	}

	// Use the most common value (first one wins ties).
	for (uint32 r = 0; r < 2; r++) {
		uint32 best = 0;
		for (uint32 i = 0; i < tallySizes[r]; i++) {
			if (tallies[r][i].count > best) {
				best = tallies[r][i].count;
				if (r == 0)
					crystals = tallies[0][i].value;
				else
					usedCrystals = tallies[r][i].value;
			}
		}
	}

	Panel_PrintF(Panel_CrystalSideBar, legoGlobs.fontToolTip, 41, 469, true, "%i", crystals);

	if (panelGlobs.crystalNoSmallImage != nullptr) {
		Point2F destPos = { 624.0f, 429.0f };
		uint32 i = panelGlobs.crystalQuota;
		while (i-- > 0) {
			Gods98::Image_DisplayScaled(panelGlobs.crystalNoSmallImage, nullptr, &destPos, nullptr);
			destPos.y -= 17.0f;
		}
	}

	if (panelGlobs.crystalSmallImage != nullptr) {
		Gods98::Image* image = panelGlobs.crystalSmallImage;
		uint32 drawn = 0;
		if (crystals > panelGlobs.crystalQuota) crystals = panelGlobs.crystalQuota;
		if (usedCrystals > panelGlobs.crystalQuota) usedCrystals = panelGlobs.crystalQuota;

		Point2F destPos = { 624.0f, 429.0f };
		if (panelGlobs.crystalUsedImage != nullptr) {
			/// NOTE: Vanilla draws the used crystals with crystalSmallImage and the remaining ones with crystalUsedImage.
			for (; drawn < usedCrystals; drawn++) {
				Gods98::Image_DisplayScaled(panelGlobs.crystalSmallImage, nullptr, &destPos, nullptr);
				destPos.y -= 17.0f;
			}
			image = panelGlobs.crystalUsedImage;
		}
		for (; drawn < crystals; drawn++) {
			Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
			destPos.y -= 17.0f;
		}
	}
}

// <LegoRR.exe @0045c340>
/// Loads the air meter juice and no-air images and their offsets.
void __cdecl LegoRR::Panel_AirMeter_Initialise(const char* airJuiceName, uint32 juiceX, uint32 juiceY, uint32 juiceLength, const char* noAirName, uint32 noAirX, uint32 noAirY)
{
	panelGlobs.airMeterJuiceImage = Gods98::Image_LoadBMPScaled(airJuiceName, 0, 0);
	panelGlobs.airMeterJuiceOffset.x = static_cast<real32>(juiceX);
	panelGlobs.airMeterJuiceOffset.y = static_cast<real32>(juiceY);
	panelGlobs.airMeterJuiceLength = juiceLength;

	panelGlobs.airMeterNoAirImage = Gods98::Image_LoadBMPScaled(noAirName, 0, 0);
	if (panelGlobs.airMeterNoAirImage != nullptr) {
		Gods98::Image_SetupTrans(panelGlobs.airMeterNoAirImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	panelGlobs.airMeterNoAirOffset.x = static_cast<real32>(noAirX);
	panelGlobs.airMeterNoAirOffset.y = static_cast<real32>(noAirY);
}

// <LegoRR.exe @0045c3f0>
/// Draws the air meter juice bar scaled to the oxygen percentage.
void __cdecl LegoRR::Panel_AirMeter_DrawJuice(Panel_Type panelType, real32 oxygen)
{
	if (panelGlobs.airMeterJuiceImage == nullptr) {
    return;
  }
  if (oxygen <= 0.0f) {
    return;
  }
  Point2F destSize; // (width, height)
		destSize.y = static_cast<real32>(static_cast<sint32>(panelGlobs.airMeterJuiceImage->height));
		if (oxygen > 100.0f) {
			oxygen = 100.0f;
		}
		real32 scaledLength = static_cast<real32>(panelGlobs.airMeterJuiceLength) * 0.01f;
		destSize.x = scaledLength * oxygen;

		const Point2F destPos = {
			panelGlobs.panelTable[panelType].position.x + panelGlobs.airMeterJuiceOffset.x,
			panelGlobs.panelTable[panelType].position.y + panelGlobs.airMeterJuiceOffset.y,
		};
		Gods98::Image_DisplayScaled(panelGlobs.airMeterJuiceImage, nullptr, &destPos, &destSize);
  return;
}

// <LegoRR.exe: no separate copy>
/// Sets whether the oxygen level is low.
void __cdecl LegoRR::Panel_AirMeter_SetOxygenLow(bool32 o2Low)
{
	panelGlobs.airMeterOxygenLow = o2Low;
}

// <LegoRR.exe @0045c4b0>
/// Flashes the no-air warning image while oxygen is low.
void __cdecl LegoRR::Panel_AirMeter_DrawOxygenLow(Panel_Type panelType)
{
	Gods98::Image* image = panelGlobs.airMeterNoAirImage;
	if (image != nullptr) {
		const Point2F destPos = {
			panelGlobs.panelTable[panelType].position.x + panelGlobs.airMeterNoAirOffset.x,
			panelGlobs.panelTable[panelType].position.y + panelGlobs.airMeterNoAirOffset.y,
		};
		if (panelGlobs.airMeterOxygenLow && Interface_GetFlashingState()) {
			Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
		}
	}
}

// <LegoRR.exe @0045c520>
/// Loads the ore sidebar meter image, position and height.
void __cdecl LegoRR::Panel_CryOreSideBar_Initialise(const char* sidebarName, uint32 xPos, uint32 yPos, uint32 meterOffset)
{
	panelGlobs.cryOreSideBarImage = Gods98::Image_LoadBMPScaled(sidebarName, 0, 0);
	panelGlobs.cryOreSideBarOffset.x = (float)xPos;
	panelGlobs.cryOreSideBarOffset.y = (float)yPos;
	panelGlobs.cryOreMeterOffset = meterOffset;
}

// <LegoRR.exe @0045c580>
/// Moves the ore meter value up or down by the given number of steps, clamped to a minimum of 0.
void __cdecl LegoRR::Panel_CryOreSideBar_ChangeOreMeter(bool32 increment, uint32 amount)
{
	if (increment) {
		for (; amount > 0; amount--) {
			panelGlobs.cryOreMeterValue = panelGlobs.cryOreMeterValue - (1.0f - panelGlobs.cryOreMeterValue) * -0.05f;
		}
	}
	else {
		for (; amount > 0; amount--) {
			panelGlobs.cryOreMeterValue = ((panelGlobs.cryOreMeterValue - 0.05f) * 20.0f) * (1.0f / 19.0f);
		}
	}
	if (panelGlobs.cryOreMeterValue < 0.0f) {
		panelGlobs.cryOreMeterValue = 0.0f;
	}
}

// <LegoRR.exe @0045c5f0>
/// Draws the ore sidebar meter, growing upwards from its offset.
void __cdecl LegoRR::Panel_CryOreSideBar_Draw(void)
{
	if (panelGlobs.cryOreSideBarImage != nullptr && panelGlobs.cryOreMeterValue > 0.0f) {
		Point2F destSize; // (width, height)
		destSize.x = static_cast<real32>(static_cast<sint32>(panelGlobs.cryOreSideBarImage->width));
		destSize.y = static_cast<real32>(panelGlobs.cryOreMeterOffset) * panelGlobs.cryOreMeterValue;
		const Point2F destPos = {
			panelGlobs.cryOreSideBarOffset.x,
			panelGlobs.cryOreSideBarOffset.y - destSize.y,
		};
		Gods98::Image_DisplayScaled(panelGlobs.cryOreSideBarImage, nullptr, &destPos, &destSize);
	}
}

// <LegoRR.exe @0045c670>
/// Starts the advisor pointing at the given panel button, if it has one.
bool32 __cdecl LegoRR::Panel_SetCurrentAdvisorFromButton(Panel_Type panelType, PanelButton_Type buttonType, bool32 setFlag2)
{
	Advisor_Type advisorType;
	if (Panel_GetAdvisorTypeFromButton(panelType, buttonType, &advisorType)) {
		Advisor_Start(advisorType, setFlag2);
		return true;
	}
	return false;
}

// <LegoRR.exe @0045c6b0>
/// Gets the advisor position type that points at a panel button. Returns false if there is none.
bool32 __cdecl LegoRR::Panel_GetAdvisorTypeFromButton(Panel_Type panelType, PanelButton_Type buttonType, OUT Advisor_Type* advisorType)
{
	*advisorType = Advisor_Type_Count;

	switch (panelType) {
	case Panel_Radar:
		if (buttonType == PanelButton_Radar_Toggle) *advisorType = Advisor_PanelPoint_RadarToggle;
		else if (buttonType == PanelButton_Radar_TaggedObjectView) *advisorType = Advisor_PanelPoint_RadarTaggedObjectView;
		else if (buttonType == PanelButton_Radar_ZoomIn) *advisorType = Advisor_PanelPoint_RadarZoomIn;
		else if (buttonType == PanelButton_Radar_ZoomOut) *advisorType = Advisor_PanelPoint_RadarZoomOut;
		else if (buttonType == PanelButton_Radar_MapView) *advisorType = Advisor_PanelPoint_RadarMapView;
		break;
	case Panel_InfoDock:
		if (buttonType == PanelButton_InfoDock_Goto) *advisorType = Advisor_PanelPoint_InfoDockGoto;
		else if (buttonType == PanelButton_InfoDock_Close) *advisorType = Advisor_PanelPoint_InfoDockClose;
		break;
	case Panel_TopPanel:
		if (buttonType == PanelButton_TopPanel_Options) *advisorType = Advisor_PanelPoint_TopPanelOptions;
		else if (buttonType == PanelButton_TopPanel_Priorities) *advisorType = Advisor_PanelPoint_TopPanelPriorities;
		else if (buttonType == PanelButton_TopPanel_CallToArms) *advisorType = Advisor_PanelPoint_TopPanelCallToArms;
		break;
	case Panel_CameraControl:
		if (buttonType == PanelButton_CameraControl_ZoomIn) *advisorType = Advisor_PanelPoint_ControlZoomIn;
		else if (buttonType == PanelButton_CameraControl_ZoomOut) *advisorType = Advisor_PanelPoint_ControlZoomOut;
		break;
	}
	return (*advisorType != Advisor_Type_Count);
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00500898>
__declspec(selectany) char unused_00500898[512] = { 0 };
}
