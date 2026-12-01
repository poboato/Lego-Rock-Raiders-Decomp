// Bubbles.cpp : 
//

#include "../Gods98/Draw.h"
#include "../Gods98/Graphics.h"

#include "AITask.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Lego.h"
#include "ObjInfo.h"

#include "Bubble.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define BUBBLE_SHOWPOWEROFF_LOOPDURATION	(STANDARD_FRAMERATE * 1.0f)         // Toggle flash every half a second.
#define BUBBLE_SHOWPOWEROFF_SHOWDURATION	(BUBBLE_SHOWPOWEROFF_LOOPDURATION * 0.5f) // Show flash every other half a second.

#define BUBBLE_SHOWBUBBLE_DURATION			(STANDARD_FRAMERATE * 0.5f)         // Half a second (12.5f)

#define BUBBLE_SHOWCALLTOARMS_DURATION		(STANDARD_FRAMERATE * 60 * 60 * 25) // 25 HOURS (2250000.0f).

#define BUBBLE_SHOWHEALTHBAR_DURATION		(STANDARD_FRAMERATE * 1.5f)         // 1.5 seconds (37.5f)

#pragma endregion
/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00557860>
__declspec(selectany) Bubble_Globs bubbleGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004070b0>

void __cdecl LegoRR::Bubble_Initialise(void)
{
	Bubble_RegisterName(Bubble_CantDo);
	Bubble_RegisterName(Bubble_Idle);
	Bubble_RegisterName(Bubble_CollectCrystal);
	Bubble_RegisterName(Bubble_CollectOre);
	Bubble_RegisterName(Bubble_CollectStud);
	Bubble_RegisterName(Bubble_CollectDynamite);
	Bubble_RegisterName(Bubble_CollectElecFence);
	Bubble_RegisterName(Bubble_CollectBarrier);
	Bubble_RegisterName(Bubble_CollectDrill);
	Bubble_RegisterName(Bubble_CollectSpade);
	Bubble_RegisterName(Bubble_CollectHammer);
	Bubble_RegisterName(Bubble_CollectSpanner);
	Bubble_RegisterName(Bubble_CollectLaser);
	Bubble_RegisterName(Bubble_CollectPusher);
	Bubble_RegisterName(Bubble_CollectFreezer);
	Bubble_RegisterName(Bubble_CollectBirdScarer);
	Bubble_RegisterName(Bubble_CarryCrystal);
	Bubble_RegisterName(Bubble_CarryOre);
	Bubble_RegisterName(Bubble_CarryStud);
	Bubble_RegisterName(Bubble_CarryDynamite);
	Bubble_RegisterName(Bubble_CarryBarrier);
	Bubble_RegisterName(Bubble_CarryElecFence);
	Bubble_RegisterName(Bubble_Goto);
	Bubble_RegisterName(Bubble_Dynamite);
	Bubble_RegisterName(Bubble_Reinforce);
	Bubble_RegisterName(Bubble_Drill);
	Bubble_RegisterName(Bubble_Repair);
	Bubble_RegisterName(Bubble_Dig);
	Bubble_RegisterName(Bubble_Flee);
	Bubble_RegisterName(Bubble_PowerOff);
	Bubble_RegisterName(Bubble_CallToArms);
	Bubble_RegisterName(Bubble_ElecFence);
	Bubble_RegisterName(Bubble_Eat);
	Bubble_RegisterName(Bubble_Drive);
	Bubble_RegisterName(Bubble_Upgrade);
	Bubble_RegisterName(Bubble_BuildPath);
	Bubble_RegisterName(Bubble_Train);
	Bubble_RegisterName(Bubble_Recharge);
	Bubble_RegisterName(Bubble_Request);
}

// <LegoRR.exe @00407240>

