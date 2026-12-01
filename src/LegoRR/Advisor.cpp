// Advisor.cpp : 
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Graphics.h"
#include "../Gods98/Main.h"
#include "../legacy.h"

#include "Lego.h"
#include "SFX.h"
#include "Panels.h"
#include "Text.h"
#include "Advisor.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004b2db0>
Advisor_Globs advisorGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00401000>
void __cdecl LegoRR::Advisor_Initialise(const char* gameName, LegoCamera* cameraMain, Gods98::Viewport* viewMain)
{
	Advisor_RegisterPositionName(Advisor_Objective);
	Advisor_RegisterPositionName(Advisor_ObjectiveAcheived);
	Advisor_RegisterPositionName(Advisor_ObjectiveFailed);
	Advisor_RegisterPositionName(Advisor_IconPoint_Normal);
	Advisor_RegisterPositionName(Advisor_IconPoint_BackButton);
	Advisor_RegisterPositionName(Advisor_IconPoint_TopButtons);
	Advisor_RegisterPositionName(Advisor_PanelPoint_RadarToggle);
	Advisor_RegisterPositionName(Advisor_PanelPoint_RadarTaggedObjectView);
	Advisor_RegisterPositionName(Advisor_PanelPoint_RadarZoomIn);
	Advisor_RegisterPositionName(Advisor_PanelPoint_RadarZoomOut);
	Advisor_RegisterPositionName(Advisor_PanelPoint_RadarMapView);
	Advisor_RegisterPositionName(Advisor_PanelPoint_InfoDockGoto);
	Advisor_RegisterPositionName(Advisor_PanelPoint_InfoDockClose);
	Advisor_RegisterPositionName(Advisor_PanelPoint_TopPanelInfo);
	Advisor_RegisterPositionName(Advisor_PanelPoint_TopPanelOptions);
	Advisor_RegisterPositionName(Advisor_PanelPoint_TopPanelPriorities);
	Advisor_RegisterPositionName(Advisor_PanelPoint_TopPanelCallToArms);
	Advisor_RegisterPositionName(Advisor_PanelPoint_TopPanelGoBack);
	Advisor_RegisterPositionName(Advisor_PanelPoint_ControlZoomIn);
	Advisor_RegisterPositionName(Advisor_PanelPoint_ControlZoomOut);
	Advisor_RegisterPositionName(Advisor_TalkInGame);

	Advisor_RegisterAnimName(Advisor_Anim_PointToMap);
	Advisor_RegisterAnimName(Advisor_Anim_Point_N);
	Advisor_RegisterAnimName(Advisor_Anim_Point_NE);
	Advisor_RegisterAnimName(Advisor_Anim_Point_E);
	Advisor_RegisterAnimName(Advisor_Anim_Point_SE);
	Advisor_RegisterAnimName(Advisor_Anim_Point_S);
	Advisor_RegisterAnimName(Advisor_Anim_Point_SW);
	Advisor_RegisterAnimName(Advisor_Anim_Point_W);
	Advisor_RegisterAnimName(Advisor_Anim_Point_NW);
	Advisor_RegisterAnimName(Advisor_Anim_Point_Up);
	Advisor_RegisterAnimName(Advisor_Anim_Talk_Top);

	advisorGlobs.cameraCont = cameraMain->contCam;
	advisorGlobs.viewMain = viewMain;

	advisorGlobs.lightCont = Gods98::Container_MakeLight(cameraMain->contCam, Gods98::Container_Light::Directional, 1.0f, 1.0f, 1.0f);
	Gods98::Container_SetOrientation(advisorGlobs.lightCont, cameraMain->contCam, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f);
	Gods98::Container_Hide(advisorGlobs.lightCont, true);

	advisorGlobs.flags = ADVISOR_GLOB_FLAG_NONE;
}

// <LegoRR.exe @004011c0>
void __cdecl LegoRR::Advisor_Stop(void)
{
	Advisor_Anim animType = advisorGlobs.positions[advisorGlobs.currType].animType;
	Gods98::Container* animCont = advisorGlobs.anims[animType].cont;

	if (animCont != nullptr) {
		Gods98::Container_Hide(animCont, true);
	}
	
	advisorGlobs.flags &= ~ADVISOR_GLOB_FLAG_ANIMATING;
	Gods98::Container_Hide(advisorGlobs.lightCont, true);
}

