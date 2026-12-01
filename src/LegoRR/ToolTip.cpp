// ToolTip.cpp : 
//

#include "../Gods98/Files.h"
#include "../Gods98/Draw.h"

#include "SFX.h"
#include "Lego.h"

#include "ToolTip.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define TOOLTIP_PRERENDER_BOXES		true

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @0054bf20>
__declspec(selectany) ToolTip_Globs toolTipGlobs = { 0 };
}


static Gods98::Image* _toolTipImageCache = nullptr;
static Size2I _toolTipImageCacheSize = { 0, 0 };
static ColourRGBF _toolTipImageCacheRc = { 0.0f };
static ColourRGBF _toolTipImageCacheLn1 = { 0.0f };
static ColourRGBF _toolTipImageCacheLn2 = { 0.0f };
static ColourRGBF _toolTipImageCacheTrans = { 0.0f };
static uint32 _toolTipImageCacheThickness = 0;
// We can't cache half-trans drawing.
//static bool _toolTipImageCacheHalfTrans = false;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0046b1d0>
void __cdecl LegoRR::ToolTip_Initialise(Gods98::Font* font, uint32 borderThickness, uint32 paddingThickness, real32 delaySeconds, uint32 appWidth, uint32 appHeight, sint32 offsetY, real32 red, real32 green, real32 blue)
{

	// Stock body: no up-front memset or ToolTip_Null name; colours as c + (c * 0.4f) with
	// per-channel clamps; only the toolTips array is cleared at the end.
	ToolTip_RegisterName(ToolTip_RadarBlock);
	ToolTip_RegisterName(ToolTip_UnitSelect);
	ToolTip_RegisterName(ToolTip_Construction);
	ToolTip_RegisterName(ToolTip_InterfaceMenu);
	ToolTip_RegisterName(ToolTip_InterfaceMenuBackButton);
	ToolTip_RegisterName(ToolTip_MapBlock);
	ToolTip_RegisterName(ToolTip_Priority);
	ToolTip_RegisterName(ToolTip_InfoMenuContinue);
	ToolTip_RegisterName(ToolTip_InfoMenuDisableFuture);
	ToolTip_RegisterName(ToolTip_RadarToggle);
	ToolTip_RegisterName(ToolTip_RadarObjectView);
	ToolTip_RegisterName(ToolTip_RadarZoomIn);
	ToolTip_RegisterName(ToolTip_RadarZoomOut);
	ToolTip_RegisterName(ToolTip_RadarMapView);
	ToolTip_RegisterName(ToolTip_InfoDockGoto);
	ToolTip_RegisterName(ToolTip_InfoDockClose);
	ToolTip_RegisterName(ToolTip_TopPanelCallToArms);
	ToolTip_RegisterName(ToolTip_TopPanelInfo);
	ToolTip_RegisterName(ToolTip_TopPanelOptions);
	ToolTip_RegisterName(ToolTip_TopPanelPriorities);
	ToolTip_RegisterName(ToolTip_PriorityDisable);
	ToolTip_RegisterName(ToolTip_PriorityUpOne);
	ToolTip_RegisterName(ToolTip_PriorityReset);
	ToolTip_RegisterName(ToolTip_CamControlZoomIn);
	ToolTip_RegisterName(ToolTip_CamControlZoomOut);
	ToolTip_RegisterName(ToolTip_CamControlCycle);
	ToolTip_RegisterName(ToolTip_CamControlRotate);
	ToolTip_RegisterName(ToolTip_SideBar_Ore);
	ToolTip_RegisterName(ToolTip_SideBar_Crystals);
	ToolTip_RegisterName(ToolTip_Close);
	ToolTip_RegisterName(ToolTip_PreviousMessage);
	ToolTip_RegisterName(ToolTip_NextMessage);
	ToolTip_RegisterName(ToolTip_More);
	ToolTip_RegisterName(ToolTip_Back);
	ToolTip_RegisterName(ToolTip_CamControlCycleMinifigures);
	ToolTip_RegisterName(ToolTip_Reward_Save);
	ToolTip_RegisterName(ToolTip_Reward_Advance);
	ToolTip_RegisterName(ToolTip_FrontEnd_Back);

	toolTipGlobs.font = font;
	toolTipGlobs.fontHeight = Gods98::Font_GetHeight(font);
	toolTipGlobs.borderThickness  = borderThickness;
	toolTipGlobs.paddingThickness = paddingThickness;
	toolTipGlobs.hoverTime = delaySeconds * 25.0f;
	toolTipGlobs.appWidth  = appWidth;
	toolTipGlobs.appHeight = appHeight;
	toolTipGlobs.offsetY   = offsetY;

	toolTipGlobs.rgbFloats[0][0] = red;
	toolTipGlobs.rgbFloats[1][0] = green;
	toolTipGlobs.rgbFloats[2][0] = blue;
	toolTipGlobs.rgbFloats[0][1] = red   + (red   * 0.4f);
	toolTipGlobs.rgbFloats[1][1] = green + (green * 0.4f);
	toolTipGlobs.rgbFloats[2][1] = blue  + (blue  * 0.4f);
	toolTipGlobs.rgbFloats[0][2] = red   - (red   * 0.4f);
	toolTipGlobs.rgbFloats[1][2] = green - (green * 0.4f);
	toolTipGlobs.rgbFloats[2][2] = blue  - (blue  * 0.4f);

	for (uint32 i = 0; i < 3; i++) {
		if (toolTipGlobs.rgbFloats[0][i] > 1.0f) toolTipGlobs.rgbFloats[0][i] = 1.0f;
		if (toolTipGlobs.rgbFloats[1][i] > 1.0f) toolTipGlobs.rgbFloats[1][i] = 1.0f;
		if (toolTipGlobs.rgbFloats[2][i] > 1.0f) toolTipGlobs.rgbFloats[2][i] = 1.0f;
		if (toolTipGlobs.rgbFloats[0][i] < 0.0f) toolTipGlobs.rgbFloats[0][i] = 0.0f;
		if (toolTipGlobs.rgbFloats[1][i] < 0.0f) toolTipGlobs.rgbFloats[1][i] = 0.0f;
		if (toolTipGlobs.rgbFloats[2][i] < 0.0f) toolTipGlobs.rgbFloats[2][i] = 0.0f;
	}

	std::memset(toolTipGlobs.toolTips, 0, sizeof(toolTipGlobs.toolTips));

}

