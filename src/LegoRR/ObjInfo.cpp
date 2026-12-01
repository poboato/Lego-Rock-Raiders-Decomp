// ObjInfo.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Images.h"
#include "../Gods98/Draw.h"

#include "DamageFont.h"
#include "LegoObject.h"

#include "ObjInfo.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define OBJINFO_PRERENDER_HEALTHBARS		true

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004ffe68>
__declspec(selectany) ObjInfo_Globs objinfoGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00459530>
/// Loads the health bar, hunger image and bubble image settings from the config.
void __cdecl LegoRR::ObjInfo_Initialise(const Gods98::Config* config, const char* gameName)
{
	ObjInfo_LoadHealthBar(config, gameName);
	ObjInfo_LoadHunger(config, gameName);
	ObjInfo_LoadBubble(config, gameName);
}

// <LegoRR.exe @00459560>
/// Loads the health bar position, size, border and colours, and enables health bar drawing.
bool32 __cdecl LegoRR::ObjInfo_LoadHealthBar(const Gods98::Config* config, const char* gameName)
{

	// Stock: nested ifs (one shared free-and-fail tail), highlight/shadow written as r + (r * 0.4f).
	char* stringParts[10];
	char* str;

	if ((str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "ObjInfo", "HealthBarPosition"))) != nullptr) {
		if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
			objinfoGlobs.HealthBarPosition.x = static_cast<real32>(std::atoi(stringParts[0]));
			objinfoGlobs.HealthBarPosition.y = static_cast<real32>(std::atoi(stringParts[1]));
			Gods98::Mem_Free(str);
			if ((str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "ObjInfo", "HealthBarWidthHeight"))) != nullptr) {
				if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
					objinfoGlobs.HealthBarWidthHeight.width  = static_cast<real32>(std::atoi(stringParts[0]));
					objinfoGlobs.HealthBarWidthHeight.height = static_cast<real32>(std::atoi(stringParts[1]));
					Gods98::Mem_Free(str);
					objinfoGlobs.HealthBarBorderSize = Config_GetIntValue(config, Config_ID(gameName, "ObjInfo", "HealthBarBorderSize"));
					if (Gods98::Config_GetRGBValue(config, Config_ID(gameName, "ObjInfo", "HealthBarBorderRGB"),
						&objinfoGlobs.HealthBarBorderRGB_r[0], &objinfoGlobs.HealthBarBorderRGB_g[0], &objinfoGlobs.HealthBarBorderRGB_b[0]))
					{
						objinfoGlobs.HealthBarBorderRGB_r[1] = objinfoGlobs.HealthBarBorderRGB_r[0] + (objinfoGlobs.HealthBarBorderRGB_r[0] * 0.4f);
						objinfoGlobs.HealthBarBorderRGB_g[1] = objinfoGlobs.HealthBarBorderRGB_g[0] + (objinfoGlobs.HealthBarBorderRGB_g[0] * 0.4f);
						objinfoGlobs.HealthBarBorderRGB_b[1] = objinfoGlobs.HealthBarBorderRGB_b[0] + (objinfoGlobs.HealthBarBorderRGB_b[0] * 0.4f);
						objinfoGlobs.HealthBarBorderRGB_r[2] = objinfoGlobs.HealthBarBorderRGB_r[0] - (objinfoGlobs.HealthBarBorderRGB_r[0] * 0.4f);
						objinfoGlobs.HealthBarBorderRGB_g[2] = objinfoGlobs.HealthBarBorderRGB_g[0] - (objinfoGlobs.HealthBarBorderRGB_g[0] * 0.4f);
						objinfoGlobs.HealthBarBorderRGB_b[2] = objinfoGlobs.HealthBarBorderRGB_b[0] - (objinfoGlobs.HealthBarBorderRGB_b[0] * 0.4f);

						for (uint32 i = 0; i < 3; i++) {
							if (objinfoGlobs.HealthBarBorderRGB_r[i] > 1.0f) objinfoGlobs.HealthBarBorderRGB_r[i] = 1.0f;
							if (objinfoGlobs.HealthBarBorderRGB_g[i] > 1.0f) objinfoGlobs.HealthBarBorderRGB_g[i] = 1.0f;
							if (objinfoGlobs.HealthBarBorderRGB_b[i] > 1.0f) objinfoGlobs.HealthBarBorderRGB_b[i] = 1.0f;
							if (objinfoGlobs.HealthBarBorderRGB_r[i] < 0.0f) objinfoGlobs.HealthBarBorderRGB_r[i] = 0.0f;
							if (objinfoGlobs.HealthBarBorderRGB_g[i] < 0.0f) objinfoGlobs.HealthBarBorderRGB_g[i] = 0.0f;
							if (objinfoGlobs.HealthBarBorderRGB_b[i] < 0.0f) objinfoGlobs.HealthBarBorderRGB_b[i] = 0.0f;
						}

						if (Gods98::Config_GetRGBValue(config, Config_ID(gameName, "ObjInfo", "HealthBarBackgroundRGB"),
							&objinfoGlobs.HealthBarBackgroundRGB.r, &objinfoGlobs.HealthBarBackgroundRGB.g, &objinfoGlobs.HealthBarBackgroundRGB.b))
						{
							if (Gods98::Config_GetRGBValue(config, Config_ID(gameName, "ObjInfo", "HealthBarRGB"),
								&objinfoGlobs.HealthBarRGB.r, &objinfoGlobs.HealthBarRGB.g, &objinfoGlobs.HealthBarRGB.b))
							{
								if (Config_GetBoolOrFalse(config, Config_ID(gameName, "ObjInfo", "HealthBarVertical"))) {
									objinfoGlobs.flags |= OBJINFO_GLOB_FLAG_HEALTHBAR_VERTICAL;
								}
								objinfoGlobs.flags |= OBJINFO_GLOB_FLAG_HEALTHBAR;
								return true;
							}
						}
					}
					return false;
				}
				else Gods98::Mem_Free(str);
			}
			return false;
		}
		else Gods98::Mem_Free(str);
	}
	return false;

}

