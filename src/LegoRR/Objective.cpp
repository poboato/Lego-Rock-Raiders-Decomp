// Objective.cpp : 
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Files.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Input.h"

#include "SFX.h"
#include "FrontEnd.h"
#include "Rewards.h"
#include "Advisor.h"
#include "Text.h"
#include "ToolTip.h"
#include "Bubble.h"
#include "Construction.h"
#include "Teleporter.h"
#include "Lego.h"
#include "NERPs.h"
#include "NERPs_Functions.h"

#include "Objective.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004ffbc0>
Objective_Globs objectiveGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00457d40>
void __cdecl LegoRR::Objective_LoadLevel(const Gods98::Config* config, const char* gameName, const char* levelName, Lego_Level* level, uint32 screenWidth, uint32 screenHeight)
{

	// Stock form (0x00457d40): temp strings copied with Util_StrCpy, unlimited Util_Tokenise,
	// and the original integer colour division and achieved-image transparency target.
	// Two string variables (stock keeps separate stack slots for the Config result and the copy),
	// hitTimeFail cleared before the memset, and one Mem_Free after the AVI if/else: VC5 duplicates
	// that call into both branches itself, and with it written twice the register allocation changes.
	char buff[1024];
	char* stringParts[60];
	char* str;
	char* temp;
	uint32 argc;
	bool32 hitTimeFail;
	real32 timer;
	LegoObject_Type objType;
	LegoObject_ID objID;
	Point2I blockPos;

	hitTimeFail = false;
	std::memset(&level->objective, 0, sizeof(ObjectiveData));

	objectiveGlobs.flags = OBJECTIVE_GLOB_FLAG_NONE;
	objectiveGlobs.objectiveSwitch = true;

	if (!Config_GetBoolOrFalse(config, Config_ID(gameName, levelName, "DontShowObjectiveAdvisor"))) {
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_SHOWBRIEFINGADVISOR;
	}
	if (!Config_GetBoolOrFalse(config, Config_ID(gameName, levelName, "DontShowObjectiveAcheiveAdvisor"))) {
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_SHOWACHIEVEDADVISOR;
	}
	if (!Config_GetBoolOrFalse(config, Config_ID(gameName, levelName, "DontShowObjectiveFailedAdvisor"))) {
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_SHOWFAILEDADVISOR;
	}

	std::sprintf(buff, "ObjectiveImage%ix%i", screenWidth, screenHeight);
	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, buff)))) != nullptr) {
		str = Gods98::Util_StrCpy(temp);
		argc = Gods98::Util_Tokenise(str, stringParts, ",");
		if (level->objective.panelImage != nullptr) Gods98::Image_Remove(level->objective.panelImage);
		if ((level->objective.panelImage = Gods98::Image_LoadBMP(stringParts[0])) != nullptr) {
			Gods98::Image_SetPenZeroTrans(level->objective.panelImage);
		}
		level->objective.panelImagePosition.x = (real32)std::atoi(stringParts[1]);
		level->objective.panelImagePosition.y = (real32)std::atoi(stringParts[2]);
		if (argc == 6 && level->objective.panelImage != nullptr) {
			real32 r, g, b;
			r = (real32)((uint32)std::atoi(stringParts[3]) / 255);
			g = (real32)((uint32)std::atoi(stringParts[4]) / 255);
			b = (real32)((uint32)std::atoi(stringParts[5]) / 255);
			Gods98::Image_SetupTrans(level->objective.panelImage, r, g, b, r, g, b);
		}
		Gods98::Mem_Free(str);
	}

	std::sprintf(buff, "ObjectiveAcheivedImage%ix%i", screenWidth, screenHeight);
	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, buff)))) != nullptr) {
		str = Gods98::Util_StrCpy(temp);
		argc = Gods98::Util_Tokenise(str, stringParts, ",");
		if (level->objective.achievedImage != nullptr) Gods98::Image_Remove(level->objective.achievedImage);
		if ((level->objective.achievedImage = Gods98::Image_LoadBMP(stringParts[0])) != nullptr) {
			Gods98::Image_SetPenZeroTrans(level->objective.achievedImage);
		}
		level->objective.achievedImagePosition.x = (real32)std::atoi(stringParts[1]);
		level->objective.achievedImagePosition.y = (real32)std::atoi(stringParts[2]);
		if (argc == 6 && level->objective.achievedImage != nullptr) {
			real32 r, g, b;
			r = (real32)((uint32)std::atoi(stringParts[3]) / 255);
			g = (real32)((uint32)std::atoi(stringParts[4]) / 255);
			b = (real32)((uint32)std::atoi(stringParts[5]) / 255);
			Gods98::Image_SetupTrans(level->objective.panelImage, r, g, b, r, g, b);
		}
		Gods98::Mem_Free(str);
	}

	if ((temp = Gods98::Config_GetStringValue(config, Config_ID(gameName, levelName, "ObjectiveAcheivedAVI"))) != nullptr) {
		argc = Gods98::Util_Tokenise(temp, stringParts, ",");
		level->objective.achievedVideoName = Gods98::Util_StrCpy(stringParts[0]);
		if (argc == 3) {
			level->objective.achievedVideoPosition.x = (real32)std::atoi(stringParts[1]);
			level->objective.achievedVideoPosition.y = (real32)std::atoi(stringParts[2]);
		}
		else {
			level->objective.noAchievedVideoPosition = true;
		}
		Gods98::Mem_Free(temp);
	}

	std::sprintf(buff, "ObjectiveFailedImage%ix%i", screenWidth, screenHeight);
	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, buff)))) != nullptr) {
		str = Gods98::Util_StrCpy(temp);
		Gods98::Util_Tokenise(str, stringParts, ",");
		if (level->objective.failedImage != nullptr) Gods98::Image_Remove(level->objective.failedImage);
		if ((level->objective.failedImage = Gods98::Image_LoadBMP(stringParts[0])) != nullptr) {
			Gods98::Image_SetPenZeroTrans(level->objective.failedImage);
		}
		level->objective.failedImagePosition.x = (real32)std::atoi(stringParts[1]);
		level->objective.failedImagePosition.y = (real32)std::atoi(stringParts[2]);
		Gods98::Mem_Free(str);
	}

	const uint32 crystals = Config_GetIntValue(config, Config_ID(gameName, levelName, "CrystalObjective"));
	const uint32 ore      = Config_GetIntValue(config, Config_ID(gameName, levelName, "OreObjective"));
	Objective_SetCryOreObjectives(level, crystals, ore);

	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, "TimerObjective")))) != nullptr) {
		str = Gods98::Util_StrCpy(temp);
		Gods98::Util_Tokenise(str, stringParts, ":");
		timer = (real32)std::atoi(stringParts[0]) * STANDARD_FRAMERATE;
		if (::_stricmp(stringParts[1], "HitTimeFailObjective") == 0) hitTimeFail = true;
		Objective_SetTimerObjective(level, timer, hitTimeFail);
		Gods98::Mem_Free(str);
	}

	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, "ConstructionObjective")))) != nullptr) {
		if (Lego_GetObjectByName(temp, &objType, &objID, nullptr)) {
			Objective_SetConstructionObjective(level, objType, objID);
		}
	}

	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, "BlockObjective")))) != nullptr) {
		str = Gods98::Util_StrCpy(temp);
		Gods98::Util_Tokenise(str, stringParts, ",");
		blockPos.x = std::atoi(stringParts[0]);
		blockPos.y = std::atoi(stringParts[1]);
		Objective_SetBlockObjective(level, &blockPos);
		Gods98::Mem_Free(str);
	}

	if ((temp = const_cast<char*>(Gods98::Config_GetTempStringValue(config, Config_ID(gameName, levelName, "ObjectiveText")))) != nullptr) {
		Objective_LoadObjectiveText(config, gameName, levelName, level, temp);
	}

	if (objectiveGlobs.flags == OBJECTIVE_GLOB_FLAG_NONE) {
		objectiveGlobs.flags = OBJECTIVE_GLOB_FLAG_SHOWBRIEFINGADVISOR;
	}

}