// <LegoRR.exe @0046b4d0>

bool32 __cdecl LegoRR::ToolTip_GetType(const char* toolTipName, OUT ToolTip_Type* toolTipType)
{
	for (unsigned int i = 1; i < ToolTip_Type_Count; i++) {
		if (_stricmp(toolTipName, toolTipGlobs.toolTipName[i]) == 0) {
			*toolTipType = (ToolTip_Type)i;
			return TRUE;
		}
	}
	return FALSE;
}

// <LegoRR.exe @0046b520>

void __cdecl LegoRR::ToolTip_SetContent(ToolTip_Type toolTipType, const char* msg, ...)
{
	char filename [260];
	char buff [512];
	ToolTipFlags ttflags;
	ToolTip* tip = &toolTipGlobs.toolTips[toolTipType];
	
	std::vsprintf(buff, msg, (char*)(&msg + 1));
	if (buff[0] == '@') {
		int i = 1;
		while (buff[i] != '\0') {
			filename[i - 1] = buff[i];
			i++;
		}
		filename[i - 1] = '\0';
		tip->image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
		tip->flags = tip->flags | TOOLTIP_FLAG_IMAGECONTENT;
	}
	else {
		char* dst = tip->textBuffer;
		const char* src = buff;
		while (*src != '\0') {
			char c = *src;
			if (c == '\\' && src[1] == 'n') {
				*dst = '\n';
				src++;
			}
			else if (c == '_') {
				*dst = ' ';
			}
			else {
				*dst = c;
			}
			dst++;
			src++;
		}
		*dst = '\0';
		Gods98::noinline(Font_GetStringInfo)(toolTipGlobs.font, &tip->textWidth,
			&tip->textLineCount, tip->textBuffer);
		tip->flags = tip->flags & ~TOOLTIP_FLAG_IMAGECONTENT;
	}
	ttflags = tip->flags;
	tip->iconCount = 0;
	tip->iconsHeight = 0;
	tip->iconsY = 0;
	tip->iconsWidth = 0;
	tip->iconsX = 0;
	tip->flags = ttflags | (TOOLTIP_FLAG_ENABLED2|TOOLTIP_FLAG_ENABLED1);
}

