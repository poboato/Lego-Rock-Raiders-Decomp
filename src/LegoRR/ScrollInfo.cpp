// ScrollInfo.cpp : 
//

#include <cmath>
#include <cstdarg>

#include "../Gods98/Memory.h"
#include "../Gods98/Images.h"

#include "Panels.h"
#include "ScrollInfo.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(12, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @005013c0>
bool32 s_ScrollInfo_BOOL_005023c0;
// <LegoRR.exe @00552140>
__declspec(selectany) ScrollInfoStruct_20 g_ScrollInfos[1] = { 0 };
// <LegoRR.exe @00552160>
__declspec(selectany) sint32 s_ScrollInfo_HeldControl = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004636b0>
/// Sets up scroll infos from repeated (filename, index, unkFlags, panelType) groups, ending at a null filename.
void __cdecl LegoRR::ScrollInfo_Initialise(const char* filename, bool32 index, uint32 unkFlags, Panel_Type panelType, ...)
{
	std::va_list args;
	va_start(args, panelType);

	while (filename != nullptr) {
		ScrollInfoStruct_20* info = &g_ScrollInfos[index];
		info->flags = 0x1;
		if (unkFlags) info->flags = 0x11;
		else info->flags = 0x9;
		info->image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
		if (info->image != nullptr) {
			info->flags |= 0x4;
		}
		info->panelType = panelType;

		filename  = va_arg(args, const char*);
		index     = va_arg(args, bool32);
		unkFlags  = va_arg(args, uint32);
		panelType = static_cast<Panel_Type>(va_arg(args, sint32));
	}

	va_end(args);
}

// <LegoRR.exe @00463730>
/// Sets the scroll info offset relative to its panel.
void __cdecl LegoRR::ScrollInfo_SetPanelOffset(bool32 index, uint32 x_or_width, uint32 y_or_height)
{
	ScrollInfoStruct_20* scroll = &g_ScrollInfos[index];
	scroll->pointOrSize.x = static_cast<real32>(x_or_width);
	scroll->pointOrSize.y = static_cast<real32>(y_or_height);
}

// <LegoRR.exe @00463770>
/// Creates one of the two scroll buttons with its area and optional highlight/pressed images.
void __cdecl LegoRR::ScrollInfo_AddStruct1C(bool32 index, bool32 use50InsteadOf4c, const Area2F* rect, OPTIONAL const char* filename1, OPTIONAL const char* filename2)
{
	ScrollInfoSubStruct_1c* button;
	
	uint8* pScrollInfo = (uint8*)&g_ScrollInfos[0] + (index << 5);
	
	if (!use50InsteadOf4c) {
		button = *(ScrollInfoSubStruct_1c**)(pScrollInfo + 0xc) = static_cast<ScrollInfoSubStruct_1c*>(Gods98::Mem_Alloc(0x1c));
	}
	else {
		button = *(ScrollInfoSubStruct_1c**)(pScrollInfo + 0x10) = static_cast<ScrollInfoSubStruct_1c*>(Gods98::Mem_Alloc(0x1c));
	}

	button->point1.x = rect->x;
	button->point1.y = rect->y;
	button->point2.x = rect->width + rect->x;
	button->point2.y = rect->height + rect->y;
	button->image1 = nullptr;
	button->image2 = nullptr;

	if (filename1 != nullptr) {
		button->image1 = Gods98::Image_LoadBMPScaled(filename1, 0, 0);
	}
	if (filename2 != nullptr) {
		button->image2 = Gods98::Image_LoadBMPScaled(filename2, 0, 0);
	}
	button->flags = 0;
}