void __cdecl LegoRR::Bubble_LoadBubbles(const Gods98::Config* config)
{
	const Gods98::Config* arrayFirst = Gods98::Config_FindArray(config, Lego_ID("Bubbles"));

	for (const Gods98::Config* item = arrayFirst; item != nullptr; item = Gods98::Config_GetNextItem(item)) {

		const char* bubbleName = Gods98::Config_GetItemName(item);

		bool32 noReduce = true;
		if (bubbleName && std::strlen(bubbleName) > 0 && bubbleName[0] == '!') {
			if (!Gods98::Graphics_IsReduceImages()) {
				bubbleName += 1; // Skip past '!' character.
			}
			else {
				noReduce = false;
			}
		}

		if (noReduce) {
			const Bubble_Type bubbleType = Bubble_GetBubbleType(bubbleName);
			bubbleGlobs.bubbleImage[bubbleType] = Gods98::Image_LoadBMP(Gods98::Config_GetDataString(item));
			if (bubbleGlobs.bubbleImage[bubbleType] != nullptr) {
				Gods98::Image_SetupTrans(bubbleGlobs.bubbleImage[bubbleType], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
	}
}

// <LegoRR.exe @00407300>
LegoRR::Bubble_Type __cdecl LegoRR::Bubble_GetBubbleType(const char* bubbleName)
{
	int r;
	for (int i = 0; i < Bubble_Type_Count; i++) {
		r = ::_stricmp(bubbleGlobs.bubbleName[i], bubbleName);
		if (r == 0)
			return static_cast<Bubble_Type>(i);
	}
	return static_cast<Bubble_Type>(r);
}

// <LegoRR.exe @00407340>
void __cdecl LegoRR::Bubble_ToggleObjectUIsAlwaysVisible(void)
{
	bubbleGlobs.alwaysVisible = !bubbleGlobs.alwaysVisible;
}

// <LegoRR.exe @00407360>
bool32 __cdecl LegoRR::Bubble_GetObjectUIsAlwaysVisible(void)
{
	return bubbleGlobs.alwaysVisible;
}

// <LegoRR.exe @00407370>
void __cdecl LegoRR::Bubble_ResetObjectBubbleImage(LegoObject* liveObj)
{
	if (bubbleGlobs.alwaysVisible) {
		liveObj->bubbleTimer = 0.0f;
		Bubble_EvaluateObjectBubbleImage(liveObj, &liveObj->bubbleImage);
	}
}

// Remove references from the bubble tables that match the specified object.
// <LegoRR.exe @004073a0>
void __cdecl LegoRR::Bubble_RemoveObjectReferences(LegoObject* deadObj)
{

	Bubble* bubble;

	bubble = bubbleGlobs.healthBarList;
	do {
		if (deadObj == bubble->object) {
			bubble->object = nullptr;
		}
		bubble++;
	} while (bubble < bubbleGlobs.bubbleList);

	bubble = bubbleGlobs.bubbleList;
	do {
		if (deadObj == bubble->object) {
			bubble->object = nullptr;
		}
		bubble++;
	} while (bubble < bubbleGlobs.powerOffList);

	bubble = bubbleGlobs.powerOffList;
	do {
		if (deadObj == bubble->object) {
			bubble->object = nullptr;
		}
		bubble++;
	} while (bubble < bubbleGlobs.callToArmsList);

	bubble = bubbleGlobs.callToArmsList;
	do {
		if (deadObj == bubble->object) {
			bubble->object = nullptr;
		}
		bubble++;
	} while (bubble < bubbleGlobs.callToArmsList + BUBBLE_MAXSHOWCALLTOARMS);

}

// Does not set timer, as Power-Off is a state that Bubble automatically handles removing.
// Only allows Building object types.
// <LegoRR.exe @00407410>
void __cdecl LegoRR::Bubble_ShowPowerOff(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_Building) {
		uint32 i;
		for (i = 0; i < BUBBLE_MAXSHOWPOWEROFFS; i++) {
			if (liveObj == bubbleGlobs.powerOffList[i].object) break;
		}
		if (i == BUBBLE_MAXSHOWPOWEROFFS) {
			for (Bubble* bubble = bubbleGlobs.powerOffList; bubble < bubbleGlobs.powerOffList + BUBBLE_MAXSHOWPOWEROFFS; bubble++) {
				if (bubble->object == nullptr) {
					bubble->object = liveObj;
					break;
				}
			}
		}
	}
}

// Sets timer to 0.5 seconds. That's pretty low...
// Only allows MiniFigure object types.
// <LegoRR.exe @00407450>
void __cdecl LegoRR::Bubble_ShowBubble(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		uint32 i;
		Bubble* bubble = 0;
		for (i = 0; i < BUBBLE_MAXSHOWBUBBLES; i++) {
			bubble = &bubbleGlobs.bubbleList[i];
			if (liveObj == bubble->object) break;
		}
		if (i == BUBBLE_MAXSHOWBUBBLES) {
			for (i = 0; i < BUBBLE_MAXSHOWBUBBLES; i++) {
				bubble = &bubbleGlobs.bubbleList[i];
				if (bubble->object == nullptr) {
					bubble->object = liveObj;
					break;
				}
			}
			if (i == BUBBLE_MAXSHOWBUBBLES) {
				return;
			}
		}
		bubble->remainingTimer = BUBBLE_SHOWBUBBLE_DURATION;
	}
}

// Only allows MiniFigure object types.
// Sets timer 25 hours, but the timer is never decremented for Call to Arms, so it doesn't matter.
// <LegoRR.exe @004074b0>
void __cdecl LegoRR::Bubble_ShowCallToArms(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_MiniFigure) {
		uint32 i;
		Bubble* bubble = 0;
		for (i = 0; i < BUBBLE_MAXSHOWCALLTOARMS; i++) {
			bubble = &bubbleGlobs.callToArmsList[i];
			if (liveObj == bubble->object) break;
		}
		if (i == BUBBLE_MAXSHOWCALLTOARMS) {
			for (i = 0; i < BUBBLE_MAXSHOWCALLTOARMS; i++) {
				bubble = &bubbleGlobs.callToArmsList[i];
				if (bubble->object == nullptr) {
					bubble->object = liveObj;
					break;
				}
			}
			if (i == BUBBLE_MAXSHOWCALLTOARMS) {
				return;
			}
		}
		bubble->remainingTimer = BUBBLE_SHOWCALLTOARMS_DURATION;
	}
}