// <LegoRR.exe @00458580>
void __cdecl LegoRR::Objective_SetCryOreObjectives(Lego_Level* level, uint32 crystals, uint32 ore)
{
	if (crystals != 0) {
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_CRYSTAL;
		level->objective.crystals = crystals;
	}
	if (ore != 0) {
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_ORE;
		level->objective.ore = ore;
	}
}

// <LegoRR.exe @004585c0>
void __cdecl LegoRR::Objective_SetBlockObjective(Lego_Level* level, const Point2I* blockPos)
{
	objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_BLOCK;
	level->objective.blockPos = *blockPos;
}

// <LegoRR.exe @004585f0>
void __cdecl LegoRR::Objective_SetTimerObjective(Lego_Level* level, real32 timer, bool32 hitTimeFail)
{
	objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_TIMER;
	level->objective.timer = timer;
	if (hitTimeFail) {

		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_SHOWACHIEVEDADVISOR;

	}
}

// <LegoRR.exe @00458620>
void __cdecl LegoRR::Objective_SetConstructionObjective(Lego_Level* level, LegoObject_Type objType, LegoObject_ID objID)
{
	objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_CONSTRUCTION;
	level->objective.constructionType = objType;
	level->objective.constructionID   = objID;
}

// <LegoRR.exe @00458650>
bool32 __cdecl LegoRR::Objective_IsObjectiveAchieved(void)
{
	return objectiveGlobs.achieved;
}

