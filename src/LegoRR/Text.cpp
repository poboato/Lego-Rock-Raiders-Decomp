// TextMessages.cpp : 
//

#include "Text.h"
#include "../Gods98/TextWindow.h"
#include "Lego.h"
#include "SFX.h"
#include "Interface.h"
#include "Panels.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "../Gods98/Utils.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
 // <LegoRR.exe @00503190>
// <LegoRR.exe @00503190>
Text_Globs textGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

 // <LegoRR.exe @0046a7f0>
void __cdecl LegoRR::Text_Load(Gods98::TextWindow* textOnlyWindow, Gods98::TextWindow* textImageWindow, sint32 imageX, sint32 imageY, real32 pauseTime)
{
	// Stock 0x0046a7f0 stores the names before the parameters.
	// -FC, now just copy over the strings
	Text_RegisterName(Text_Walk);
	Text_RegisterName(Text_Drill);
	Text_RegisterName(Text_NoDrill);
	Text_RegisterName(Text_CantDrill);
	Text_RegisterName(Text_Reinforce);
	Text_RegisterName(Text_NoReinforce);
	Text_RegisterName(Text_CantReinforce);
	Text_RegisterName(Text_PickupCrystal);
	Text_RegisterName(Text_Encyclopedia);
	Text_RegisterName(Text_RadarHelp);
	Text_RegisterName(Text_BuildHelp);
	Text_RegisterName(Text_SelectionHelp);
	Text_RegisterName(Text_Drive);
	Text_RegisterName(Text_CantDrive);
	Text_RegisterName(Text_MakeTeleporter);
	Text_RegisterName(Text_CannotPlaceBuilding);
	Text_RegisterName(Text_CrystalOreDisabled);
	Text_RegisterName(Text_CrystalFound);
	Text_RegisterName(Text_CavernDiscovered);
	Text_RegisterName(Text_OreFound);
	Text_RegisterName(Text_AirSupplyLow);
	Text_RegisterName(Text_AirSupplyRunningOut);
	Text_RegisterName(Text_SpaceToContinue);
	Text_RegisterName(Text_GameCompleted);
	Text_RegisterName(Text_ManTrained);
	Text_RegisterName(Text_UnitUpgraded);

	// -FC, copy params to global object
	textGlobs.textOnlyWindow = textOnlyWindow;
	textGlobs.textImageWindow = textImageWindow;
	textGlobs.TextImagePosition.x = imageX;
	textGlobs.TextImagePosition.y = imageY;
	textGlobs.textCount = Text_Type_Count;
	textGlobs.currType = Text_Type_Count;

	// -FC, catch if pause time is 0 and reset back to 100
	if (0.0f == pauseTime) {
		textGlobs.TextPauseTime = 100.0f;
		return;
	}
	textGlobs.TextPauseTime = pauseTime;
}

// <LegoRR.exe @0046a950>
void __cdecl LegoRR::Text_Initialise(const char* filename, uint32 x, uint32 y, uint32 unused_int, const Area2F* msgRect, const Area2F* unused_rect, real32 msgPanelFloat20)
{
	textGlobs.msgYPos = y;
	textGlobs.MsgPanel_Rect1 = *msgRect;
	textGlobs.winLowPos = textGlobs.MsgPanel_Rect1.y + textGlobs.MsgPanel_Rect1.height -
		static_cast<real32>(textGlobs.textOnlyWindow->font->fontHeight);
	textGlobs.MsgPanel_Float20 = msgPanelFloat20;
	textGlobs.msgXPos = static_cast<real32>(x);
	Text_UpdatePositionAndSize();
}

// <LegoRR.exe @0046a9e0>
void __cdecl LegoRR::Text_UpdatePositionAndSize(void)
{
	textGlobs.winFontHeightOffs = textGlobs.msgYPos;
	// -FC, modify panel 1 then assign to panel 2
	Gods98::TextWindow_ChangePosition(textGlobs.textOnlyWindow, textGlobs.MsgPanel_Rect1.x, textGlobs.MsgPanel_Rect1.y);
	Gods98::TextWindow_ChangeSize(textGlobs.textOnlyWindow, textGlobs.MsgPanel_Rect1.width, textGlobs.MsgPanel_Rect1.height);
	textGlobs.MsgPanel_Rect2 = textGlobs.MsgPanel_Rect1;
	textGlobs.TextPanelFlags &= ~TEXT_GLOB_FLAG_NERPSMSG; // -FC, inverse of 1 should be 0xFFFFFFFE
}

// <LegoRR.exe @0046aa90>
void __cdecl LegoRR::Text_Clear(void)
{
	Text_UpdatePositionAndSize();
	textGlobs.currType = Text_Type_Count;
	textGlobs.jankCounter = 0;
	textGlobs.currText = nullptr;
	textGlobs.TextPanelFlags = TEXT_GLOB_FLAG_NONE;
	TextWindow_Clear(textGlobs.textOnlyWindow);
	TextWindow_Clear(textGlobs.textImageWindow);
}