// <LegoRR.exe @0046b660>
void __cdecl LegoRR::ToolTip_AddIcon(ToolTip_Type toolTipType, OPTIONAL Gods98::Image* image)
{
	ToolTip* toolTip = &toolTipGlobs.toolTips[toolTipType];

	if (image != nullptr) {
		if ((sint32)Gods98::Image_GetHeight(image) > toolTip->iconsY) {
			toolTip->iconsHeight -= toolTip->iconsY;
			toolTip->iconsY = Gods98::Image_GetHeight(image);
			toolTip->iconsHeight += toolTip->iconsY;
		}
		toolTip->iconsX += Gods98::Image_GetWidth(image);
		if (toolTip->iconsX > toolTip->iconsWidth) {
			toolTip->iconsWidth = toolTip->iconsX;
		}
	}
	else {
		toolTip->iconsY = 0;
		toolTip->iconsX = 0;
	}

	toolTip->iconList[toolTip->iconCount] = image;
	toolTip->iconCount++;
}

// <LegoRR.exe @0046b700>
void __cdecl LegoRR::ToolTip_SetSFX(ToolTip_Type toolTipType, SFX_ID sfxType)
{
	ToolTip* toolTip = &toolTipGlobs.toolTips[toolTipType];
	toolTip->sfxType = sfxType;
	toolTip->flags |= (TOOLTIP_FLAG_ENABLED1|TOOLTIP_FLAG_ENABLED2);
}

// <LegoRR.exe @0046b730>
void __cdecl LegoRR::ToolTip_SetRightAlign(ToolTip_Type toolTipType, bool32 on)
{
	ToolTip* toolTip = &toolTipGlobs.toolTips[toolTipType];
	if (on)
		toolTip->flags |= TOOLTIP_FLAG_RIGHTALIGN;
	else
		toolTip->flags &= ~TOOLTIP_FLAG_RIGHTALIGN;
}

// <LegoRR.exe @0046b770>
void __cdecl LegoRR::ToolTip_Activate(ToolTip_Type toolTipType)
{
	ToolTip* toolTip = &toolTipGlobs.toolTips[toolTipType];
	toolTip->flags = toolTip->flags | TOOLTIP_FLAG_ACTIVE;
}

// <LegoRR.exe @0046b7a0>
void __cdecl LegoRR::ToolTip_ShowInstant(ToolTip_Type toolTipType)
{
	// Complete timer so the tooltip will show immediately (if activated).
	toolTipGlobs.toolTips[toolTipType].timer = toolTipGlobs.hoverTime;
}

// <LegoRR.exe @0046b7c0>

void __cdecl LegoRR::ToolTip_Update(sint32 mouseX, sint32 mouseY, real32 elapsedAbs)
{
	static bool32 s_ToolTip_sfxStopped = true;

	bool32 hasShowing = false;
	bool32 hasActive  = false;

	for (uint32 i = 1; i < ToolTip_Type_Count; i++) {
		ToolTip* toolTip = &toolTipGlobs.toolTips[i];

		if (!(toolTip->flags & (TOOLTIP_FLAG_ENABLED1|TOOLTIP_FLAG_ENABLED2)))
			continue;

		if (!(toolTip->flags & TOOLTIP_FLAG_ACTIVE) || hasActive

			) {
			toolTip->timer = 0.0f;
		}
		else {
			if (toolTip->timer < toolTipGlobs.hoverTime || hasShowing) {
				s_ToolTip_sfxStopped = true;
			}
			else {
				if (toolTip->sfxType != SFX_NULL && s_ToolTip_sfxStopped && (legoGlobs.flags2 & GAME2_DISABLETOOLTIPSOUND) == GAME2_NONE) {
					s_ToolTip_sfxStopped = !SFX_Random_SetAndPlayGlobalSample(toolTip->sfxType, nullptr);
				}

				if (

					toolTip->textBuffer != '\0'

					) {
					ToolTip_Draw(toolTip, mouseX, mouseY);
				}

				hasShowing = true;
			}
			hasActive = true;
			toolTip->timer += elapsedAbs;
		}

		toolTip->flags &= ~TOOLTIP_FLAG_ACTIVE;
	}
}