// Only allows MiniFigure object types.
// Setting timer to 0.0f or lower will stop this object from showing Call to Arms.
// <LegoRR.exe @00407510>
void __cdecl LegoRR::Bubble_SetCallToArmsTimer(LegoObject* liveObj, real32 timer)
{
	if (liveObj->type != LegoObject_MiniFigure)
		return; // Only allowed for Mini-Figures.

	/// OLD CODE: "Bubble_SetAllCallToArmsTimers"
	//for (uint32 i = 0; i < BUBBLE_MAXSHOWCALLTOARMS; i++) {
	//	if (bubbleGlobs.callToArmsList[i].object != nullptr) {
	//		bubbleGlobs.callToArmsList[i].remainingTimer = 0.0f;
	//	}
	//}

	/// FIX APPLY: Change this function to how it was supposed to work.
	///            The way it behaves makes no sense based on the arguments, and this is still called for all alive units.
	for (uint32 i = 0; i < BUBBLE_MAXSHOWCALLTOARMS; i++) {

		if (bubbleGlobs.callToArmsList[i].object) {

			bubbleGlobs.callToArmsList[i].remainingTimer = timer;
			/// SANITY: Don't break, for the sake of sanity in-case the object managed to worm its way into the list twice.
			//break;
		}
	}
}