// <LegoRR.exe @0046aad0>
bool32 __cdecl LegoRR::Text_GetTextType(const char* textName, OUT Text_Type* textType)
{
	for (unsigned int i = 0; i < Text_Type_Count; i++) {
		if (_stricmp(textGlobs.textName[i], textName) == 0) {
			*textType = (Text_Type)i;
			return TRUE;
		}
	}
	return FALSE;
}

// <LegoRR.exe @0046ab10>

void __cdecl LegoRR::Text_SetMessage(Text_Type textType, const char* textMessage)
{
	const char* src;
	char* dst;

	if (textGlobs.textMessages[textType] != nullptr) {
		Gods98::Mem_Free(textGlobs.textMessages[textType]);
	}
	textGlobs.textMessages[textType] = (char*)Gods98::Mem_Alloc(std::strlen(textMessage) + 1);
	dst = textGlobs.textMessages[textType];

	for (src = textMessage; *src != '\0'; dst++, src++) {
		if (*src == '_') {
			*dst = ' ';
		}
		else if ((*src == '\\') && (src[1] == 'n')) {
			*dst = '\n';
			src++;
		}
		else {
			*dst = *src;
		}
	}
	*dst = '\0';

	if (textGlobs.textImages[textType] != nullptr) {
		Gods98::Image_Remove(textGlobs.textImages[textType]);
		textGlobs.textImages[textType] = nullptr;
	}
}