// For some weird reason, Area2F is passed BY VALUE here.
// The only reason this was even determined was due to the weird compiler behavior when calling this function.
// <LegoRR.exe @0046b8b0>
void __cdecl LegoRR::ToolTip_DrawBox(Area2F valueRect, real32 rcRed, real32 rcGreen, real32 rcBlue, real32 ln1Red, real32 ln1Green, real32 ln1Blue, real32 ln2Red, real32 ln2Green, real32 ln2Blue, bool32 halfTrans)
{

	// Stock body: no prerender cache; outline end points written per border pixel with
	// literal -1/-2 offsets (VC5 hoists the four invariant sums), and halfTrans only affects the fill.
	// The stock frame (ln1To, ln2To, ln1From, ln2From from the bottom) needs two [2][10] objects,
	// one per end point; four separate arrays put ln1From lowest. Statement order is the stock schedule.
	Point2F fromList[2][10];
	Point2F toList[2][10];
	uint32 lineCount = 0, i;

	for (i = 0; i < toolTipGlobs.borderThickness; i++) {
		toList[0][lineCount].y = ((valueRect.y + valueRect.height) - 2.0f) - i;
		fromList[0][lineCount].x = valueRect.x + i;
		fromList[0][lineCount].y = valueRect.y + i;
		toList[0][lineCount].x = fromList[0][lineCount].x;
		fromList[1][lineCount].x = valueRect.x + i;
		fromList[1][lineCount].y = ((valueRect.y + valueRect.height) - 1.0f) - i;
		toList[1][lineCount].x = ((valueRect.x + valueRect.width) - 2.0f) - i;
		toList[1][lineCount].y = ((valueRect.y + valueRect.height) - 1.0f) - i;
		lineCount++;
		fromList[0][lineCount].x = ((valueRect.x + valueRect.width) - 1.0f) - i;
		fromList[0][lineCount].y = valueRect.y + i;
		toList[0][lineCount].x = (valueRect.x + i) + 1.0f;
		fromList[1][lineCount].x = ((valueRect.x + valueRect.width) - 1.0f) - i;
		toList[0][lineCount].y = valueRect.y + i;
		fromList[1][lineCount].y = ((valueRect.y + valueRect.height) - 1.0f) - i;
		toList[1][lineCount].y = (valueRect.y + i) + 1.0f;
		toList[1][lineCount].x = fromList[1][lineCount].x;
		lineCount++;
	}

	if (halfTrans) {
		Gods98::Draw_RectListEx(&valueRect, 1, rcRed, rcGreen, rcBlue, Gods98::DrawEffect::HalfTrans);
		Gods98::Draw_LineListEx(fromList[0], toList[0], lineCount, ln1Red, ln1Green, ln1Blue, Gods98::DrawEffect::None);
		Gods98::Draw_LineListEx(fromList[1], toList[1], lineCount, ln2Red, ln2Green, ln2Blue, Gods98::DrawEffect::None);
	}
	else {
		Gods98::Draw_RectListEx(&valueRect, 1, rcRed, rcGreen, rcBlue, Gods98::DrawEffect::None);
		Gods98::Draw_LineListEx(fromList[0], toList[0], lineCount, ln1Red, ln1Green, ln1Blue, Gods98::DrawEffect::None);
		Gods98::Draw_LineListEx(fromList[1], toList[1], lineCount, ln2Red, ln2Green, ln2Blue, Gods98::DrawEffect::None);
	}

}