// Sets timer to 1.5 seconds.
// Only allows objects with stats flag STATS3_SHOWHEALTHBAR.
// <LegoRR.exe @00407540>
void __cdecl LegoRR::Bubble_ShowHealthBar(LegoObject* liveObj)
{
	const StatsFlags3 sflags3 = StatsObject_GetStatsFlags3(liveObj);
	if ((sflags3 & STATS3_SHOWHEALTHBAR) != STATS3_NONE) {
		uint32 i;
		Bubble* bubble;
		for (i = 0; i < BUBBLE_MAXSHOWHEALTHBARS; i++) {
			bubble = &bubbleGlobs.healthBarList[i];
			if (liveObj == bubble->object) break;
		}
		if (i == BUBBLE_MAXSHOWHEALTHBARS) {
			for (i = 0; i < BUBBLE_MAXSHOWHEALTHBARS; i++) {
				bubble = &bubbleGlobs.healthBarList[i];
				if (bubble->object == nullptr) {
					bubble->object = liveObj;
					break;
				}
			}
			if (i == BUBBLE_MAXSHOWHEALTHBARS) {
				return;
			}
		}
		bubble->remainingTimer = BUBBLE_SHOWHEALTHBAR_DURATION;
	}
}

// <LegoRR.exe @004075a0>

void __cdecl LegoRR::Bubble_DrawAllObjInfos(real32 elapsedAbs)
{
	bool32 __cdecl noinline(Lego_IsFirstPersonView)(void);
	Bubble* bubble;
	LegoObject* liveObj;
	static real32 s_Bubble_PowerOffFlashTimer; // the original kept the flash timer as a function-local static

	if (bubbleGlobs.alwaysVisible && !noinline(Lego_IsFirstPersonView)()) {
		LegoObject_RunThroughListsSkipUpgradeParts(Bubble_Callback_DrawObjInfo, &elapsedAbs);
	}

	for (bubble = bubbleGlobs.healthBarList; bubble < bubbleGlobs.bubbleList; bubble++) {
		if (liveObj = bubble->object) {
			if ((liveObj->type != LegoObject_MiniFigure || !bubbleGlobs.alwaysVisible) &&
				!noinline(Lego_IsFirstPersonView)() && !(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGDOWN|LIVEOBJ1_TELEPORTINGUP)))
			{
				Point2F screenPt;
				Vector3F wPos;
				Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &wPos);
				wPos.z -= StatsObject_GetCollHeight(liveObj);
				Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, &screenPt, &wPos);
				ObjInfo_DrawHealthBar(liveObj, (sint32)screenPt.x, (sint32)screenPt.y);
			}
			bubble->remainingTimer -= elapsedAbs;
			if (bubble->remainingTimer < 0.0f) bubble->object = nullptr;
		}
	}

	if (!noinline(Lego_IsFirstPersonView)()) {
		if (s_Bubble_PowerOffFlashTimer < BUBBLE_SHOWPOWEROFF_SHOWDURATION) {
			for (bubble = bubbleGlobs.powerOffList; bubble < bubbleGlobs.callToArmsList; bubble++) {
				if (liveObj = bubble->object) {
					if (liveObj->flags3 & LIVEOBJ3_HASPOWER) {
						bubble->object = nullptr;
					}
					else {
						Gods98::Image* image = bubbleGlobs.bubbleImage[Bubble_PowerOff];
						Point2F screenPt;
						Vector3F wPos;
						Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &wPos);
						wPos.z -= StatsObject_GetCollHeight(liveObj);
						Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, &screenPt, &wPos);
						screenPt.y -= (real32)(sint32)image->height;
						screenPt.x -= (real32)(sint32)image->width * 0.5f;
						Gods98::Image_DisplayScaled(image, nullptr, &screenPt, nullptr);
					}
				}
			}
		}
		else if (s_Bubble_PowerOffFlashTimer >= BUBBLE_SHOWPOWEROFF_LOOPDURATION) {
			s_Bubble_PowerOffFlashTimer -= BUBBLE_SHOWPOWEROFF_LOOPDURATION;
		}
		s_Bubble_PowerOffFlashTimer += elapsedAbs;
	}

	for (bubble = bubbleGlobs.bubbleList; bubble < bubbleGlobs.powerOffList; bubble++) {
		if (liveObj = bubble->object) {
			if ((liveObj->type != LegoObject_MiniFigure || !bubbleGlobs.alwaysVisible) &&
				!(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGDOWN|LIVEOBJ1_TELEPORTINGUP)) &&
				!noinline(Lego_IsFirstPersonView)())
			{
				Gods98::Image* image = nullptr;
				Point2F screenPt;
				Bubble_UpdateAndGetBubbleImage(liveObj, elapsedAbs, &image, &screenPt);
				if (image != nullptr && image != bubbleGlobs.bubbleImage[Bubble_Idle]) {
					ObjInfo_DrawBubbleImage(image, (sint32)screenPt.x, (sint32)screenPt.y);
				}
			}
			bubble->remainingTimer -= elapsedAbs;
			if (bubble->remainingTimer < 0.0f) bubble->object = nullptr;
		}
	}

	for (bubble = bubbleGlobs.callToArmsList; bubble < bubbleGlobs.callToArmsList + BUBBLE_MAXSHOWCALLTOARMS; bubble++) {
		if (liveObj = bubble->object) {
			if (!bubbleGlobs.alwaysVisible &&
				!(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGDOWN|LIVEOBJ1_TELEPORTINGUP)) &&
				!noinline(Lego_IsFirstPersonView)())
			{
				Gods98::Image* image = nullptr;
				Point2F screenPt;
				Bubble_UpdateAndGetBubbleImage(liveObj, elapsedAbs, &image, &screenPt);
				if (image != nullptr) {
					ObjInfo_DrawBubbleImage(image, (sint32)screenPt.x, (sint32)screenPt.y);
				}
			}
			if (bubble->remainingTimer <= 0.0f) bubble->object = nullptr;
		}
	}
}