// <LegoRR.exe @00401210>
void __cdecl LegoRR::Advisor_InitViewport(real32 param_unused)
{
	// It seems there used to be more functionality here, but it's been gutted.

	volatile real32 frontClip;
	Gods98::Viewport_GetBackClip(advisorGlobs.viewMain);
	frontClip = Gods98::Viewport_GetFrontClip(advisorGlobs.viewMain);

	advisorGlobs.viewZ = 0.96f;
}

/// USAGE: <advisorType>  <animFileName>,<loopStart(seconds)>,<loopEnd(seconds)>
/// NOTE: last two parameters can be set to any value if the anim is not made to loop e.g. 0,0
///
/// EXONE: Advisor_Anim_Point_Up  Mini-Figures\Captain\NEW_Captain_Point_CALL_T_ARMS,1.04,4.0
/// EXTWO: Advisor_Anim_Talk_Top  Mini-Figures\Captain\NEW_Captain_Point_QTalk,1.04,2.4
// <LegoRR.exe @00401270>

void __cdecl LegoRR::Advisor_LoadAnims(const Gods98::Config* config, const char* gameName)
{
	char reduceName[64];
	char* parts[5];

	for (uint32 i = 0; i < Advisor_Anim_Count; i++) {
		char* value = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "Advisor", advisorGlobs.animName[i])));

		if (value == nullptr) {
			if (!Gods98::Graphics_IsReduceAnimation()) {
				std::sprintf(reduceName, "!%s", advisorGlobs.animName[i]);
				value = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "Advisor", advisorGlobs.animName[i])));
			}
		}

		if (value != nullptr) {
			Gods98::Util_Tokenise(value, parts, ",");

			advisorGlobs.anims[i].cont = Gods98::Container_Load(advisorGlobs.cameraCont, parts[0], CONTAINER_LWSSTRING, true);
			if (advisorGlobs.anims[i].cont != nullptr) {
				Gods98::Container_SetOrientation(advisorGlobs.anims[i].cont, advisorGlobs.cameraCont, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
				Gods98::Container_Hide(advisorGlobs.anims[i].cont, true);
			}
			advisorGlobs.anims[i].loopStartTime = (real32)std::atof(parts[1]) * 25.0f;
			advisorGlobs.anims[i].loopEndTime   = (real32)std::atof(parts[2]) * 25.0f;
		}
	}
}