// <LegoRR.exe @0046bc30>
void __cdecl LegoRR::ToolTip_Draw(ToolTip* toolTip, sint32 mouseX, sint32 mouseY)
{

	// Stock body: unsigned coordinates, float positioning, and the three box colours copied into
	// local ColourRGBF structs that DrawBox receives by value (same stack layout as its nine floats).
	typedef void (__cdecl* DrawBoxFn)(Area2F, ColourRGBF, ColourRGBF, ColourRGBF, bool32);
	ColourRGBF rc, ln1, ln2;
	Area2F area;
	Point2F pos;
	uint32 width, height;

	rc.r = toolTipGlobs.rgbFloats[0][0];
	rc.g = toolTipGlobs.rgbFloats[1][0];
	rc.b = toolTipGlobs.rgbFloats[2][0];
	ln1.r = toolTipGlobs.rgbFloats[0][1];
	ln1.g = toolTipGlobs.rgbFloats[1][1];
	ln1.b = toolTipGlobs.rgbFloats[2][1];
	ln2.r = toolTipGlobs.rgbFloats[0][2];
	ln2.g = toolTipGlobs.rgbFloats[1][2];
	ln2.b = toolTipGlobs.rgbFloats[2][2];

	width = (toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness) * 2;
	height = width;
	if (toolTip->flags & TOOLTIP_FLAG_IMAGECONTENT) {
		width += toolTip->image->width;
		height += toolTip->image->height;
	}
	else {
		width += (toolTip->textWidth > (uint32)toolTip->iconsWidth) ? toolTip->textWidth : (uint32)toolTip->iconsWidth;
		height += (toolTip->textLineCount * toolTipGlobs.fontHeight) + toolTip->iconsHeight;
	}

	if (toolTip->flags & TOOLTIP_FLAG_RIGHTALIGN) {
		// stock subtracts a -32.0f constant (cursor width)
		if ((real32)(uint32)mouseX - -32.0f > (real32)toolTipGlobs.appWidth) area.x = (real32)(toolTipGlobs.appWidth - width);
		else area.x = ((real32)(uint32)mouseX - -32.0f) - (real32)width;
	}
	else {
		if ((uint32)mouseX + width > toolTipGlobs.appWidth) area.x = (real32)(toolTipGlobs.appWidth - width);
		else area.x = (real32)(uint32)mouseX;
	}

	area.y = (real32)((uint32)mouseY + toolTipGlobs.offsetY);
	if (area.y + (real32)height > (real32)toolTipGlobs.appHeight) area.y = (real32)((uint32)mouseY - height) - 1.0f;
	area.width = (real32)width;
	area.height = (real32)height;

	((DrawBoxFn)ToolTip_DrawBox)(area, rc, ln1, ln2, false);

	if (toolTip->flags & TOOLTIP_FLAG_IMAGECONTENT) {
		pos.x = area.x + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness;
		pos.y = area.y + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness;
		Gods98::Image_DisplayScaled(toolTip->image, nullptr, &pos, nullptr);
	}
	else {
		uint32 xOffset, yOffset, rowHeight;
		yOffset = toolTip->textLineCount * toolTipGlobs.fontHeight;
		xOffset = 0;
		rowHeight = 0;
		Gods98::Font_PrintF(toolTipGlobs.font, (sint32)(area.x + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness),
			(sint32)(area.y + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness), "%s", toolTip->textBuffer);
		for (uint32 i = 0; i < toolTip->iconCount; i++) {
			if (toolTip->iconList[i] != nullptr) {
				pos.x = area.x + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness;
				pos.y = area.y + toolTipGlobs.borderThickness + toolTipGlobs.paddingThickness;
				pos.x += xOffset;
				pos.y += yOffset;
				Gods98::Image_DisplayScaled(toolTip->iconList[i], nullptr, &pos, nullptr);
				// Through the inline getters, as in ToolTip_AddIcon: with direct field access VC5 swaps the
				// registers of the icon pointer and its height.
				if (Gods98::Image_GetHeight(toolTip->iconList[i]) > (sint32)rowHeight) rowHeight = Gods98::Image_GetHeight(toolTip->iconList[i]);
				xOffset += Gods98::Image_GetWidth(toolTip->iconList[i]);
			}
			else {
				yOffset += rowHeight;
				rowHeight = 0;
				xOffset = 0;
			}
		}
	}

}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00549514>
__declspec(selectany) char unused_00549514[12] = { 0 };
// <LegoRR.exe @0054bf0c>
__declspec(selectany) char unused_0054bf0c[20] = { 0 };
}