// <LegoRR.exe @004078c0>
void __cdecl LegoRR::Bubble_UpdateAndGetBubbleImage(LegoObject* liveObj, real32 elapsedAbs, OUT Gods98::Image** bubbleImage, OUT Point2F* screenPt)
{
	Vector3F wPos;

	Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &wPos);
	wPos.z -= StatsObject_GetCollHeight(liveObj);

	Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, screenPt, &wPos);

	liveObj->bubbleTimer -= elapsedAbs;
	if (liveObj->bubbleTimer > 0.0f) {
		*bubbleImage = liveObj->bubbleImage;
	}
	else {
		Bubble_EvaluateObjectBubbleImage(liveObj, bubbleImage);
	}

	if (*bubbleImage == nullptr) {
		*bubbleImage = bubbleGlobs.bubbleImage[1];
	}
}

// DATA: real32* elapsedAbs
// <LegoRR.exe @00407960>
bool32 __cdecl LegoRR::Bubble_Callback_DrawObjInfo(LegoObject* liveObj, void* pElapsedAbs)
{
	real32 elapsedAbs[2];
	Gods98::Image* image;

	elapsedAbs[0] = *static_cast<real32*>(pElapsedAbs);

	if (liveObj->type == LegoObject_MiniFigure && !(liveObj->flags1 & (LIVEOBJ1_TELEPORTINGDOWN|LIVEOBJ1_TELEPORTINGUP))) {
		pElapsedAbs = nullptr;
		Bubble_UpdateAndGetBubbleImage(liveObj, elapsedAbs[0], (Gods98::Image**)&pElapsedAbs, (Point2F*)elapsedAbs);

		sint32 y = static_cast<sint32>(elapsedAbs[1]);
		ObjInfo_DrawHealthBar(liveObj, static_cast<sint32>(elapsedAbs[0]), y);

		y = static_cast<sint32>(elapsedAbs[1]);
		ObjInfo_DrawHungerImage(liveObj, static_cast<sint32>(elapsedAbs[0]), y);

		image = (Gods98::Image*)pElapsedAbs;
		if (image != nullptr) {
			y = static_cast<sint32>(elapsedAbs[1]);
			ObjInfo_DrawBubbleImage(image, static_cast<sint32>(elapsedAbs[0]), y);
		}
	}
	return false;
}

// <LegoRR.exe @00407a10>