// <LegoRR.exe @00458660>
void __cdecl LegoRR::Objective_SetEndTeleportEnabled(bool32 on)
{
	objectiveGlobs.endTeleportEnabled = on;
}

// <LegoRR.exe @00458670>

void __cdecl LegoRR::Objective_SetStatus(LevelStatus status)
{
	Lego_Level* level = noinline(Lego_GetLevel)();
	const char* sfxTypeName = nullptr;
	bool32 levelEnding = true;
	bool32 levelSpecificSFX = true;
	char buff[256];

	if (NERPFunc__GetTutorialFlags(nullptr) == TUTORIAL_FLAG_NONE) {
		legoGlobs.flags2 |= GAME2_INMENU;
	}

	for (uint32 i = 0; i < OBJECTIVE_MESSAGECOUNT; i++) {
		objectiveGlobs.currentPages[i] = 0;
	}

	if (objectiveGlobs.flags & (OBJECTIVE_GLOB_FLAG_BRIEFING|OBJECTIVE_GLOB_FLAG_COMPLETED|OBJECTIVE_GLOB_FLAG_FAILED))
		return;
	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_CRYSTAL)
		return;

	while (Gods98::INPUT.mslb || Gods98::INPUT.msrb || Gods98::INPUT.mslbheld || Gods98::INPUT.lClicked) {
		Gods98::INPUT.lClicked = false;
		Gods98::Main_LoopUpdate(true);
	}

	if (status == LEVELSTATUS_INCOMPLETE) {
		sfxTypeName = "";
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_BRIEFING;
		levelEnding = false;
		level->status = LEVELSTATUS_INCOMPLETE;
	}
	else if (status == LEVELSTATUS_COMPLETE) {
		objectiveGlobs.achieved = true;
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_COMPLETED;
		level->status = LEVELSTATUS_COMPLETE;
		sfxTypeName = "Acheived";
		Gods98::Image_GetScreenshot(&rewardGlobs.current.saveCaptureImage,
									frontGlobs.saveImageBigSize.width, frontGlobs.saveImageBigSize.height);
		rewardGlobs.current.saveHasCapture = true;
		Lego_ClearTextMessage();
		RewardQuota_CountUnits();
	}
	else if (status == LEVELSTATUS_FAILED) {
		objectiveGlobs.achieved = false;
		objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_FAILED;
		sfxTypeName = "Failed";
		level->status = LEVELSTATUS_FAILED;
		Lego_ClearTextMessage();
		RewardQuota_CountUnits();
	}
	else if (status == LEVELSTATUS_FAILED_CRYSTALS) {
		objectiveGlobs.achieved = false;
		objectiveGlobs.flags |= (OBJECTIVE_GLOB_FLAG_FAILED|OBJECTIVE_GLOB_FLAG_CRYSTAL);
		sfxTypeName = "FailedCrystals";
		level->status = LEVELSTATUS_FAILED;
		levelSpecificSFX = false;
		Lego_ClearTextMessage();
		RewardQuota_CountUnits();
	}

	objectiveGlobs.flags |= OBJECTIVE_GLOB_FLAG_STATUSREADY;

	if (levelEnding) {
		const uint32 teleFlags = (objectiveGlobs.endTeleportEnabled ? 0x2 : 0x4);
		Teleporter_Start(OBJECT_TYPE_FLAG_VEHICLE, 0x2, teleFlags);
		Teleporter_Start(OBJECT_TYPE_FLAG_MINIFIGURE, 0x2, teleFlags);
		Teleporter_Start(OBJECT_TYPE_FLAG_BUILDING, 0x2, teleFlags);
		Teleporter_Start(OBJECT_TYPE_FLAG_ELECTRICFENCE, 0x2, teleFlags);
		Construction_DisableCryOreDrop(true);
		LegoObject_SetLevelEnding(true);
	}

	if (sfxTypeName != nullptr && (legoGlobs.flags1 & GAME1_USESFX)) {
		std::sprintf(buff, "Stream_Objective%s%s%s", sfxTypeName, levelSpecificSFX ? "_" : "", levelSpecificSFX ? level->name : "");
		if (objectiveGlobs.soundName) Gods98::Mem_Free(objectiveGlobs.soundName);
		objectiveGlobs.soundName = Gods98::Util_StrCpy(buff);
		objectiveGlobs.soundHandle = -1;
		objectiveGlobs.showing = false;
	}
	else {
		objectiveGlobs.soundName = nullptr;
	}
}