// <LegoRR.exe @00463810>
/// Creates the scroll slider with its track area, position count, current position and image.
void __cdecl LegoRR::ScrollInfo_AddCreateStruct28(bool32 index, Area2F* area, sint32 number, sint32 startPos, const char* filename)
{
	ScrollInfoStruct_20* info = &g_ScrollInfos[index];

	info->substruct28 = static_cast<ScrollInfoSubStruct_28*>(Gods98::Mem_Alloc(sizeof(ScrollInfoSubStruct_28)));
	info->substruct28->image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	info->substruct28->point1.x = area->x;
	info->substruct28->point1.y = area->y;
	info->substruct28->point2.x = area->width + area->x;
	info->substruct28->point2.y = area->height + area->y;
	info->substruct28->field_10 = 0.0f;
	info->substruct28->field_14 = 0.0f;
	info->substruct28->intM1_1c = number - 1;
	info->substruct28->int_20 = startPos;
	/// NOTE: Vanilla leaves bool_24 uninitialised.
}

// <LegoRR.exe @004638a0>
/// Handles mouse interaction with the scroll buttons and slider. Returns true if the mouse is over one of them.
bool32 __cdecl LegoRR::ScrollInfo_HandleMouse(OUT sint32* outScrollIndex, uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftButtonLast)
{
	bool32 handled = false;

	/// NOTE: Vanilla only checks the first scroll info.
	for (uint32 i = 0; i < 1; i++) {
		ScrollInfoStruct_20* info = &g_ScrollInfos[i];

		if (!(info->flags & 0x4) || Panel_IsFullyClosed(info->panelType))
			continue;

		for (uint32 b = 0; b < 2; b++) {
			ScrollInfoSubStruct_1c* button = (b == 0 ? info->ptr1c_c : info->ptr1c_10);

			if (!handled && ScrollInfo_IsMouseOverButton(info, button, mouseX, mouseY)) {
				*outScrollIndex = i;

				if (leftButton) {
					if (s_ScrollInfo_HeldControl == 3) {
						if (!leftButtonLast) {
							s_ScrollInfo_HeldControl = b;
							button->flags = (button->flags & ~0x2) | 0x4;
						}
					}
					else if (b == s_ScrollInfo_HeldControl) {
						button->flags = (button->flags & ~0x2) | 0x4;
					}
				}
				else {
					if (s_ScrollInfo_HeldControl == 3) {
						button->flags = (button->flags & ~0x4) | 0x2;
					}
					else if (b == s_ScrollInfo_HeldControl) {
						ScrollInfoSubStruct_28* slider = info->substruct28;
						const uint32 pos = static_cast<uint32>(slider->int_20);
						if (b == 0) {
							if (pos < static_cast<uint32>(slider->intM1_1c)) {
								slider->int_20 = pos + 1;
							}
						}
						else {
							if (pos > 0) {
								slider->int_20 = pos - 1;
							}
						}
						info->substruct28->bool_24 = true;
						button->flags = (button->flags & ~0x4) | 0x2;
					}
				}
				handled = true;
			}
			else {
				button->flags &= ~0x6;
			}
		}

		if (!handled && ScrollInfo_IsMouseOverSlider(info, mouseX, mouseY)) {
			if (leftButton) {
				if (s_ScrollInfo_HeldControl == 2) {
					// Dragging the slider: snap to the nearest position under the mouse.
					const PanelData* panel = &panelGlobs.panelTable[info->panelType];
					// The result goes through a local and int_20 is written once after both branches, so VC5 merges the two RoundToLL calls (stock).
					sint32 newPos;
					if (info->flags & 0x8) {
						ScrollInfoSubStruct_28* slider = info->substruct28;
						newPos = (sint32)ScrollInfo_MathX_RoundToLL((((((real32)mouseY - panel->position.y) - info->pointOrSize.y) - slider->point1.y) / ((slider->point2.y - slider->point1.y) / (real32)(uint32)slider->intM1_1c)));
					}
					else {
						ScrollInfoSubStruct_28* slider = info->substruct28;
						newPos = (sint32)ScrollInfo_MathX_RoundToLL((((((real32)mouseX - panel->position.x) - info->pointOrSize.x) - slider->point1.x) / ((slider->point2.x - slider->point1.x) / (real32)(uint32)slider->intM1_1c)));
					}
					info->substruct28->int_20 = newPos;
					info->substruct28->bool_24 = true;
				}
			}
			else {
				if (s_ScrollInfo_HeldControl == 3) {
					s_ScrollInfo_HeldControl = 2;
				}
				s_ScrollInfo_BOOL_005023c0 = true;
			}
			// Shared tail for every slider hit (stock): the drag path no longer sets these itself.
			*outScrollIndex = i;
			handled = true;
		}
		else {
			s_ScrollInfo_BOOL_005023c0 = false;
		}

		// Recalculate the slider image offset from its position.
		ScrollInfoSubStruct_28* slider = info->substruct28;
		if (slider->bool_24) {
			// No maxPos local and no inner parentheses in the range: both are needed for stock's deferred fdivp and `test byte [edi+0x1c]`.
			if (info->flags & 0x8) {
				if (static_cast<uint32>(slider->intM1_1c) == 0) {
					slider->field_14 = 0.0f;
				}
				else {
					slider->field_14 = static_cast<real32>(static_cast<uint32>(slider->int_20)) * ((slider->point2.y - slider->point1.y - static_cast<real32>(slider->image->height)) / static_cast<real32>(static_cast<uint32>(slider->intM1_1c)));
				}
			}
			else {
				if (static_cast<uint32>(slider->intM1_1c) == 0) {
					/// NOTE: Vanilla uses point1.x - image width here, unlike the vertical case which uses 0.
					slider->field_10 = slider->point1.x - static_cast<real32>(slider->image->width);
				}
				else {
					slider->field_10 = static_cast<real32>(static_cast<uint32>(slider->int_20)) * ((slider->point2.x - slider->point1.x - static_cast<real32>(slider->image->width)) / static_cast<real32>(static_cast<uint32>(slider->intM1_1c)));
				}
			}
			info->substruct28->bool_24 = false;
		}
	}

	if (!leftButton && !s_ScrollInfo_BOOL_005023c0) {
		s_ScrollInfo_HeldControl = 3;
	}
	return handled;
}