void __cdecl LegoRR::Bubble_EvaluateObjectBubbleImage(LegoObject* liveObj, OUT Gods98::Image** bubbleImage)
{
	AITask* aiTask = liveObj->aiTask;

	if ((liveObj->flags4 & LIVEOBJ4_CALLTOARMS) != 0) {
		*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CallToArms];
		return;
	}
	if ((liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY) != 0) {
		*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Flee];
		return;
	}
	if ((liveObj->flags1 & LIVEOBJ1_CANTDO) != 0) {
		*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CantDo];
		return;
	}
	if (aiTask != nullptr) {
		while (aiTask->taskType == AITask_Type_AnimationWait && aiTask->next != nullptr) {
			aiTask = aiTask->next;
		}

		switch (aiTask->taskType) {
		case AITask_Type_Deposit:
		{
			LegoObject* carriedObj = liveObj->carriedObjects[0];
			if (carriedObj != nullptr) {
				LegoObject_Type objType = carriedObj->type;
				if (objType == LegoObject_PowerCrystal) {
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryCrystal];
					return;
				}
				if (objType == LegoObject_Ore) {
					if (carriedObj->id == 0) {
						*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryOre];
						return;
					}
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryStud];
					return;
				}
				if (objType == LegoObject_Dynamite) {
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryDynamite];
					return;
				}
				if (objType == LegoObject_Barrier) {
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryBarrier];
					return;
				}
				if (objType == LegoObject_ElectricFence) {
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CarryElecFence];
					return;
				}
			}
			break;
		}
		case AITask_Type_Dig:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Drill];
			return;
		case AITask_Type_Repair:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Repair];
			return;
		case AITask_Type_Clear:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Dig];
			return;
		case AITask_Type_Goto:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Goto];
			return;
		case AITask_Type_Collect:
		{
			LegoObject_Type objType = aiTask->targetObject->type;
			if (objType == LegoObject_PowerCrystal) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectCrystal];
				return;
			}
			if (objType == LegoObject_Ore) {
				if (aiTask->targetObject->id == 0) {
					*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectOre];
					return;
				}
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectStud];
				return;
			}
			if (objType == LegoObject_Dynamite) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectDynamite];
				return;
			}
			if (objType == LegoObject_Barrier) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectBarrier];
				return;
			}
			if (objType == LegoObject_ElectricFence) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectElecFence];
				return;
			}
			break;
		}
		case AITask_Type_Dynamite:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Dynamite];
			return;
		case AITask_Type_GetTool:
		{
			LegoObject_ToolType toolType = aiTask->toolType;
			if (toolType == LegoObject_ToolType_Drill) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectDrill];
				return;
			}
			if (toolType == LegoObject_ToolType_Spade) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectSpade];
				return;
			}
			if (toolType == LegoObject_ToolType_Hammer) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectHammer];
				return;
			}
			if (toolType == LegoObject_ToolType_Spanner) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectSpanner];
				return;
			}
			if (toolType == LegoObject_ToolType_Laser) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectLaser];
				return;
			}
			if (toolType == LegoObject_ToolType_PusherGun) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectPusher];
				return;
			}
			if (toolType == LegoObject_ToolType_FreezerGun) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectFreezer];
				return;
			}
			if (toolType == LegoObject_ToolType_BirdScarer) {
				*bubbleImage = bubbleGlobs.bubbleImage[Bubble_CollectBirdScarer];
				return;
			}
			break;
		}
		case AITask_Type_Reinforce:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Reinforce];
			return;
		case AITask_Type_ElecFence:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_ElecFence];
			return;
		case AITask_Type_Eat:
		case AITask_Type_GotoEat:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Eat];
			return;
		case AITask_Type_FindDriver:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Drive];
			return;
		case AITask_Type_BuildPath:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_BuildPath];
			return;
		case AITask_Type_Train:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Train];
			return;
		case AITask_Type_Recharge:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Recharge];
			return;
		case AITask_Type_Upgrade:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Upgrade];
			return;
		case AITask_Type_Request:
			*bubbleImage = bubbleGlobs.bubbleImage[Bubble_Request];
			break;
		}
	}
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00557d54>
__declspec(selectany) char unused_00557d54[20] = { 0 };
}