// <LegoRR.exe @004588e0>
void __cdecl LegoRR::Objective_StopShowing(void)
{
	// End the current showing objective.
	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BRIEFING) {

		// nerpsruntimeGlobs.objectiveSwitch = objectiveGlobs.objectiveSwitch;
		//  (before we set ours to false)
		NERPFunc__SetObjectiveSwitch(&objectiveGlobs.objectiveSwitch); // This *should* be true at this point in the program.

		objectiveGlobs.objectiveSwitch = false;

		objectiveGlobs.flags &= ~OBJECTIVE_GLOB_FLAG_BRIEFING;

		if (legoGlobs.flags2 & GAME2_MUSICREADY) {
			Lego_SetMusicPlaying(true);
			legoGlobs.flags2 &= ~GAME2_MUSICREADY;
		}

	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_COMPLETED) {

		objectiveGlobs.flags &= ~OBJECTIVE_GLOB_FLAG_COMPLETED;
	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_FAILED) {

		objectiveGlobs.flags &= ~(OBJECTIVE_GLOB_FLAG_FAILED|OBJECTIVE_GLOB_FLAG_CRYSTAL); // Clear failed and potential failed reason flags.
	}

	Advisor_End();

	if (objectiveGlobs.soundHandle != -1) {
		Gods98::Sound3D_Stream_Stop(false);
		objectiveGlobs.soundHandle = -1;
	}
	Lego_SetPaused(false, false);
	SFX_SetQueueMode_AndFlush(false);

	if (NERPFunc__GetTutorialFlags(nullptr) == 0) {

		legoGlobs.flags2 &= ~GAME2_INMENU;
	}
}

// Returns true if the mission briefing or failure/complete window is showing.
// <LegoRR.exe @004589a0>
bool32 __cdecl LegoRR::Objective_IsShowing(void)
{
	return ((objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BRIEFING) ||
			(objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_COMPLETED) ||
			(objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_FAILED));
}

// <LegoRR.exe @004589c0>