// <LegoRR.exe @00463c00>
/// Tests if the mouse is inside a scroll button's area.
bool32 __cdecl LegoRR::ScrollInfo_IsMouseOverButton(ScrollInfoStruct_20* info, ScrollInfoSubStruct_1c* button, sint32 mouseX, sint32 mouseY)
{
	const PanelData* panel = &panelGlobs.panelTable[info->panelType];
	const real32 panelX = panel->position.x;
	const real32 panelY = panel->position.y;
	mouseX -= static_cast<sint32>(panelX + info->pointOrSize.x);
	mouseY -= static_cast<sint32>(panelY + info->pointOrSize.y);

	if (static_cast<real32>(mouseX) >= button->point1.x && static_cast<real32>(mouseY) < button->point2.y &&
		static_cast<real32>(mouseY) >= button->point1.y && static_cast<real32>(mouseX) < button->point2.x)
	{
		return true;
	}
	return false;
}

VC5_SYMPAD_Y(23, 900264);

// <LegoRR.exe @00463c90>
/// Tests if the mouse is inside the scroll slider's track area.
bool32 __cdecl LegoRR::ScrollInfo_IsMouseOverSlider(ScrollInfoStruct_20* info, sint32 mouseX, sint32 mouseY)
{
	const PanelData* panel = &panelGlobs.panelTable[info->panelType];
	mouseX -= static_cast<sint32>(panel->position.x + info->pointOrSize.x);
	mouseY -= static_cast<sint32>(panel->position.y + info->pointOrSize.y);

	if (static_cast<real32>(mouseX) >= info->substruct28->point1.x && static_cast<real32>(mouseY) < info->substruct28->point2.y &&
		static_cast<real32>(mouseY) >= info->substruct28->point1.y && static_cast<real32>(mouseX) < info->substruct28->point2.x)
	{
		return true;
	}
	return false;
}