// <LegoRR.exe @0046abb0>
void __cdecl LegoRR::Text_SetMessageWithImage(Text_Type textType, const char* message, const char* filename, const char* sfxName)
{
	Gods98::Image* image;

	// -FC, set text then copy over any nessary image as well
	Text_SetMessage(textType, message);
	std::sprintf(textGlobs.textImagesSFX[textType], "%s", sfxName);
	image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	textGlobs.textImages[textType] = image;
	if (image != nullptr) {
		Gods98::Image_SetupTrans(image, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
	}
}

// <LegoRR.exe @0046ac20>
void __cdecl LegoRR::Text_SetNERPsMessage(const char* text, uint32 unusedCounter)
{
	textGlobs.currText = text;
	// See Text_Update for description on jankCounter.
	if (unusedCounter == 0) {
		// Disable counter, otherwise the value is the number of ticks to countdown from.
		unusedCounter = 0x8000;
	}
	textGlobs.jankCounter = unusedCounter | 0x10000;
	NERPs_Level_NERPMessage_Parse(text, nullptr, TRUE);
	textGlobs.TextPanelFlags |= TEXT_GLOB_FLAG_NERPSMSG;
}

// <LegoRR.exe @0046ac60>

void __cdecl LegoRR::Text_DisplayMessage(Text_Type textType, bool32 changeTiming, bool32 setFlagFlashing)
{
	if (changeTiming) {
		textGlobs.currType = textType;
		textGlobs.flashTimer = textGlobs.TextPauseTime;
	} else {
		if (textGlobs.flashTimer <= 0.0f) {
			textGlobs.currType = textType;
		}
	}

	auto tutorialFlags = NERPFunc__GetTutorialFlags(nullptr);
	if (tutorialFlags == 0) {
		SFX_ID sfxId;
		if (SFX_GetType(textGlobs.textImagesSFX[textType], &sfxId)) {
			SFX_Random_SetAndPlayGlobalSample(sfxId, nullptr);
		}
	}

	if (textGlobs.currType == textType && setFlagFlashing) {
		textGlobs.TextPanelFlags |= TEXT_GLOB_FLAG_FLASHING;
		return;
	}

	textGlobs.TextPanelFlags &= ~TEXT_GLOB_FLAG_FLASHING;
}

// <LegoRR.exe @0046ad00>
void __cdecl LegoRR::Text_Update(real32 elapsedAbs)
{

	// Stock body: jank-counter branch first, fontHeight read directly from the window's font,
	// image/text panels drawn in separate tails.
	Text_Type locCurrType = textGlobs.currType;
	Gods98::Image* image = nullptr;
	bool32 isImageNull = true;
	Point2F locPoint;
	sint32 lowPoint;
	char strBuff[512];

	if (textGlobs.jankCounter != 0) {
		if (textGlobs.currText == nullptr) {
			textGlobs.jankCounter = 0;
		}
		else {
			NERPs_Level_NERPMessage_Parse(textGlobs.currText, strBuff, FALSE);
			Gods98::TextWindow_PrintFOverlay(textGlobs.textOnlyWindow, FALSE, strBuff);
			if (!(textGlobs.jankCounter & 0x8000)) textGlobs.jankCounter--;
		}
	}
	else {
		if (NERPsRuntime_IsMessagePermit() && textGlobs.currType != Text_Type_Count) {
			const char* format;
			Gods98::TextWindow* window;
			bool32 isFlashing;
			image = textGlobs.textImages[textGlobs.currType];
			format = textGlobs.textMessages[textGlobs.currType];
			if (image != nullptr) {
				locPoint.x = (real32)(uint32)textGlobs.TextImagePosition.x;
				locPoint.y = (real32)(uint32)textGlobs.TextImagePosition.y;
				window = textGlobs.textImageWindow;
				isImageNull = false;
			}
			else window = textGlobs.textOnlyWindow;
			if (format != nullptr) {
				isFlashing = true;
				if (textGlobs.TextPanelFlags & TEXT_GLOB_FLAG_FLASHING) isFlashing = Interface_GetFlashingState();
				if (isFlashing) Gods98::TextWindow_PrintFOverlay(window, TRUE, format);
			}
			if (textGlobs.flashTimer <= 0.0f) textGlobs.currType = Text_Type_Count;
			textGlobs.flashTimer -= elapsedAbs;
		}
	}

	if ((legoGlobs.flags1 & GAME1_FREEZEINTERFACE) && locCurrType != Text_SpaceToContinue) {
		Text_UpdatePositionAndSize();
		Panel_SetPosition(Panel_Messages, textGlobs.msgXPos, textGlobs.winFontHeightOffs);
		Panel_Draw(Panel_Messages, 0.0f);
		Panel_AirMeter_DrawJuice(Panel_Messages, legoGlobs.currLevel->oxygenLevel);
		Panel_AirMeter_DrawOxygenLow(Panel_Messages);
		return;
	}

	if (isImageNull) {
		Panel_SetPosition(Panel_Messages, textGlobs.msgXPos, textGlobs.winFontHeightOffs);
		Panel_Draw(Panel_Messages, 0.0f);
		Panel_AirMeter_DrawJuice(Panel_Messages, legoGlobs.currLevel->oxygenLevel);
		Panel_AirMeter_DrawOxygenLow(Panel_Messages);
		if (Gods98::TextWindow_Update(textGlobs.textOnlyWindow, 0, elapsedAbs, &lowPoint)) {
			real32 fontHeight = (real32)(uint32)textGlobs.textOnlyWindow->font->fontHeight;
			textGlobs.winFontHeightOffs -= fontHeight;
			textGlobs.MsgPanel_Rect2.y -= fontHeight;
			textGlobs.MsgPanel_Rect2.height += fontHeight;
			Gods98::TextWindow_ChangePosition(textGlobs.textOnlyWindow, (sint32)textGlobs.MsgPanel_Rect2.x, (sint32)textGlobs.MsgPanel_Rect2.y);
			Gods98::TextWindow_ChangeSize(textGlobs.textOnlyWindow, (uint32)textGlobs.MsgPanel_Rect2.width, (uint32)textGlobs.MsgPanel_Rect2.height);
			textGlobs.TextPanelFlags &= ~TEXT_GLOB_FLAG_NERPSMSG;
			return;
		}
		if (textGlobs.TextPanelFlags & TEXT_GLOB_FLAG_NERPSMSG) {
			if ((real32)lowPoint < textGlobs.winLowPos) {
				real32 fontHeight = (real32)(uint32)textGlobs.textOnlyWindow->font->fontHeight;
				textGlobs.winFontHeightOffs += fontHeight;
				textGlobs.MsgPanel_Rect2.y += fontHeight;
				textGlobs.MsgPanel_Rect2.height -= fontHeight;
				Gods98::TextWindow_ChangePosition(textGlobs.textOnlyWindow, (sint32)textGlobs.MsgPanel_Rect2.x, (sint32)textGlobs.MsgPanel_Rect2.y);
				Gods98::TextWindow_ChangeSize(textGlobs.textOnlyWindow, (uint32)textGlobs.MsgPanel_Rect2.width, (uint32)textGlobs.MsgPanel_Rect2.height);
				if (textGlobs.winFontHeightOffs >= (real32)textGlobs.msgYPos) {
					textGlobs.winFontHeightOffs = (real32)textGlobs.msgYPos;
					textGlobs.TextPanelFlags &= ~TEXT_GLOB_FLAG_NERPSMSG;
					textGlobs.MsgPanel_Rect2 = textGlobs.MsgPanel_Rect1;
					Gods98::TextWindow_ChangePosition(textGlobs.textOnlyWindow, (sint32)textGlobs.MsgPanel_Rect1.x, (sint32)textGlobs.MsgPanel_Rect1.y);
					Gods98::TextWindow_ChangeSize(textGlobs.textOnlyWindow, (uint32)textGlobs.MsgPanel_Rect2.width, (uint32)textGlobs.MsgPanel_Rect2.height);
				}
			}
			else textGlobs.TextPanelFlags &= ~TEXT_GLOB_FLAG_NERPSMSG;
		}
	}
	else {
		Text_UpdatePositionAndSize();
		Panel_SetPosition(Panel_Messages, textGlobs.msgXPos, textGlobs.winFontHeightOffs);
		Panel_Draw(Panel_Messages, 0.0f);
		Panel_AirMeter_DrawJuice(Panel_Messages, legoGlobs.currLevel->oxygenLevel);
		Panel_AirMeter_DrawOxygenLow(Panel_Messages);
		Gods98::TextWindow_Update(textGlobs.textImageWindow, 0, elapsedAbs, nullptr);
		Gods98::Image_DisplayScaled(image, nullptr, &locPoint, nullptr);
	}

}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @0050366c>
__declspec(selectany) char unused_0050366c[516] = { 0 };
}