bool32 __cdecl LegoRR::Objective_HandleKeys(bool32 nextKeyPressed, bool32 leftButtonReleased, OUT bool32* exitGame)
{
	LevelStatus briefIdx = LEVELSTATUS_FAILED_OTHER;
	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BRIEFING) {
		briefIdx = LEVELSTATUS_INCOMPLETE;
	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_COMPLETED) {
		briefIdx = LEVELSTATUS_COMPLETE;
	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_FAILED) {
		briefIdx = (LevelStatus)(((objectiveGlobs.flags >> 8) & 1) | 2);
	}

	*exitGame = false;

	if ((nextKeyPressed || leftButtonReleased) &&
		objectiveGlobs.currentPages[briefIdx] == objectiveGlobs.pageCounts[briefIdx])
	{
		if (Gods98::msx() < 130 ||
			Gods98::msx() >= 130 + (sint32)Gods98::Image_GetWidth(legoGlobs.RepeatButtonImage) ||
			Gods98::msy() < 315 ||
			Gods98::msy() >= 315 + (sint32)Gods98::Image_GetHeight(legoGlobs.RepeatButtonImage))
		{
			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BRIEFING) {
				Objective_StopShowing();
				Lego_SetMenuNextPosition(nullptr);
				Lego_SetMenuPreviousPosition(nullptr);
				Lego_SetPaused(false, false);
				Gods98::Input_SetCursorPos((Gods98::appWidth() / 2), (Gods98::appHeight() / 2));
				if (Bubble_GetObjectUIsAlwaysVisible()) {
					Bubble_ToggleObjectUIsAlwaysVisible();
				}
			}
			else if (objectiveGlobs.flags & (OBJECTIVE_GLOB_FLAG_COMPLETED | OBJECTIVE_GLOB_FLAG_FAILED)) {
				if (Teleporter_ServiceAll(OBJECT_TYPE_FLAGS_TELEPORTED)) {
					Objective_StopShowing();
					*exitGame = !Lego_EndLevel();
				}
			}
		}
	}

	if (briefIdx != LEVELSTATUS_FAILED_OTHER) {
		if (objectiveGlobs.currentPages[briefIdx] < objectiveGlobs.pageCounts[briefIdx]) {
			if (Gods98::msx() >= 470 &&
				Gods98::msx() < 470 + (sint32)Gods98::Image_GetWidth(legoGlobs.NextButtonImage) &&
				Gods98::msy() >= 315 &&
				Gods98::msy() < 315 + (sint32)Gods98::Image_GetHeight(legoGlobs.NextButtonImage))
			{
				ToolTip_Activate(ToolTip_More);
				if (leftButtonReleased) goto doSfx;
			}
			if (nextKeyPressed) {
				if (leftButtonReleased) {
doSfx:
					Lego_SetPointerSFX(PointerSFX_Okay);
				}
				objectiveGlobs.currentPages[briefIdx]++;
			}
		}

		if (objectiveGlobs.currentPages[briefIdx] > 0 &&
			Gods98::msx() >= 130 &&
			Gods98::msx() < 130 + (sint32)Gods98::Image_GetWidth(legoGlobs.RepeatButtonImage) &&
			Gods98::msy() >= 315 &&
			Gods98::msy() < 315 + (sint32)Gods98::Image_GetHeight(legoGlobs.RepeatButtonImage))
		{
			ToolTip_Activate(ToolTip_Back);
			if (leftButtonReleased) {
				Lego_SetPointerSFX(PointerSFX_Okay);
				objectiveGlobs.currentPages[briefIdx]--;
			}
		}
	}

	return Objective_IsShowing();
}

// <LegoRR.exe @00458be0>