// The fadd operand order in ScrollInfo_Update depends on VC5's symbol counter: 6 to 18 pad symbols
// here all give the same, closer code (10 chosen from inside that window).
VC5_SYMPAD_Y(10, 283);
// <LegoRR.exe @00463d20>
/// Draws the scroll info background, its highlighted/pressed buttons and the slider.
void __cdecl LegoRR::ScrollInfo_Update(bool32 index)
{

	ScrollInfoStruct_20* info = &g_ScrollInfos[index];
	ScrollInfoSubStruct_1c* button;
	ScrollInfoSubStruct_28* slider;
	PanelData* panel;
	Point2F origin, destPos;
	uint32 i;

	panel = &panelGlobs.panelTable[info->panelType];
	origin.x = info->pointOrSize.x + panel->position.x;
	origin.y = info->pointOrSize.y + panel->position.y;
	Gods98::Image_DisplayScaled(info->image, nullptr, &origin, nullptr);

	for (i = 0; i < 2; i++) {
		if (i == 0) button = info->ptr1c_c;
		else button = info->ptr1c_10;
		// Field-wise copy (not `destPos = origin`): with the struct copy VC5 keeps `slider` in eax, stock has esi.
		destPos.x = origin.x;
		destPos.y = origin.y;
		// Two statements per coordinate: VC5 loads a zero-displacement pointer operand AFTER a local in a single
		// `button->point1.x + origin.x` whatever the source order; assign-then-add keeps stock's `fld [eax]; fadd origin.x`.

		if ((button->flags & 0x2) && button->image1 != nullptr) {
			destPos.x = button->point1.x;
			destPos.x += origin.x;
			destPos.y = button->point1.y;
			destPos.y += origin.y;
			Gods98::Image_DisplayScaled(button->image1, nullptr, &destPos, nullptr);
		}
		else if ((button->flags & 0x4) && button->image2 != nullptr) {
			destPos.x = button->point1.x;
			destPos.x += origin.x;
			destPos.y = button->point1.y;
			destPos.y += origin.y;
			Gods98::Image_DisplayScaled(button->image2, nullptr, &destPos, nullptr);
		}
	}

	slider = info->substruct28;
	destPos.x = (slider->field_10 + origin.x) + slider->point1.x;
	destPos.y = (slider->point1.y + slider->field_14) + origin.y;
	Gods98::Image_DisplayScaled(slider->image, nullptr, &destPos, nullptr);

}

// <LegoRR.exe @00463e40>
/// Rounds to the nearest integer, with halves rounding up.
sint64 __cdecl LegoRR::ScrollInfo_MathX_RoundToLL(real32 x)
{
	const real64 value = static_cast<real64>(x);
	if (value - std::floor(value) < 0.5) {
		return static_cast<sint64>(std::floor(value));
	}
	return static_cast<sint64>(std::ceil(value));
}

// <LegoRR.exe @00463ea0>
/// Gets the slider's maximum and current positions.
void __cdecl LegoRR::ScrollInfo_GetSubStruct28_Fields1C_20(bool32 index, OUT sint32* field1c, OUT sint32* field20)
{
	*field1c = g_ScrollInfos[index].substruct28->intM1_1c;
	*field20 = g_ScrollInfos[index].substruct28->int_20;
}

// <LegoRR.exe: no separate copy>
/// Sets the slider's maximum and current positions and flags its image offset for recalculation.
void __cdecl LegoRR::ScrollInfo_SetSubStruct28_Fields1C_20(bool32 index, sint32 field1c, sint32 field20)
{
	g_ScrollInfos[index].substruct28->intM1_1c = field1c;
	g_ScrollInfos[index].substruct28->int_20 = field20;
	g_ScrollInfos[index].substruct28->bool_24 = true;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00552164>
__declspec(selectany) char unused_00552164[28] = { 0 };
}