// <LegoRR.exe @00459900>
/// Loads the hunger images and their position, and enables hunger image drawing.
bool32 __cdecl LegoRR::ObjInfo_LoadHunger(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[10];

	ObjInfo_LoadHungerImages(config, gameName);

	char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "ObjInfo", "HungerImagesPosition"));
	if (str != nullptr) {
		if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
			objinfoGlobs.HungerPosition.x = static_cast<real32>(std::atoi(stringParts[0]));
			objinfoGlobs.HungerPosition.y = static_cast<real32>(std::atoi(stringParts[1]));
			Gods98::Mem_Free(str);
			objinfoGlobs.flags |= OBJINFO_GLOB_FLAG_HUNGERIMAGES;
			return true;
		}
		Gods98::Mem_Free(str);
	}
	return false;
}

// <LegoRR.exe @004599c0>
/// Loads the HungerImage0..4 images with black transparency.
void __cdecl LegoRR::ObjInfo_LoadHungerImages(const Gods98::Config* config, const char* gameName)
{
	char buff[64];

	for (uint32 i = 0; i < OBJINFO_HUNGERIMAGECOUNT; i++) {
		std::sprintf(buff, "HungerImage%i", i);
		objinfoGlobs.HungerImages[i] = Gods98::Image_LoadBMPScaled(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "ObjInfo", "HungerImages", buff)), 0, 0);
		if (objinfoGlobs.HungerImages[i] != nullptr) {
			Gods98::Image_SetupTrans(objinfoGlobs.HungerImages[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
}

// <LegoRR.exe @00459a50>
/// Loads the bubble image position and enables bubble image drawing.
bool32 __cdecl LegoRR::ObjInfo_LoadBubble(const Gods98::Config* config, const char* gameName)
{
	char* stringParts[10];

	char* str = Gods98::Config_GetStringValue(config, Config_ID(gameName, "ObjInfo", "BubbleImagesPosition"));
	if (str != nullptr) {
		if (Gods98::Util_Tokenise(str, stringParts, ":") == 2) {
			objinfoGlobs.BubblePosition.x = static_cast<real32>(std::atoi(stringParts[0]));
			objinfoGlobs.BubblePosition.y = static_cast<real32>(std::atoi(stringParts[1]));
			Gods98::Mem_Free(str);
			objinfoGlobs.flags |= OBJINFO_GLOB_FLAG_BUBBLEIMAGES;
			return true;
		}
		Gods98::Mem_Free(str);
	}
	return false;
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @00459b00>

void __cdecl LegoRR::ObjInfo_DrawHealthBar(LegoObject* liveObj, sint32 screenX, sint32 screenY)
{
	uint32 lineCount = 0, i;
	Area2F rect;
	// Two [2][10] objects (one per end point) give the stock frame: ln1To, ln2To, ln1From, ln2From
	// from the bottom; four separate arrays put ln1From lowest. Same loop as ToolTip_DrawBox.
	Point2F fromList[2][10];
	Point2F toList[2][10];
	real32 health;
	real32 size; // one saved extent for both branches: stock keeps it in the lowest frame slot

	if ((objinfoGlobs.flags & OBJINFO_GLOB_FLAG_HEALTHBAR) && DamageText_CanShow(liveObj)) {
		// Position and WidthHeight are adjacent; stock copies them as one Area2F (the two
		// separate struct copies schedule the rect.y store before the first fadd).
		rect = *(Area2F*)&objinfoGlobs.HealthBarPosition;
		rect.x += (real32)screenX;
		rect.y += (real32)screenY;
		rect.width = objinfoGlobs.HealthBarWidthHeight.width + (real32)(objinfoGlobs.HealthBarBorderSize * 2);
		rect.height = objinfoGlobs.HealthBarWidthHeight.height + (real32)(objinfoGlobs.HealthBarBorderSize * 2);

		for (i = 0; i < objinfoGlobs.HealthBarBorderSize; i++) {
			toList[0][lineCount].y = ((rect.y + rect.height) - 2.0f) - (real32)i;
			fromList[0][lineCount].x = rect.x + (real32)i;
			fromList[0][lineCount].y = rect.y + (real32)i;
			toList[0][lineCount].x = fromList[0][lineCount].x;
			fromList[1][lineCount].x = rect.x + (real32)i;
			fromList[1][lineCount].y = ((rect.y + rect.height) - 1.0f) - (real32)i;
			toList[1][lineCount].x = ((rect.x + rect.width) - 2.0f) - (real32)i;
			toList[1][lineCount].y = ((rect.y + rect.height) - 1.0f) - (real32)i;
			lineCount++;

			fromList[0][lineCount].x = ((rect.x + rect.width) - 1.0f) - (real32)i;
			fromList[0][lineCount].y = rect.y + (real32)i;
			toList[0][lineCount].x = (rect.x + (real32)i) + 1.0f;
			fromList[1][lineCount].x = ((rect.x + rect.width) - 1.0f) - (real32)i;
			toList[0][lineCount].y = rect.y + (real32)i;
			fromList[1][lineCount].y = ((rect.y + rect.height) - 1.0f) - (real32)i;
			toList[1][lineCount].y = (rect.y + (real32)i) + 1.0f;
			toList[1][lineCount].x = fromList[1][lineCount].x;
			lineCount++;
		}

		health = liveObj->health;
		if (health < 0.0f) health = 0.0f;
		else if (health > 100.0f) health = 100.0f;

		if (objinfoGlobs.flags & OBJINFO_GLOB_FLAG_HEALTHBAR_VERTICAL) {
			size = rect.height;
			rect.height = (1.0f - (health * 0.01f)) * rect.height; // parentheses change VC5's schedule
			Gods98::Draw_RectListEx(&rect, 1, objinfoGlobs.HealthBarBackgroundRGB.r, objinfoGlobs.HealthBarBackgroundRGB.g, objinfoGlobs.HealthBarBackgroundRGB.b, Gods98::DrawEffect::None);
			rect.y += rect.height;
			rect.height = size - rect.height;
			Gods98::Draw_RectListEx(&rect, 1, objinfoGlobs.HealthBarRGB.r, objinfoGlobs.HealthBarRGB.g, objinfoGlobs.HealthBarRGB.b, Gods98::DrawEffect::None);
		}
		else {
			size = rect.width;
			rect.width = health * rect.width * 0.01f;
			Gods98::Draw_RectListEx(&rect, 1, objinfoGlobs.HealthBarRGB.r, objinfoGlobs.HealthBarRGB.g, objinfoGlobs.HealthBarRGB.b, Gods98::DrawEffect::None);
			rect.x += rect.width;
			rect.width = size - rect.width;
			Gods98::Draw_RectListEx(&rect, 1, objinfoGlobs.HealthBarBackgroundRGB.r, objinfoGlobs.HealthBarBackgroundRGB.g, objinfoGlobs.HealthBarBackgroundRGB.b, Gods98::DrawEffect::None);
		}
		Gods98::Draw_LineListEx(fromList[0], toList[0], lineCount, objinfoGlobs.HealthBarBorderRGB_r[1], objinfoGlobs.HealthBarBorderRGB_g[1], objinfoGlobs.HealthBarBorderRGB_b[1], Gods98::DrawEffect::None);
		Gods98::Draw_LineListEx(fromList[1], toList[1], lineCount, objinfoGlobs.HealthBarBorderRGB_r[2], objinfoGlobs.HealthBarBorderRGB_g[2], objinfoGlobs.HealthBarBorderRGB_b[2], Gods98::DrawEffect::None);
	}
}

// <LegoRR.exe @00459f50>

void __cdecl LegoRR::ObjInfo_DrawHungerImage(LegoObject* liveObj, sint32 screenX, sint32 screenY)
{
	if (objinfoGlobs.flags & OBJINFO_GLOB_FLAG_HUNGERIMAGES) {
		uint32 hungerIndex = static_cast<uint32>((liveObj->energy * 0.01f) * OBJINFO_HUNGERIMAGECOUNT);
		if (hungerIndex > OBJINFO_HUNGERIMAGECOUNT - 1) {
			hungerIndex = OBJINFO_HUNGERIMAGECOUNT - 1;
		}

		if (objinfoGlobs.HungerImages[hungerIndex] != nullptr) {
			Point2F destPos = objinfoGlobs.HungerPosition;
			destPos.x = static_cast<real32>(screenX) + destPos.x;
			destPos.y = static_cast<real32>(screenY) + destPos.y;
			Gods98::Image_DisplayScaled(objinfoGlobs.HungerImages[hungerIndex], nullptr, &destPos, nullptr);
		}
	}
}

// <LegoRR.exe @00459fd0>

void __cdecl LegoRR::ObjInfo_DrawBubbleImage(Gods98::Image* image, sint32 screenX, sint32 screenY)
{
	if (objinfoGlobs.flags & OBJINFO_GLOB_FLAG_BUBBLEIMAGES) {
		Point2F destPos = objinfoGlobs.BubblePosition;
		destPos.x = static_cast<real32>(screenX) + destPos.x;
		destPos.y = static_cast<real32>(screenY) + destPos.y;
		Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
	}
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004ffee0>
__declspec(selectany) char unused_004ffee0[512] = { 0 };
}