void __cdecl LegoRR::Objective_Update(Gods98::TextWindow* textWnd, Lego_Level* level, real32 elapsedGame, real32 elapsedAbs)
{
	uint32 briefIdx;
	bool32 timerStillRunning;
	bool32 display = false;
	bool32 showing = false;
	bool32 stopMusic = false;
	bool32 flushSFXQueue = false;

	if (Gods98::Main_ProgrammerMode() > 3) {
		Objective_StopShowing();
	}

	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BRIEFING) {
		// Stock's order: setting showing here (not at the end of the arm) gives its register for the constant 3.
		Lego_SetPaused(false, true);
		briefIdx = LEVELSTATUS_INCOMPLETE;
		display = true;
		showing = true;
		if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_STATUSREADY) {
			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_SHOWBRIEFINGADVISOR) {
				Advisor_Start(Advisor_Objective, true);
			}
			objectiveGlobs.flags &= ~OBJECTIVE_GLOB_FLAG_STATUSREADY;
		}
		flushSFXQueue = true;
		Text_DisplayMessage(Text_SpaceToContinue, false, false);
	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_COMPLETED) {
		if (Teleporter_ServiceAll(OBJECT_TYPE_FLAGS_TELEPORTED)) {
			Lego_SetPaused(false, true);
			ObjectRecall_Save_CopyToNewObjectRecallData();
			if (!level->objective.achievedVideoPlayed) {
				Lego_PlayMovie_old(level->objective.achievedVideoName,
								   level->objective.noAchievedVideoPosition ? nullptr : &level->objective.achievedVideoPosition);
				level->objective.achievedVideoPlayed = true;
			}
			briefIdx = LEVELSTATUS_COMPLETE;
			display = true;
			Text_DisplayMessage(Text_SpaceToContinue, false, false);
			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_STATUSREADY) {
				if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_SHOWACHIEVEDADVISOR) {
					Advisor_Start(Advisor_Objective, true);
				}
				objectiveGlobs.flags &= ~OBJECTIVE_GLOB_FLAG_STATUSREADY;
			}
			showing = true;
			stopMusic = true;
		}
	}
	else if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_FAILED) {
		if (Teleporter_ServiceAll(OBJECT_TYPE_FLAGS_TELEPORTED)) {
			briefIdx = LEVELSTATUS_FAILED;
			ObjectRecall_Save_CreateNewObjectRecall();
			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_CRYSTAL) {
				briefIdx = LEVELSTATUS_FAILED_CRYSTALS;
			}
			Lego_SetPaused(false, true);
			display = true;
			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_STATUSREADY) {
				if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_SHOWFAILEDADVISOR) {
					Advisor_Start(Advisor_Objective, true);
				}
				objectiveGlobs.flags &= ~OBJECTIVE_GLOB_FLAG_STATUSREADY;
			}
			Text_DisplayMessage(Text_SpaceToContinue, false, false);
			showing = true;
			stopMusic = true;
		}
	}
	else {
		if (Objective_CheckCompleted(level, &timerStillRunning, elapsedGame)) {
			if (timerStillRunning) {
				Objective_SetStatus(LEVELSTATUS_COMPLETE);
			}
			else {
				Objective_SetStatus(LEVELSTATUS_FAILED);
			}
		}
		else {
			RewardQuota_UpdateTimers(elapsedGame);
		}
	}

	if (objectiveGlobs.soundHandle != -1) {
		objectiveGlobs.soundTimer -= elapsedAbs;
		if (objectiveGlobs.soundTimer <= 0.0f) {
			Advisor_End();
			objectiveGlobs.soundHandle = -1;
		}
	}

	if (stopMusic) {
		if (!(legoGlobs.flags2 & GAME2_MUSICREADY) && (legoGlobs.flags1 & GAME1_MUSICPLAYING)) {
			legoGlobs.flags2 |= GAME2_MUSICREADY;
			Lego_SetMusicPlaying(false);
		}
	}

	if (objectiveGlobs.showing && objectiveGlobs.soundName != nullptr) {
		SFX_ID sfxID;
		if (SFX_GetType(objectiveGlobs.soundName, &sfxID)) {
			SFX_IsQueueMode();
			SFX_SetQueueMode(false, false);
			objectiveGlobs.soundHandle = SFX_Random_PlaySoundNormal(sfxID, false);
			objectiveGlobs.soundTimer = (SFX_Random_GetSamplePlayTime(sfxID) - 1.5f) * 25.0f;
			SFX_SetQueueMode_AndFlush(true);
		}
		Gods98::Mem_Free(objectiveGlobs.soundName);
		objectiveGlobs.soundName = nullptr;
	}

	objectiveGlobs.showing = showing;
	if (flushSFXQueue) {
		SFX_SetQueueMode_AndFlush(true);
	}

	if (display) {
		Point2F pos;

		if (objectiveGlobs.currentPages[briefIdx] < objectiveGlobs.pageCounts[briefIdx]) {
			pos.x = 470.0f;
			pos.y = 315.0f;
			Lego_SetMenuNextPosition(&pos);
		}
		else {
			Lego_SetMenuNextPosition(nullptr);
		}

		if (objectiveGlobs.currentPages[briefIdx] > 0) {
			pos.x = 130.0f;
			pos.y = 315.0f;
			Lego_SetMenuPreviousPosition(&pos);
		}
		else {
			Lego_SetMenuPreviousPosition(nullptr);
		}

		if (objectiveGlobs.currentPages[briefIdx] != objectiveGlobs.currentPageStates[briefIdx]) {
			Gods98::TextWindow_Clear(objectiveGlobs.textWindows[briefIdx]);
			Gods98::TextWindow_PagePrintF(objectiveGlobs.textWindows[briefIdx], objectiveGlobs.currentPages[briefIdx], "%s", objectiveGlobs.messages[briefIdx]);
			objectiveGlobs.currentPageStates[briefIdx] = objectiveGlobs.currentPages[briefIdx];
		}

		if (level->objective.panelImage != nullptr) {
			Gods98::Image_Display(level->objective.panelImage, &level->objective.panelImagePosition);
		}

		switch (level->status) {
		case LEVELSTATUS_COMPLETE:
			if (objectiveGlobs.completedTitleTextWindow != nullptr) {
				Gods98::TextWindow_Update(objectiveGlobs.completedTitleTextWindow, 0, elapsedGame, nullptr);
			}
			break;
		case LEVELSTATUS_FAILED:
			if (objectiveGlobs.failedTitleTextWindow != nullptr) {
				Gods98::TextWindow_Update(objectiveGlobs.failedTitleTextWindow, 0, elapsedGame, nullptr);
			}
			break;
		default:
			if (objectiveGlobs.briefingTitleTextWindow != nullptr) {
				Gods98::TextWindow_Update(objectiveGlobs.briefingTitleTextWindow, 0, elapsedGame, nullptr);
			}
			break;
		}

		if (objectiveGlobs.textWindows[briefIdx] != nullptr) {
			Gods98::TextWindow_Update(objectiveGlobs.textWindows[briefIdx], 0, elapsedGame, nullptr);
		}
		if (objectiveGlobs.beginTextWindow != nullptr) {
			Gods98::TextWindow_Update(objectiveGlobs.beginTextWindow, 0, elapsedGame, nullptr);
		}
	}
}