// <LegoRR.exe @004013e0>
bool32 __cdecl LegoRR::Advisor_GetAdvisorType(const char* advisorName, OUT Advisor_Type* advisorType)
{
	for (uint32 i = 0; i < Advisor_Type_Count; i++) {
		if (::_stricmp(advisorGlobs.positionName[i], advisorName) == 0) {
			*advisorType = (Advisor_Type)i;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004014c0>
bool32 __cdecl LegoRR::Advisor_GetAnimType(const char* animName, OUT Advisor_Anim* animType)
{
	for (uint32 i = 0; i < Advisor_Anim_Count; i++) {
		if (::_stricmp(advisorGlobs.animName[i], animName) == 0) {
			*animType = (Advisor_Anim)i;
			return true;
		}
	}
	return false;
}

/// USAGE: <positionType>  <animName>,<textName|NULL>,<sfxName|SFX_NULL>,<x(float)>,<y(float)>,<panelName|NULL>
///
/// EXONE: Advisor_IconPoint_TopButtons    Advisor_Anim_Point_NE,NULL,SFX_NULL,-25,25,NULL
/// EXTWO: Advisor_PanelPoint_RadarToggle  Advisor_Anim_Point_N,NULL,SFX_NULL,220,65,Panel_Radar
// <LegoRR.exe @00401530>

void __cdecl LegoRR::Advisor_LoadPositions(const Gods98::Config* config, const char* gameName, sint32 screenWidth, sint32 screenHeight)
{
	char arrayName[128];
	char* parts[10];
	Advisor_Type advisorType;
	SFX_ID sfxID;
	Point2F pos;
	Advisor_Anim animType;
	Text_Type textType;
	Panel_Type panelType;

	std::sprintf(arrayName, "AdvisorPositions%ix%i", screenWidth, screenHeight);
	const char* arrayID = Config_ID(gameName, arrayName);
	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, arrayID); prop != nullptr; prop = Gods98::Config_GetNextItem(prop)) {

		textType  = Text_Type_Count;  // treated as "NULL"
		panelType = Panel_Type_Count; // treated as "NULL"

		if (Advisor_GetAdvisorType(Gods98::Config_GetItemName(prop), &advisorType)) {
#ifdef LEGORR_MOD_STRCPY_FIX
			char* value = Gods98::Util_StrCpy(Gods98::Config_GetDataString(prop));
#else
			char* value = const_cast<char*>(Gods98::Config_GetDataString(prop));
#endif

			Gods98::Util_Tokenise(value, parts, ",");

			if (Advisor_GetAnimType(parts[0], &animType)) {
				if (::_stricmp("NULL", parts[1]) == 0 || Text_GetTextType(parts[1], &textType)) {
					if (SFX_GetType(parts[2], &sfxID)) {

						pos.x = (real32)std::atof(parts[3]);
						pos.y = (real32)std::atof(parts[4]);

						if (::_stricmp("NULL", parts[5]) == 0 || Panel_GetPanelType(parts[5], &panelType)) {
							Advisor_AddPosition(advisorType, animType, textType, sfxID, panelType, pos.x, pos.y);
						}
					}
				}
			}

#ifdef LEGORR_MOD_STRCPY_FIX
			Gods98::Mem_Free(value);
#endif
		}
	}
}

// <LegoRR.exe @004017b0>
void __cdecl LegoRR::Advisor_AddPosition(Advisor_Type advisorType, Advisor_Anim animType, Text_Type textType, SFX_ID sfxID, Panel_Type panelType, real32 x, real32 y)
{
	advisorGlobs.positions[advisorType].flags = ADVISOR_FLAG_USED;
	advisorGlobs.positions[advisorType].animType = animType;
	advisorGlobs.positions[advisorType].textType = textType;
	advisorGlobs.positions[advisorType].sfxID = sfxID;
	advisorGlobs.positions[advisorType].x = x;
	advisorGlobs.positions[advisorType].y = y;
	advisorGlobs.positions[advisorType].origX = x;
	advisorGlobs.positions[advisorType].origY = y;
	advisorGlobs.positions[advisorType].panelType = panelType;

	if (panelType == Panel_Type_Count) { // NULL panel
		advisorGlobs.positions[advisorType].flags |= ADVISOR_FLAG_NOPANEL;
	}

	if (textType != Text_Type_Count) { // non-NULL text
		advisorGlobs.positions[advisorType].flags |= ADVISOR_FLAG_HASTEXT;
	}
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Advisor_SetParameters(Advisor_Type advisorType, Panel_Type panelType, real32 x, real32 y)
{
	advisorGlobs.positions[advisorType].x = x;
	advisorGlobs.positions[advisorType].y = y;
	advisorGlobs.positions[advisorType].panelType = panelType;

	if (panelType == Panel_Type_Count) // NULL panel
		advisorGlobs.positions[advisorType].flags |= ADVISOR_FLAG_NOPANEL;
	else
		advisorGlobs.positions[advisorType].flags &= ~ADVISOR_FLAG_NOPANEL;
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Advisor_GetOrigPos(Advisor_Type advisorType, OUT real32* origX, OUT real32* origY)
{
	*origX = advisorGlobs.positions[advisorType].origX;
	*origY = advisorGlobs.positions[advisorType].origY;
}

// <LegoRR.exe @004018c0>
bool32 __cdecl LegoRR::Advisor_Start(Advisor_Type advisorType, bool32 loop)
{
	if (advisorGlobs.positions[advisorType].flags & ADVISOR_FLAG_USED) {

		if (Lego_GetViewMode() != ViewMode_FP && !(advisorGlobs.flags & ADVISOR_GLOB_FLAG_ANIMATING)) {
			advisorGlobs.currType = advisorType;
			Advisor_PlaySFX(advisorType);

			advisorGlobs.flags |= ADVISOR_GLOB_FLAG_ANIMATING;
			if (loop) advisorGlobs.flags |= ADVISOR_GLOB_FLAG_LOOPING;
			else      advisorGlobs.flags &= ~ADVISOR_GLOB_FLAG_LOOPING;
				
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00401930>
void __cdecl LegoRR::Advisor_PlaySFX(Advisor_Type advisorType)
{
	const Advisor_Anim animType = advisorGlobs.positions[advisorType].animType;
	Gods98::Container* animCont = advisorGlobs.anims[animType].cont;
	if (animCont != nullptr) {
		Gods98::Container_Hide(animCont, false);
		Gods98::Container_SetAnimationTime(animCont, 0.0f);

		SFX_Random_PlaySoundNormal(advisorGlobs.positions[advisorType].sfxID, false);
		SFX_AddToQueue(SFX_CaptainSlide, Gods98::SoundMode::Once);
	}
}

// Called by Main_GameUpdate
// <LegoRR.exe @00401990>
void __cdecl LegoRR::Advisor_Update(real32 elapsed)
{
	const Advisor_Type advisorType = advisorGlobs.currType;
	const Advisor_Anim animType = advisorGlobs.positions[advisorType].animType;
	Gods98::Container* animCont = advisorGlobs.anims[animType].cont;

	if (animCont != nullptr) {
		if ((advisorGlobs.flags & ADVISOR_GLOB_FLAG_ANIMATING) && Lego_GetViewMode() != ViewMode_FP) {

			if (advisorGlobs.positions[advisorType].flags & ADVISOR_FLAG_HASTEXT) {
				Text_DisplayMessage(advisorGlobs.positions[advisorType].textType, true, false);
			}

			Gods98::Container_Hide(animCont, false);
			Gods98::Container_Hide(advisorGlobs.lightCont, false);
			Gods98::Container_Light_SetEnableContainer(advisorGlobs.lightCont, animCont);

			Advisor_ViewportTransform(advisorType);

			if (Advisor_MoveAnimation(advisorGlobs.positions[advisorType].animType, elapsed)) {
				return; // Still animating, no cleanup.
			}

			// Animation has ended.

			advisorGlobs.flags &= ~ADVISOR_GLOB_FLAG_ANIMATING;
		}
		Gods98::Container_Hide(animCont, true);
	}
	Gods98::Container_Hide(advisorGlobs.lightCont, true);
}

// <LegoRR.exe @00401a70>
bool32 __cdecl LegoRR::Advisor_MoveAnimation(Advisor_Anim animType, real32 elapsed)
{
	Gods98::Container* animCont = advisorGlobs.anims[animType].cont;
	real32 overrun = Gods98::Container_MoveAnimation(animCont, elapsed);

	if (advisorGlobs.flags & ADVISOR_GLOB_FLAG_LOOPING) {
		if (overrun > 0.0f) {
			Gods98::Container_SetAnimationTime(animCont, (advisorGlobs.anims[animType].loopStartTime + overrun));
		}
		else {
			real32 time = Gods98::Container_GetAnimationTime(animCont);
			if (time >= advisorGlobs.anims[animType].loopEndTime) {
				overrun = (time - advisorGlobs.anims[animType].loopEndTime);
				Gods98::Container_SetAnimationTime(animCont, (advisorGlobs.anims[animType].loopStartTime + overrun));
			}
		}
	}
	else if (overrun > 0.0f) {
		return false;
	}
	return true;
}

// <LegoRR.exe @00401b20>
void __cdecl LegoRR::Advisor_End(void)
{
	advisorGlobs.flags &= ~ADVISOR_GLOB_FLAG_LOOPING;
}

// Called by Advisor_Update
// <LegoRR.exe @00401b30>
void __cdecl LegoRR::Advisor_ViewportTransform(Advisor_Type advisorType)
{
	Gods98::Container* cont = advisorGlobs.anims[advisorGlobs.positions[advisorType].animType].cont;

	float px, py;

	if (advisorGlobs.positions[advisorType].flags & ADVISOR_FLAG_NOPANEL) {
		px = 0.0f;
		py = 0.0f;
	} else {
		Panel_GetPosition(advisorGlobs.positions[advisorType].panelType, &px, &py);
	}

	Vector4F transform4d;
	Vector3F vector;
	transform4d.x = advisorGlobs.positions[advisorType].x + px;
	transform4d.y = advisorGlobs.positions[advisorType].y + py;
	transform4d.z = advisorGlobs.viewZ;
	transform4d.w = 1.0f;
	Gods98::Viewport_InverseTransform(advisorGlobs.viewMain, &vector, &transform4d);
	Gods98::Container_SetPosition(cont, nullptr, vector.x, vector.y, vector.z);
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Advisor_IsAnimating(void)
{
	return (advisorGlobs.flags & ADVISOR_GLOB_FLAG_ANIMATING);
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004b31c0>
__declspec(selectany) char unused_004b31c0[8] = { 0 };
}