// timerStillRunning is set to false when time has run out.
// <LegoRR.exe @00459050>
bool32 __cdecl LegoRR::Objective_CheckCompleted(Lego_Level* level, OUT bool32* timerStillRunning, real32 elapsed)
{
	// No briefing == sandbox or something... WHAT???
	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_SHOWBRIEFINGADVISOR) {
		return false;
	}

	// Check timer objective:
	*timerStillRunning = true;
	if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_TIMER) {
		level->objective.timer -= elapsed;
		if (level->objective.timer <= 0.0f) {

			if (objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_SHOWACHIEVEDADVISOR) {

				*timerStillRunning = false;
			}
			return true;
		}
	}

	// Check crystals and ore objectives:
	if ((objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_CRYSTAL) &&
		static_cast<uint32>(level->crystals) < level->objective.crystals)
	{
		return false;
	}
	if ((objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_ORE) &&
		static_cast<uint32>(level->ore) < level->objective.ore)
	{
		return false;
	}

	// Check construction or at-block objectives:

	return LegoObject_RunThroughListsSkipUpgradeParts(Objective_Callback_CheckCompletedObject, &level->objective) != 0;

}

// DATA: ObjectiveData* objective
// <LegoRR.exe @00459100>

bool32 __cdecl LegoRR::Objective_Callback_CheckCompletedObject(LegoObject* liveObj, void* pObjective)
{
	ObjectiveData* objective = (ObjectiveData*)pObjective;
	Point2I pos;

	if (((objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_BLOCK) != 0) &&
		(liveObj->type == LegoObject_MiniFigure || liveObj->type == LegoObject_Vehicle))
	{
		LegoObject_GetBlockPos(liveObj, &pos.x, &pos.y);
		if (pos.x == objective->blockPos.x && pos.y == objective->blockPos.y) {
			return true;
		}
	}
	if (((objectiveGlobs.flags & OBJECTIVE_GLOB_FLAG_CONSTRUCTION) != 0) &&
		objective->constructionType == liveObj->type &&
		objective->constructionID == liveObj->id)
	{
		return true;
	}
	return false;
}

#pragma endregion
