// Game.cpp : 
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Utils.h"
#include "../Gods98/DirectDraw.h"
#include "../Gods98/Viewports.h"
#include "../Gods98/Input.h"
#include "../Gods98/Keys.h"
#include "../Gods98/Movie.h"
#include "../Gods98/Main.h"
#include "../Gods98/Graphics.h"
#include "../legacy.h"

#include "SFX.h"
#include "DamageFont.h"
#include "Effects.h"
#include "LightEffects.h"
#include "Smoke.h"
#include "FrontEnd.h"
#include "Encyclopedia.h"
#include "Loader.h"
#include "Rewards.h"
#include "Bubble.h"
#include "Advisor.h"
#include "HelpWindow.h"
#include "Info.h"
#include "Interface.h"
#include "Panels.h"
#include "Priorities.h"
#include "Pointer.h"
#include "RadarMap.h"
#include "Text.h"
#include "ToolTip.h"
#include "Message.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "Objective.h"
#include "PTL.h"
#include "AITask.h"
#include "Dependencies.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Weapons.h"
#include "Construction.h"
#include "Detail.h"
#include "ElectricFence.h"
#include "Erode.h"
#include "Fallin.h"
#include "Map3D.h"
#include "Roof.h"
#include "SpiderWeb.h"
#include "Teleporter.h"
#include "Water.h"
#include "Debug.h"
#include "Lego.h"
VC5_SYMPAD_Y(117, 900059);



// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(111, 0);

using Gods98::Keys;

/**********************************************************************************
 ******** Game Entry point
 **********************************************************************************/

#pragma region Entry point

// This is the GAME entry point as called by WinMain,
//  this should hook the Main_State loop functions and only perform basic initial setup.
// (this can return bool32, but does not)
// <LegoRR.exe: address not established>

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define LEGO_DRAWFILL_SELECTIONBOXES		true

// Layout of a loaded .map file (accessed through a Mem handle by the MapShared functions).
struct Game_MapFileInfo
{
	/*00,4*/	char signature[4]; // "MAP "
	/*04,4*/	uint32 fileSize;
	/*08,4*/	uint32 width;
	/*0c,4*/	uint32 height;
	/*10,2*/	uint16 blocks[1]; // [width*height]
};

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a3558>
LegoUpdate_Globs updateGlobs = { 12.5f, 75.0f, 250.0f, 1.0f, 0.7f };
// Only used by Lego_ShowBlockToolTip
// <LegoRR.exe @004de208>
__declspec(selectany) Point2I s_ShowBlockToolTip_MousePos = { 0 };
// <LegoRR.exe @004de410>
__declspec(selectany) GameControl_Globs gamectrlGlobs = { 0 };
// <LegoRR.exe @005560c0>
__declspec(selectany) Lego_Globs legoGlobs = { 0 };
}

LegoRR::Lego_Globs2 LegoRR::legoGlobs2 = { 0 };

static bool _cheatBuildOnAnyRoughness = false;
static bool _cheatNoBuildCosts = false;
static bool _cheatNoConstructionBarriers = false;
static bool _cheatNoPowerConsumption = false;
static bool _cheatNoOxygenConsumption = false;
static bool _cheatSuperToolStore = false;

static LegoRR::LOD_PolyLevel _legoTopdownLOD = LegoRR::LOD_PolyLevel::LOD_LowPoly;

static LegoRR::LegoObject* _followUnit = nullptr;

VC5_SYMPAD_Y(132, 7302);

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define MiscObjects_ID(...) Config_ID(legoGlobs.gameName, "MiscObjects", __VA_ARGS__ )

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions



// <LegoRR.exe @0041f870>
void __cdecl LegoRR::Level_IncCrystalsStored(void)
{

	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystals++;
	}

}

// <LegoRR.exe @0041f880>
void __cdecl LegoRR::Level_SubtractCrystalsStored(sint32 crystalAmount)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystals -= crystalAmount;
	}
}

// <LegoRR.exe @0041f8a0>
void __cdecl LegoRR::Level_AddCrystalsDrained(sint32 crystalDrainedAmount)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystalsDrained += crystalDrainedAmount;
	}
}

// <LegoRR.exe @0041f8c0>
void __cdecl LegoRR::Level_ResetCrystalsDrained(void)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystalsDrained = 0;
	}
}

// <LegoRR.exe @0041f900>

sint32 __cdecl LegoRR::Level_GetOreCount(bool32 isProcessed)
{
	// Original C fell off the end without a level: eax still held currLevel (0).
	sint32 count = (sint32)legoGlobs.currLevel;
	if (count != 0) {
		if (isProcessed) {
			return ((Lego_Level*)count)->studs;
		}
		count = ((Lego_Level*)count)->ore;
	}
	return count;
}

// <LegoRR.exe @0041f920>
void __cdecl LegoRR::Level_AddStolenCrystals(sint32 stolenCrystalAmount)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystalsStolen += stolenCrystalAmount;
	}
}

// <LegoRR.exe @0041f940>
void __cdecl LegoRR::Lego_SetRadarNoTrackObject(bool32 noTrackObj)
{
	if (noTrackObj) {
		legoGlobs.flags1 |= GAME1_RADAR_NOTRACKOBJECT;
	}
	else {
		legoGlobs.flags1 &= ~GAME1_RADAR_NOTRACKOBJECT;
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_IsNoclipOn.
bool32 __cdecl LegoRR::noinline(Lego_IsNoclipOn)(void)
{
	return Lego_IsNoclipOn();
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Level_IncCrystalsPickedUp(void)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->crystalsPickedUp++;
	}
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Level_IncOrePickedUp(void)
{
	if (legoGlobs.currLevel != nullptr) {
		legoGlobs.currLevel->orePickedUp++;
	}
}

// <LegoRR.exe @0041f9a0>

void __cdecl LegoRR::Level_IncOreStored(bool32 isProcessed)
{
	if (legoGlobs.currLevel != nullptr) {
		if (isProcessed != 0) {
			legoGlobs.currLevel->studs++;
		}
		else {
			legoGlobs.currLevel->ore++;
		}
	}
	if (isProcessed != 0) {
		Panel_CryOreSideBar_ChangeOreMeter(TRUE, 5);
		return;
	}
	Panel_CryOreSideBar_ChangeOreMeter(TRUE, 1);
	return;
}

// <LegoRR.exe @0041f9e0>

void __cdecl LegoRR::Level_SubtractOreStored(bool32 isProcessed, sint32 oreAmount)
{
	if (legoGlobs.currLevel != nullptr) {
		if (isProcessed) {
			legoGlobs.currLevel->studs -= oreAmount;
		} else {
			legoGlobs.currLevel->ore -= oreAmount;
		}
	}
	if (isProcessed) {
		Panel_CryOreSideBar_ChangeOreMeter(false, 5);
	} else {
		Panel_CryOreSideBar_ChangeOreMeter(false, oreAmount);
	}
}

// <LegoRR.exe @0041fa20>
// Gods_Go

void __cdecl LegoRR::Lego_Gods_Go(const char* programName)
{
	std::memset(&legoGlobs, 0, 0xef8); // sizeof(legoGlobs) in the original
	legoGlobs.gameName = programName;
	Gods98::Main_SetTitle(programName);

	Gods98::Main_State mainState;
	mainState.Initialise = Lego_Initialise;
	mainState.MainLoop = Lego_MainLoop;
	mainState.Shutdown = Lego_Shutdown_Full;
	if (Gods98::mainGlobs.programmerLevel != 10) { // PROGRAMMER_MODE_10
		mainState.Shutdown = Lego_Shutdown_Quick;
	}
	Gods98::Main_SetState(&mainState);
}

// <LegoRR.exe @0041fa80>
void __cdecl LegoRR::Lego_QuitLevel(void)
{
	noinline(Lego_GetLevel)();
	
	if (!(legoGlobs.flags1 & GAME1_LEVELENDING)) {
		rewardGlobs.current.items[Reward_Figures].numDestroyed = NERPsRuntime_GetPreviousLevelObjectsBuilt("Pilot", 0);
		
		legoGlobs.flags1 |= GAME1_LEVELENDING;

		Construction_DisableCryOreDrop(true);
		LegoObject_SetLevelEnding(true);
		Teleporter_Start(OBJECT_TYPE_FLAG_VEHICLE,       0x1, 0x1);
		Teleporter_Start(OBJECT_TYPE_FLAG_MINIFIGURE,    0x1, 0x1);
		Teleporter_Start(OBJECT_TYPE_FLAG_BUILDING,      0x1, 0x1);
		Teleporter_Start(OBJECT_TYPE_FLAG_ELECTRICFENCE, 0x1, 0x1);

		Lego_SetPaused(false, false);
		Interface_BackToMain();

		if (panelGlobs.panelTable[Panel_Radar].flags & PANEL_FLAG_OPEN) {
			Panel_ToggleOpenClosed(Panel_Radar);
			Panel_ToggleOpenClosed(Panel_RadarFill);
		}
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetGameSpeed.
real32 __cdecl LegoRR::noinline(Lego_GetGameSpeed)(void)
{
	return Lego_GetGameSpeed();
}

// <LegoRR.exe: address not established>
// Lego_Initialise

// <LegoRR.exe @00422850>

#pragma optimize("", off)
void __cdecl LegoRR::Lego_LoadMiscObjects(const Gods98::Config* config)
{
	const char* filename;

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Boulder", 0));
	legoGlobs.contBoulder = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWOSTRING, true);
	if (legoGlobs.contBoulder == nullptr) {
		legoGlobs.contBoulder = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_MESHSTRING, true);
	}
	Gods98::Container_Hide(legoGlobs.contBoulder, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "BoulderExplodeIce", 0));
	legoGlobs.contBoulderExplodeIce = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contBoulderExplodeIce, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "BoulderExplode", 0));
	legoGlobs.contBoulderExplode = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contBoulderExplode, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "SmashPath", 0));
	legoGlobs.contSmashPath = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contSmashPath, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Explosion", 0));
	Effect_Load_Explosion(legoGlobs.rootCont, filename);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Crystal", 0));
	legoGlobs.contCrystal = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWOSTRING, true);
	if (legoGlobs.contCrystal == nullptr) {
		legoGlobs.contCrystal = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_MESHSTRING, true);
	}
	Gods98::Container_Hide(legoGlobs.contCrystal, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Dynamite", 0));
	legoGlobs.contDynamite = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_ACTIVITYSTRING, true);
	Gods98::Container_Hide(legoGlobs.contDynamite, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "OohScary", 0));
	legoGlobs.contOohScary = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_ACTIVITYSTRING, true);
	Gods98::Container_Hide(legoGlobs.contOohScary, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Barrier", 0));
	legoGlobs.contBarrier = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_ACTIVITYSTRING, true);
	Gods98::Container_Hide(legoGlobs.contBarrier, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Ore", 0));
	legoGlobs.contOresTable[LegoObject_ID_Ore] = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWOSTRING, true);
	if (legoGlobs.contOresTable[LegoObject_ID_Ore] == nullptr) {
		legoGlobs.contOresTable[LegoObject_ID_Ore] = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_MESHSTRING, true);
	}
	Gods98::Container_Hide(legoGlobs.contOresTable[LegoObject_ID_Ore], true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "ProcessedOre", 0));
	legoGlobs.contOresTable[LegoObject_ID_ProcessedOre] = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWOSTRING, true);
	if (legoGlobs.contOresTable[LegoObject_ID_ProcessedOre] == nullptr) {
		legoGlobs.contOresTable[LegoObject_ID_ProcessedOre] = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_MESHSTRING, true);
	}
	Gods98::Container_Hide(legoGlobs.contOresTable[LegoObject_ID_ProcessedOre], true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "ElectricFence", 0));
	legoGlobs.contElectricFence = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWOSTRING, true);
	Gods98::Container_Hide(legoGlobs.contElectricFence, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "ElectricFenceStud", 0));
	legoGlobs.contElectricFenceStud = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contElectricFenceStud, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "ShortElectricFenceBeam", 0));
	Effect_Load_ElectricFenceBeam(legoGlobs.rootCont, filename, false); // short

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "LongElectricFenceBeam", 0));
	Effect_Load_ElectricFenceBeam(legoGlobs.rootCont, filename, true); // long

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "SpiderWeb", 0));
	legoGlobs.contSpiderWeb = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_ACTIVITYSTRING, true);
	Gods98::Container_Hide(legoGlobs.contSpiderWeb, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "RechargeSparkle", 0));
	legoGlobs.contRechargeSparkle = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contRechargeSparkle, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "MiniTeleportUp", 0));
	legoGlobs.contMiniTeleportUp = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, false);
	Gods98::Container_Hide(legoGlobs.contMiniTeleportUp, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "IceCube", 0));
	legoGlobs.contIceCube = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_ACTIVITYSTRING, true);
	Gods98::Container_Hide(legoGlobs.contIceCube, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Pusher", 0));
	legoGlobs.contPusher = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contPusher, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "Freezer", 0));
	legoGlobs.contFreezer = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contFreezer, true);

	filename = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(legoGlobs.gameName, "MiscObjects", "LaserShot", 0));
	legoGlobs.contLaserShot = Gods98::Container_Load(legoGlobs.rootCont, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(legoGlobs.contLaserShot, true);

	Effect_Initialise(config, legoGlobs.gameName, legoGlobs.rootCont);
}
#pragma optimize("", on)

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Lego_GetCurrentCamera_Container(void)
{
	Gods98::Container* cont;

	if (legoGlobs.viewMode == ViewMode_Top) {
		return legoGlobs.cameraMain->contCam;
	}
	cont = (Gods98::Container*)legoGlobs.viewMode;
	if (legoGlobs.viewMode == ViewMode_FP) {
		cont = legoGlobs.cameraFP->contCam;
	}
	return cont;
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetElapsedAbs.
real32 __cdecl LegoRR::noinline(Lego_GetElapsedAbs)(void)
{
	return Lego_GetElapsedAbs();
}

VC5_SYMPAD_Y(1, 1175);

// <LegoRR.exe: address not established>
// Lego_MainLoop

// <LegoRR.exe @00424560>

void __cdecl LegoRR::Level_ConsumeObjectOxygen(LegoObject* liveObj, real32 elapsed)
{
	Lego_Level* level = legoGlobs.currLevel;
	real32 coef = StatsObject_GetOxygenCoef(liveObj);
	
	if ((liveObj->type != LegoObject_Building) ||
	    ((liveObj->flags3 & LIVEOBJ3_HASPOWER) != LIVEOBJ3_NONE)) {
		
		// Oxygen rate/coef is stored in units per 1000 seconds.
		const real32 rateDelta = level->OxygenRate * (elapsed * 0.04f);
		level->oxygenLevel += coef * rateDelta;
		
		if (level->oxygenLevel > 100.0f) {
			level->oxygenLevel = 100.0f;
		}
		
		if (level->oxygenLevel <= 0.0f) {
			level->oxygenLevel = 0.0f;
			
			if (!(legoGlobs.flags1 & GAME1_LEVELENDING)) {
				Objective_SetStatus(LEVELSTATUS_FAILED);
				return;
			}
		}
	}
}

// <LegoRR.exe @00424600>

void __cdecl LegoRR::Level_UpdateEffects(Lego_Level* level, real32 elapsedWorld)
{
	RockFallType* rockFallTypes;
	uint32* rockFallIndexes;
	uint32 numRockFallCompleted = Effect_UpdateAll(elapsedWorld, &rockFallTypes, &rockFallIndexes);

	for (uint32 i = 0; i < numRockFallCompleted; i++) {
		sint32 bx, by;
		Point2I blockPos;
		Effect_GetBlockPos_RockFall(rockFallTypes[i], rockFallIndexes[i], &bx, &by);
		blockPos.x = bx;
		blockPos.y = by;

		blockValue(legoGlobs.currLevel, bx, by).flags1 &= ~BLOCK1_ROCKFALLFX;
		if (!(blockValue(legoGlobs.currLevel, bx, by).flags1 & BLOCK1_LANDSLIDING)) {
			((void (__cdecl*)(Message_Type, LegoObject*, void*, const Point2I*))Message_PostEvent)(Message_RockFallComplete, nullptr, nullptr, &blockPos);
		}
		blockValue(legoGlobs.currLevel, bx, by).flags1 &= ~BLOCK1_LANDSLIDING;
		blockValue(legoGlobs.currLevel, blockPos.x, blockPos.y).flags1 &= ~BLOCK1_BUSY_WALL;
	}
}

// <LegoRR.exe @00424730>
void __cdecl LegoRR::Lego_UpdateSceneFog(bool32 fogEnabled, real32 elapsed)
{

	// Stock body: no base-colour copy; each channel is range * wave + (range + fog).
	// The product goes into its own local and range is updated in place, so VC5 must evaluate the product
	// before the sum as stock does. sin is called in the loop (VC5 hoists the fsin) because a waveDelta local
	// would add one symbol on top of p and shift later functions.
	real32 fogRGB[3];
	real32 range, p;
	uint32 i;

	if (legoGlobs.flags1 & GAME1_FOGCOLOURRGB) {
		Gods98::Container_EnableFog(fogEnabled);
		if (fogEnabled && (legoGlobs.flags1 & GAME1_HIGHFOGCOLOURRGB)) {
			gamectrlGlobs.sceneFogDelta += (((M_PI*2.0f) / legoGlobs.FogRate) * elapsed);
			for (i = 0; i < 3; i++) {
				range = (legoGlobs.HighFogColourRGB.channels[i] - legoGlobs.FogColourRGB.channels[i]) * 0.5f;
				p = range * std::sin(gamectrlGlobs.sceneFogDelta);
				range += legoGlobs.FogColourRGB.channels[i];
				range += p;
				fogRGB[i] = range;
			}
			Gods98::Container_SetFogColour(fogRGB[0], fogRGB[1], fogRGB[2]);
		}
	}

}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// DATA: Gods98::Viewport* viewMain
// <LegoRR.exe @004247d0>
#pragma optimize("", off)
bool32 __cdecl LegoRR::Lego_Callback_DrawObjectLaserTrackerBox(LegoObject* liveObj, void* pViewMain)
{
	Gods98::Viewport* viewMain = static_cast<Gods98::Viewport*>(pViewMain);

	if ((liveObj->flags4 & LIVEOBJ4_LASERTRACKERMODE) != 0) {
		Lego_DrawObjectSelectionBox(liveObj, viewMain, 1.0f, 0.0f, 0.0f); // red
	}
	return false;
}
#pragma optimize("", on)

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @00424810>

#pragma optimize("", off)
void __cdecl LegoRR::Lego_DrawAllLaserTrackerBoxes(Gods98::Viewport* viewMain)
{
	LegoObject_RunThroughListsSkipUpgradeParts(Lego_Callback_DrawObjectLaserTrackerBox, viewMain);
}
#pragma optimize("", on)

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @00424830>
#ifdef _MSC_VER
#undef for // vc98compat's for-scope macro emits `if (0)` code in unoptimised functions
#endif
#pragma optimize("", off)

#ifdef _MSC_VER
#undef for // vc98compat's for-scope macro emits `if (0)` code in unoptimised functions
#endif
#pragma optimize("", off)
void __cdecl LegoRR::Lego_DrawAllSelectedUnitBoxes(Gods98::Viewport* viewMain)
{
	uint32 numUnits = Message_GetNumSelectedUnits();
	LegoObject** units = Message_GetSelectedUnits();
	for (uint32 i = 0; i < numUnits; i++) {
		if (i == 0) {
			// Primary selected unit has a green box.
			Lego_DrawObjectSelectionBox(units[i], viewMain, 0.0f, 1.0f, 0.0f);
		}
		else {
			// All remaining selected units have a yellow box.
			Lego_DrawObjectSelectionBox(units[i], viewMain, 1.0f, 1.0f, 0.0f);
		}
	}
}
#pragma optimize("", on)
#ifdef _MSC_VER
#define for if (0) ; else for
#endif

#pragma optimize("", on)
#ifdef _MSC_VER
#define for if (0) ; else for
#endif

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @004248b0>

#pragma optimize("", off)
void __cdecl LegoRR::Lego_DrawObjectSelectionBox(LegoObject* liveObj, Gods98::Viewport* view, real32 r, real32 g, real32 b)
{
	struct {
		Point2F linePts1[8];
		Vector3F wPos;
		Vector3F wFromScreenPos;
		Point2F linePts2[8];
		real32 radius;
		Vector3F crossProdRhs;
		Point2F screenPt2[2];
		Vector4F screenPt;
		Vector3F crossProd;
		Vector3F wDiff;
		real32 sideLength;
	} L;
	L.crossProdRhs.x = 0.0f;
	L.crossProdRhs.y = 1.0f;
	L.crossProdRhs.z = 0.0f;

	if (!LegoObject_IsHidden(liveObj)) {
		if (legoGlobs.flags1 & GAME1_FREEZEINTERFACE) {
			r = r * 0.3f;
			g = g * 0.3f;
			b = b * 0.3f;
		}

		LegoObject_GetPosition(liveObj, &L.wPos.x, &L.wPos.y);
		L.wPos.z = Map3D_GetWorldZ(noinline(Lego_GetMap)(), L.wPos.x, L.wPos.y);
		L.wPos.z = L.wPos.z - StatsObject_GetCollHeight(liveObj) / 2.0f;

		Gods98::Viewport_WorldToScreen(view, (Point2F*)&L.screenPt, &L.wPos);
		if (L.screenPt.x >= 0.0f && L.screenPt.y >= 0.0f &&
			L.screenPt.x <= Gods98::noinline(appWidth)() && L.screenPt.y <= Gods98::noinline(appHeight)())
		{
			L.screenPt.z = 0.0f;
			L.screenPt.w = 1.0f;
			Gods98::Viewport_InverseTransform(view, &L.wFromScreenPos, &L.screenPt);

			Gods98::noinline(Maths_Vector3DSubtract)(&L.wDiff, &L.wPos, &L.wFromScreenPos);
			Gods98::noinline(Maths_Vector3DNormalize)(&L.wDiff);
			Gods98::noinline(Maths_Vector3DCrossProduct)(&L.crossProd, &L.wDiff, &L.crossProdRhs);
			Gods98::noinline(Maths_Vector3DNormalize)(&L.crossProd);
			Gods98::noinline(Maths_Vector3DScale)(&L.crossProd, &L.crossProd, StatsObject_GetPickSphere(liveObj));
			Gods98::noinline(Maths_Vector3DAdd)(&L.wPos, &L.wPos, &L.crossProd);

			Gods98::Viewport_WorldToScreen(view, L.screenPt2, &L.wPos);
			L.sideLength = ((L.radius = Gods98::noinline(Maths_Vector2DDistance)((Point2F*)&L.screenPt, L.screenPt2)) /= 2.5f) / 5.0f + 3.0f;

			L.linePts1[0].x = L.screenPt.x - L.radius;
			L.linePts1[0].y = L.screenPt.y - L.radius + L.sideLength;
			L.linePts2[0].x = L.screenPt.x - L.radius;
			L.linePts2[0].y = L.screenPt.y - L.radius;
			L.linePts1[1].x = L.screenPt.x - L.radius + 1.0f;
			L.linePts1[1].y = L.screenPt.y - L.radius;
			L.linePts2[1].x = L.screenPt.x - L.radius + L.sideLength;
			L.linePts2[1].y = L.screenPt.y - L.radius;

			L.linePts1[2].x = L.screenPt.x + L.radius - L.sideLength;
			L.linePts1[2].y = L.screenPt.y - L.radius;
			L.linePts2[2].x = L.screenPt.x + L.radius;
			L.linePts2[2].y = L.screenPt.y - L.radius;
			L.linePts1[3].x = L.screenPt.x + L.radius;
			L.linePts1[3].y = L.screenPt.y - L.radius + 1.0f;
			L.linePts2[3].x = L.screenPt.x + L.radius;
			L.linePts2[3].y = L.screenPt.y - L.radius + L.sideLength;

			L.linePts1[4].x = L.screenPt.x + L.radius;
			L.linePts1[4].y = L.screenPt.y + L.radius - L.sideLength;
			L.linePts2[4].x = L.screenPt.x + L.radius;
			L.linePts2[4].y = L.screenPt.y + L.radius;
			L.linePts1[5].x = L.screenPt.x + L.radius - 1.0f;
			L.linePts1[5].y = L.screenPt.y + L.radius;
			L.linePts2[5].x = L.screenPt.x + L.radius - L.sideLength;
			L.linePts2[5].y = L.screenPt.y + L.radius;

			L.linePts1[6].x = L.screenPt.x - L.radius + L.sideLength;
			L.linePts1[6].y = L.screenPt.y + L.radius;
			L.linePts2[6].x = L.screenPt.x - L.radius;
			L.linePts2[6].y = L.screenPt.y + L.radius;
			L.linePts1[7].x = L.screenPt.x - L.radius;
			L.linePts1[7].y = L.screenPt.y + L.radius - 1.0f;
			L.linePts2[7].x = L.screenPt.x - L.radius;
			L.linePts2[7].y = L.screenPt.y + L.radius - L.sideLength;

			Gods98::Draw_LineListEx(L.linePts1, L.linePts2, 8, r, g, b, Gods98::DrawEffect::None);

			if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE) && liveObj->customName != nullptr && (uint8)liveObj->customName[0] != 0) {
				Gods98::Font_PrintF(legoGlobs.fontToolTip, (sint32)(L.screenPt.x - L.radius),
									(sint32)(L.screenPt.y - L.radius) - Gods98::Font_GetHeight(legoGlobs.fontToolTip), liveObj->customName);
			}
		}
	}
}
#pragma optimize("", on)

// <LegoRR.exe @00425b40>
bool32 __cdecl LegoRR::Lego_UpdateAll3DSounds(bool32 stopAll)
{
	return LegoObject_RunThroughListsSkipUpgradeParts(Lego_Callback_UpdateObject3DSounds, &stopAll);
}

// <LegoRR.exe @00425b60>
bool32 __cdecl LegoRR::Lego_Callback_UpdateObject3DSounds(LegoObject* liveObj, void* pStopAll)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	if (cont != nullptr) {
		if (!(liveObj->flags4 & LIVEOBJ4_UNK_20000)) {
			// Update drill sound.
			if (*(bool32*)pStopAll) {
				SFX_Sound3D_StopSound(liveObj->drillSoundHandle);
			}
			if (liveObj->flags1 & LIVEOBJ1_DRILLING) {
				liveObj->drillSoundHandle = SFX_Random_PlaySound3DOnContainer(cont, StatsObject_GetDrillSoundType(liveObj, false), true, true, nullptr);
				liveObj->flags4 |= LIVEOBJ4_DRILLSOUNDPLAYING;
			}
		}

		// Update engine sound.
		if (*(bool32*)pStopAll) {
			SFX_Sound3D_StopSound(liveObj->engineSoundHandle);
		}
		const SFX_ID engineSFXID = StatsObject_GetEngineSound(liveObj);
		if (engineSFXID != SFX_NULL) {
			const sint32 engineHandle = SFX_Random_PlaySound3DOnContainer(cont, engineSFXID, true, true, nullptr);
			liveObj->engineSoundHandle = engineHandle;
			liveObj->flags4 |= LIVEOBJ4_ENGINESOUNDPLAYING;
		}
	}
	return false;
}

// <LegoRR.exe @00425c30>
void __cdecl LegoRR::Lego_SetPaused(bool32 toggle, bool32 paused)
{
	if (!(legoGlobs.flags2 & GAME2_LEVELEXITING)) {
		if (toggle) {
			paused = !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE);
		}

		if (paused) {
			if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) {
				Gods98::Sound3D_StopAllSounds();
			}
			legoGlobs.flags1 |= GAME1_FREEZEINTERFACE;
			legoGlobs.flags2 |= GAME2_INMENU;
		}
		else {
			Lego_UpdateAll3DSounds(false);
			SFX_Random_PlaySoundNormal(SFX_AmbientLoop, true);
			legoGlobs.flags1 &= ~GAME1_FREEZEINTERFACE;
			legoGlobs.flags2 &= ~GAME2_INMENU;
		}
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_LockGameSpeed.
void __cdecl LegoRR::noinline(Lego_LockGameSpeed)(bool32 locked)
{
	Lego_LockGameSpeed(locked);
}

// <LegoRR.exe @00425ce0>

void __cdecl LegoRR::Lego_SetGameSpeed(real32 newGameSpeed)
{
	// When game speed is locked, the speed can only be lowered.
	if (newGameSpeed >= legoGlobs.gameSpeed || !gamectrlGlobs.isGameSpeedLocked) {
		((void (__cdecl *)(real32))Front_UpdateSliderGameSpeed)(newGameSpeed);
		legoGlobs.gameSpeed = newGameSpeed;
		if (newGameSpeed < 0.0f) {
			legoGlobs.gameSpeed = 0.0f;
		}
		// Debug mode allows game speeds up to 300%.
		if (legoGlobs.gameSpeed > 3.0f) {
			legoGlobs.gameSpeed = 3.0f;
		}
	}
}

// <LegoRR.exe @00425d50>
void __cdecl LegoRR::Lego_TrackObjectInRadar(LegoObject* liveObj)
{
	Camera_TrackObject(legoGlobs.cameraTrack, liveObj, 2.0f, StatsObject_GetTrackDist(liveObj), 0.7f, 0.01f);
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_IsFirstPersonView.
bool32 __cdecl LegoRR::noinline(Lego_IsFirstPersonView)(void)
{
	return Lego_IsFirstPersonView();
}

// <LegoRR.exe @00425d90>
/// Handles mouse input over the radar map view: drag-panning the camera, tracking objects, and block tooltips.
void __cdecl LegoRR::Lego_HandleRadarInput(void)
{
	// Stock frame layout (0x30): locals at function scope as in the original C, the mouse delta as one
	// Point2F object (it then shares its slot with camPos/blockPos), the tooltip reusing the drag block
	// coordinates, and the radar-centre call with its own pair.
	Lego_Level* level;
	Point2F d;
	Point2F worldPos;
	sint32 bx, by;
	LegoObject* liveObj;
	Point2F objPos;
	sint32 rx, ry;

	if (!(legoGlobs.flags1 & GAME1_RADARON) || !(legoGlobs.flags1 & GAME1_RADAR_MAPVIEW) ||
		(legoGlobs.flags1 & GAME1_MULTISELECTING))
	{
		return;
	}

	// Stock converts the mouse position first and the previous position as unsigned (zero-extended qword).
	d.x = (real32)Gods98::msx() - (real32)(uint32)gamectrlGlobs.msx_Last_1;
	d.y = (real32)Gods98::msy() - (real32)(uint32)gamectrlGlobs.msy_Last_1;
	level = Lego_GetLevel();

	Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);

	if (!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOCAMERA)) {
		gamectrlGlobs.radarDragDistance += std::sqrt(d.x * d.x + d.y * d.y);
	}

	// Drag-panning the camera with the radar.
	if (gamectrlGlobs.mslb_Last_5 && Gods98::mslb() && !(gamectrlGlobs.radarDragDistance < 4.0f)) {
		if (RadarMap_ScreenToWorldBlockPos(level->radarMap, Gods98::msx(), Gods98::msy(), &worldPos, &bx, &by)) {
			Vector3F camPos;
			Camera_GetTopdownPosition(legoGlobs.cameraMain, &camPos);

			// Don't pan past the mouse scroll indent.
			if ((uint32)bx < (uint32)Camera_GetMouseScrollIndent() ||
				(uint32)bx >= (level->map->blockWidth - Camera_GetMouseScrollIndent()))
			{
				worldPos.x = camPos.x;
			}
			if ((uint32)by < (uint32)Camera_GetMouseScrollIndent() ||
				(uint32)by >= (level->map->blockHeight - Camera_GetMouseScrollIndent()))
			{
				worldPos.y = camPos.y;
			}
			if (legoGlobs.viewMode == ViewMode_Top) {
				Camera_SetTopdownPosition(legoGlobs.cameraMain, worldPos.x, worldPos.y);
			}
			Pointer_SetCurrent_IfTimerFinished(Pointer_RadarPan);
			legoGlobs.flags1 |= GAME1_MOUSEBUSY;
		}
	}

	if (RadarMap_InsideRadarScreen(level->radarMap, Gods98::msx(), Gods98::msy()) && Gods98::mslb() && !gamectrlGlobs.mslb_Last_4) {
		gamectrlGlobs.mslb_Last_5 = true;
	}

	if (gamectrlGlobs.radarDragDistance < 4.0f) {
		Point2I blockPos;
		if (RadarMap_TrySelectObject(level->radarMap, Gods98::msx(), Gods98::msy(), &liveObj, &objPos)) {
			if (!Gods98::mslb()) {
				if (gamectrlGlobs.mslb_Last_4) {
					// Clicked on an object: track it.
					if (legoGlobs.viewMode == ViewMode_Top) {
						Camera_SetTopdownPosition(legoGlobs.cameraMain, objPos.x, objPos.y);
					}
					Camera_TrackObject(legoGlobs.cameraTrack, liveObj, 2.0f, StatsObject_GetTrackDist(liveObj), 0.7f, 0.01f);
					legoGlobs.flags1 &= ~GAME1_RADAR_TRACKOBJECTLOST;
				}
				else {
					Pointer_SetCurrent_IfTimerFinished(Pointer_TrackObject);
					ToolTip_SetContent(ToolTip_UnitSelect, "%s", LegoObject_GetLangName(liveObj));
					ToolTip_SetSFX(ToolTip_UnitSelect, LegoObject_GetObjTtSFX(liveObj));
					ToolTip_Activate(ToolTip_UnitSelect);
				}
			}
		}
		else {
			// Stock tests the button state again in each branch (two separate conditions, not nested).
			if (!Gods98::mslb() && gamectrlGlobs.mslb_Last_4) {
				// Clicked on empty space: centre the radar there.
				if (RadarMap_ScreenToWorldBlockPos(level->radarMap, Gods98::msx(), Gods98::msy(), &legoGlobs.radarCenter, &rx, &ry)) {
					legoGlobs.flags1 |= GAME1_RADAR_TRACKOBJECTLOST;
				}
			}
			else if (!Gods98::mslb() && RadarMap_ScreenToWorldBlockPos(level->radarMap, Gods98::msx(), Gods98::msy(), nullptr, &bx, &by)) {
				if (gamectrlGlobs.radarToolTipBlockPos.x == bx && gamectrlGlobs.radarToolTipBlockPos.y == by) {
					// Stock inlines Level_Block_IsSurveyed (bounds tests, then the flag materialised as a value).
					if ((((uint32)bx < (Lego_GetLevel()->width - 1)) && ((uint32)by < (Lego_GetLevel()->height - 1))) ? (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_SURVEYED) : false) {
						blockPos.x = bx; blockPos.y = by;
						Lego_ShowBlockToolTip(&blockPos, false, true, true);
					}
				}
				else {
					gamectrlGlobs.radarToolTipBlockPos.x = bx;
					gamectrlGlobs.radarToolTipBlockPos.y = by;
					ToolTip_Activate(ToolTip_Null);
				}
			}
		}
	}

	if (!Gods98::mslb()) {
		gamectrlGlobs.radarDragDistance = 0.0f;
		gamectrlGlobs.mslb_Last_5 = false;
	}
	gamectrlGlobs.msx_Last_1 = Gods98::msx();
	gamectrlGlobs.msy_Last_1 = Gods98::msy();
	gamectrlGlobs.mslb_Last_4 = Gods98::mslb();
}

VC5_SYMPAD_Y(28, 2094); // restores the symbol counter for the later Game.cpp bodies

// <LegoRR.exe @004261c0>
/// Counts down the slug emerge timer and tries to generate a slug when it expires.
void __cdecl LegoRR::Lego_UpdateSlugEmergeTimer(real32 elapsedGame)
{
	// LegoObject_ID_Count (20) means no slug is defined for this level.
	if (Lego_GetLevel()->Slug != 20) {
		legoGlobs.InitialSlugTime -= elapsedGame;
		if (legoGlobs.InitialSlugTime < 0.0f) {
			if (LegoObject_FindNearestPoweredBuilding(nullptr, false)) {
				LegoObject_TryGenerateSlug(nullptr, Lego_GetLevel()->Slug);
			}
			legoGlobs.InitialSlugTime = Lego_GetLevel()->SlugTime;
		}
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetMouseWorldPosition.
void __cdecl LegoRR::noinline(Lego_GetMouseWorldPosition)(OUT Vector3F* vector)
{
	Lego_GetMouseWorldPosition(vector);
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @00426250>

void __cdecl LegoRR::Lego_DrawRadarMap(void)
{
	Point2F radarCenterPos;
	
	if ((legoGlobs.cameraTrack)->trackObj == nullptr) {
		legoGlobs.flags1 = legoGlobs.flags1 | GAME1_RADAR_TRACKOBJECTLOST;
	}
	if (legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTLOST) {
		radarCenterPos.x = legoGlobs.radarCenter.x;
		radarCenterPos.y = legoGlobs.radarCenter.y;
	}
	else {
		LegoObject_GetPosition((legoGlobs.cameraTrack)->trackObj, &radarCenterPos.x, &radarCenterPos.y);
	}
	RadarMap_SetZoom((legoGlobs.currLevel)->radarMap, legoGlobs.radarZoom);
	RadarMap_Draw((legoGlobs.currLevel)->radarMap, &radarCenterPos);
}

// <LegoRR.exe @004262e0>
/// Sets (or clears when null) the position of the menu "next" button.
void __cdecl LegoRR::Lego_SetMenuNextPosition(OPTIONAL const Point2F* position)
{
	if (position != nullptr) {
		legoGlobs.menuNextPoint = *position;
		legoGlobs.flags2 |= GAME2_MENU_HASNEXT;
	}
	else {
		legoGlobs.flags2 &= ~GAME2_MENU_HASNEXT;
	}
}

// <LegoRR.exe @00426320>
/// Sets (or clears when null) the position of the menu "previous" button.
void __cdecl LegoRR::Lego_SetMenuPreviousPosition(OPTIONAL const Point2F* position)
{
	if (position != nullptr) {
		legoGlobs.menuPrevPoint = *position;
		legoGlobs.flags2 |= GAME2_MENU_HASPREVIOUS;
	}
	else {
		legoGlobs.flags2 &= ~GAME2_MENU_HASPREVIOUS;
	}
}

// <LegoRR.exe @00426360>
/// Sets the message "has next" and camera moving flags.
void __cdecl LegoRR::Lego_SetMessageNextAndCameraMoving(bool32 onFlag40, bool32 onFlag2)
{
	if (onFlag40) legoGlobs.flags2 |= GAME2_MESSAGE_HASNEXT;
	else          legoGlobs.flags2 &= ~GAME2_MESSAGE_HASNEXT;

	if (onFlag2) legoGlobs.flags2 |= GAME2_CAMERAMOVING;
	else         legoGlobs.flags2 &= ~GAME2_CAMERAMOVING;
}

// <LegoRR.exe @004263a0>
/// Sets the message "has repeat" flag.
void __cdecl LegoRR::Lego_SetFlags2_80(bool32 state)
{
	if (state) legoGlobs.flags2 |= GAME2_MESSAGE_HASREPEAT;
	else       legoGlobs.flags2 &= ~GAME2_MESSAGE_HASREPEAT;
}

// <LegoRR.exe @004263c0>
/// Clears the current text message state and its next/repeat buttons.
void __cdecl LegoRR::Lego_ClearTextMessage(void)
{
	sint32 msgPermit = true;
	textGlobs.jankCounter = 0;
	NERPFunc__SetMessagePermit(&msgPermit);
	textGlobs.flashTimer = 0.0f;
	Gods98::TextWindow_Clear(legoGlobs.textOnlyWindow);
	Lego_SetMessageNextAndCameraMoving(false, false);
	Lego_SetFlags2_80(false);
}

// <LegoRR.exe @00426420>
/// Scrolls the topdown camera when the mouse is in the window's scroll border.

void __cdecl LegoRR::Lego_UpdateTopdownCamera(real32 elapsedAbs)
{
	if (legoGlobs.viewMode == ViewMode_Top && !(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOCAMERA)) {
		if (Gods98::msx() >= legoGlobs.MouseScrollBorder && Gods98::msy() >= legoGlobs.MouseScrollBorder &&
			Gods98::msx() <= (Gods98::appWidth() - legoGlobs.MouseScrollBorder) && Gods98::msy() <= (Gods98::appHeight() - legoGlobs.MouseScrollBorder))
		{
			// Mouse isn't in the scroll border region around the window.
			Camera_StopMovement(legoGlobs.cameraMain);
			return;
		}

		Vector3F camWorldPos, mouseWorldPos, dir;
		Camera_GetTopdownWorldPos(legoGlobs.cameraMain, Lego_GetLevel()->map, &camWorldPos);
		Lego_MainView_MouseTransform(Gods98::msx(), Gods98::msy(), &mouseWorldPos.x, &mouseWorldPos.y);
		camWorldPos.z = 0.0f;
		mouseWorldPos.z = 0.0f;
		Gods98::Maths_Vector3DSubtract(&dir, &mouseWorldPos, &camWorldPos);
		Camera_Move(legoGlobs.cameraMain, &dir, elapsedAbs);
	}
}

// Stock passes the Message_PostEvent argument as a plain zero (it shares the register or immediate of the
// other zero arguments), which the Message_Argument union constructor does not reproduce.
typedef void (__cdecl* Lego_HandleWorld_PostEventFn)(LegoRR::Message_Type, LegoRR::LegoObject*, uint32, const Point2I*);
#define Lego_HandleWorld_PostEvent(type, obj, arg, blockPos) ((Lego_HandleWorld_PostEventFn)LegoRR::Message_PostEvent)((type), (obj), (arg), (blockPos))

// Stock inlines Level_Block_IsWall into Lego_HandleWorld (the original defined it inline).
static __inline bool32 Lego_HandleWorld_IsWall(uint32 bx, uint32 by)
{	LegoRR::Lego_Level* level = LegoRR::Lego_GetLevel(); // own level local: width reloaded, not shared (stock)
	if (bx < (level->width - 1) && by < (level->height - 1)) {
		const LegoRR::BlockFlags1 flags1 = blockValue(level, bx, by).flags1;
		return ((flags1 & LegoRR::BLOCK1_WALL) && !(flags1 & LegoRR::BLOCK1_FLOOR));
	}
	return false;
}

static __inline bool32 Lego_HandleWorld_IsSurveyed(uint32 bx, uint32 by)
{
	if (bx < (LegoRR::Lego_GetLevel()->width - 1) && by < (LegoRR::Lego_GetLevel()->height - 1)) {
		return (blockValue(LegoRR::Lego_GetLevel(), bx, by).flags1 & LegoRR::BLOCK1_SURVEYED);
	}
	return false;
}

static __inline uint32 Lego_HandleWorld_Terrain(const Point2I* p) { LegoRR::Lego_Level* level = LegoRR::Lego_GetLevel(); return blockValue(level, p->x, p->y).terrain; } static __inline bool32 Lego_HandleWorld_IsPath(const Point2I* blockPos)
{
	LegoRR::Lego_Level* level = LegoRR::Lego_GetLevel();
	if (blockPos->x >= 0 && blockPos->y >= 0 && blockPos->x < (sint32)level->width && blockPos->y < (sint32)level->height) {
		return (blockValue(level, blockPos->x, blockPos->y).flags1 & LegoRR::BLOCK1_PATH);
	}
	return false;
}

static __inline bool32 Lego_HandleWorld_IsBuilding(uint32 bx, uint32 by, bool32 includeToolStore)
{
	// Level_Block_IsSolidBuilding, inlined as in stock.
	LegoRR::Lego_Level* level = LegoRR::Lego_GetLevel();
	if (includeToolStore) {
		if (((level->blocks[level->width * by + bx].flags1 & LegoRR::BLOCK1_BUILDINGSOLID) == 0) &&
			((level->blocks[level->width * by + bx].flags2 & LegoRR::BLOCK2_TOOLSTORE) == 0))
		{
			return false;
		}
		return true;
	}
	return (level->blocks[level->width * by + bx].flags1 & LegoRR::BLOCK1_BUILDINGSOLID);
}

// <LegoRR.exe @00426520>
/// Handles mouse interaction with the world: panels, radar, messages, object/block selection and commands, and drag selection.
void __cdecl LegoRR::Lego_HandleWorld(real32 elapsedGame, real32 elapsedAbs, bool32 keyDownT, bool32 keyDownR, bool32 keyDownAddSelection)
{
	Lego_Level* level = Lego_GetLevel();
	if (0) ;
	if (0) ;

	// Shared code for telling the selected units to collect an object.

	// VC5 predates lambda syntax. A macro rather than an inline function: stock reloads the object
	// from its stack slot for each call instead of keeping a copy of the argument in a register.
#define collectObject(liveObj, blockPos) { \
		Lego_HandleWorld_PostEvent(Message_UserGoto, nullptr, 0, (blockPos)); \
		AITask_LiveObject_RequestCollectNearby(liveObj); \
		AITask_BoostDuplicateRequests(AITask_Type_Collect, (liveObj), nullptr); \
		Lego_SetPointerSFX(PointerSFX_Okay); \
		Interface_BackToMain(); }

	LegoObject* mouseObj = nullptr;
	bool32 placementUpdated = false; // Building placement was already updated this tick.
	bool32 panelCollision = false;
	bool32 leftReleased = false;
	bool32 rightReleased = false;
	bool32 handled;

	Lego_Block* block; // stock leaves it unset when the mouse misses the map

	legoGlobs.flags2 &= ~GAME2_MOUSE_INSIDEGAMEVIEW;
	SelectPlace_Hide(legoGlobs.selectPlace, true);

	if (!Gods98::mslb() && !Gods98::msrb()) {
		const real32 noButtonsElapsed = gamectrlGlobs.handleWorldNoMouseButtonsElapsed; // stock loads the total first
		gamectrlGlobs.handleWorldNoMouseButtonsElapsed = noButtonsElapsed + elapsedGame;
	}
	else {
		gamectrlGlobs.handleWorldNoMouseButtonsElapsed = 0.0f;
	}

	if (gamectrlGlobs.mslb_Last_0) {
		if (Gods98::mslb()) {
			gamectrlGlobs.mslb_Last_6 = true; // Left button is being held.
		}
		else if (!(legoGlobs.flags1 & GAME1_MULTISELECTING)) {
			leftReleased = true;
		}
	}
	if (!Gods98::mslb()) {
		gamectrlGlobs.mslb_Last_6 = false;
	}
	if (gamectrlGlobs.mslr_Last_0 && !Gods98::msrb()) {
		rightReleased = true;
	}

	// Track how far the mouse has been dragged while holding the left button.
	if (gamectrlGlobs.mslb_Last_6) {
		gamectrlGlobs.pointf_8.x += (real32)std::abs(Gods98::INPUT.diffx);
		gamectrlGlobs.pointf_8.y += (real32)std::abs(Gods98::INPUT.diffy);
	}
	else {
		gamectrlGlobs.pointf_8.y = 0.0f;
		gamectrlGlobs.pointf_8.x = 0.0f;
	}

	HelpWindow_HandleMouse(Gods98::msx(), Gods98::msy(), Gods98::mslb(), gamectrlGlobs.mslb_Last_0, leftReleased, elapsedGame);

	if (legoGlobs.flags1 & GAME1_FREEZEINTERFACE) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);
		legoGlobs.flags1 &= ~(GAME1_MOUSEBUSY|GAME1_MULTISELECTING);
		gamectrlGlobs.mslb_Last_0 = Gods98::mslb();
		gamectrlGlobs.mslr_Last_0 = Gods98::msrb();
		gamectrlGlobs.bool_160 = true;
		return;
	}
	if (gamectrlGlobs.bool_160) {
		// Ignore any mouse state from when the interface was frozen.
		gamectrlGlobs.mslb_Last_0 = false;
		gamectrlGlobs.mslr_Last_0 = false;
		gamectrlGlobs.mslb_Last_6 = false;
		leftReleased = false;
		rightReleased = false;
		gamectrlGlobs.bool_160 = false;
	}

	/// NOTE: Vanilla leaves these uninitialised (they're used for building placement even when the mouse misses the map).
	uint32 mouseBlockX, mouseBlockY;
	Vector3F mouseWorldPos;
	Point2F placePos;
	bool32 hit;
	if (Map3D_GetIntersections(Lego_GetLevel()->map, legoGlobs.viewMain, Gods98::msx(), Gods98::msy(),
							   &mouseBlockX, &mouseBlockY, &mouseWorldPos))
	{
		block = &blockValue(level, mouseBlockX, mouseBlockY);
		hit = true;
		Gods98::Container_SetPosition(legoGlobs.rootLight, nullptr, mouseWorldPos.x, mouseWorldPos.y, mouseWorldPos.z - 250.0f);
		LightEffects_SetDimmerMode(false);
	}
	else {
		hit = false;
		LightEffects_SetDimmerMode(true);
	}

	if (legoGlobs.flags1 & GAME1_LEVELENDING) {
		Lego_UpdateTopdownCamera(elapsedAbs);
		Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);
		legoGlobs.flags1 &= ~(GAME1_MOUSEBUSY|GAME1_MULTISELECTING);
		return;
	}

	{
		const Pointer_Type prevPointer = Pointer_GetCurrentType();
		if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) && Message_AnyUnitSelected()) {
			Pointer_SetCurrent_IfTimerFinished(Pointer_Selected);
		}
		else {
			Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);
		}

		if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) &&
			Panel_CheckCollision(elapsedAbs, Gods98::msx(), Gods98::msy(), Gods98::mslb(), gamectrlGlobs.mslb_Last_0, &panelCollision))
		{
			Lego_UpdateTopdownCamera(elapsedAbs);
			legoGlobs.flags1 |= GAME1_MOUSEBUSY;
			goto end;
		}
		Lego_UpdateTopdownCamera(elapsedAbs);

		if (!(legoGlobs.flags1 & GAME1_MULTISELECTING)) {
			if (Priorities_HandleInput(Gods98::msx(), Gods98::msy(), Gods98::mslb(), gamectrlGlobs.mslb_Last_0, leftReleased)) {
				legoGlobs.flags1 |= GAME1_MOUSEBUSY;
				goto end;
			}
			// (Vanilla also pushes elapsedAbs as an ignored 6th argument here.)
			if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) && !(legoGlobs.flags2 & GAME2_INMENU) &&

				((bool32 (__cdecl*)(uint32, uint32, sint32, sint32, sint32, real32))Interface_DoSomethingWithRenameReplace)(
					Gods98::msx(), Gods98::msy(), Gods98::mslb(), gamectrlGlobs.mslb_Last_0, *(volatile bool32*)&leftReleased, elapsedAbs))

			{
				legoGlobs.flags1 = legoGlobs.flags1 | GAME1_MOUSEBUSY;
				goto end;
			}
			// (Vanilla also pushes rightReleased as an ignored 4th argument here.)

			if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) &&
				((bool32 (__cdecl*)(sint32, sint32, bool32, bool32))Info_HandleMouse)(Gods98::msx(), Gods98::msy(), leftReleased, rightReleased)) {

				legoGlobs.flags1 |= GAME1_MOUSEBUSY;
				if (leftReleased) {
					Lego_SetPointerSFX(PointerSFX_Okay);
				}
				goto end;
			}
		}

		if (legoGlobs.viewMode == ViewMode_FP) {
			legoGlobs.flags1 |= GAME1_MOUSEBUSY;
			goto end;
		}

		if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) && (legoGlobs.flags1 & GAME1_RADARON) &&
			RadarMap_InsideRadarScreen(level->radarMap, Gods98::msx(), Gods98::msy()))
		{
			if (leftReleased) {
				Lego_SetPointerSFX(PointerSFX_Okay);
			}
			if (!(legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTVIEW)) {
				Pointer_SetCurrent_IfTimerFinished(prevPointer);
			}
			goto end;
		}
	}

	// Stock form: the mouse-over-world body is the then-branch and the message buttons are the
	// else-branch (laid out at the end of the function), not a goto target.
	if (!panelCollision) {
	if (!hit) {
		goto end;
	}

	legoGlobs.mouseWorldPos = mouseWorldPos;
	legoGlobs.flags2 |= GAME2_MOUSE_INSIDEGAMEVIEW;
	legoGlobs.mouseBlockPos.x = (sint32)mouseBlockX;
	legoGlobs.mouseBlockPos.y = (sint32)mouseBlockY;

	if ((legoGlobs.flags1 & GAME1_MULTISELECTING) && !(legoGlobs.flags3 & (GAME3_ENCYCLOPEDIA|GAME3_PLACEBUILDING))) {
		goto multiSelect;
	}

	if (legoGlobs.flags3 & GAME3_PLACEBUILDING) {
		placePos.x = mouseWorldPos.x;
		placePos.y = mouseWorldPos.y;
		placementUpdated = true;
		if (!LegoObject_UpdateBuildingPlacement(legoGlobs.placeObjType, legoGlobs.placeObjID, leftReleased, false, &placePos,
												mouseBlockX, mouseBlockY, true, legoGlobs.selectPlace))
		{
			legoGlobs.flags3 &= ~GAME3_PLACEBUILDING;
		}
		if (leftReleased) {
			block->clickCount++;
		}
		goto multiSelect;
	}

	if (LegoObject_DoPickSphereSelection(Gods98::msx(), Gods98::msy(), &mouseObj)) {
		/////////////////////////////////////////////////////////////////////
		// Mouse over an object.

		// Use the vehicle a minifigure is driving, or the object carrying this one.
		if (mouseObj->type == LegoObject_MiniFigure && mouseObj->driveObject != nullptr) {
			mouseObj = mouseObj->driveObject;
		}
		if (mouseObj->carryingThisObject != nullptr) {
			mouseObj = mouseObj->carryingThisObject;
		}

		if (mouseObj->type == LegoObject_Vehicle && Message_AnyUnitSelected() &&
			Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure)
		{
			// Get in a vehicle with the selected minifigure, if it's trained for it.
			LegoObject* vehicleObj = mouseObj;
			LegoObject* primaryObj = Message_GetPrimarySelectedUnit();
			LegoObject_AbilityFlags requiredAbility = ABILITY_FLAG_SAILOR;
			if (StatsObject_GetStatsFlags3(vehicleObj) & STATS3_NEEDSPILOT) {
				requiredAbility = ABILITY_FLAG_PILOT;
			}
			else if (StatsObject_GetStatsFlags1(vehicleObj) & STATS1_CROSSLAND) {
				requiredAbility = ((StatsObject_GetStatsFlags1(vehicleObj) & STATS1_CROSSWATER) ? ABILITY_FLAG_PILOT : ABILITY_FLAG_DRIVER);
			}

			if (primaryObj->abilityFlags & requiredAbility) {
				if (*(volatile bool32*)&leftReleased) {
					AITask_DoFindDriver_Target(vehicleObj);
					Lego_SetPointerSFX(PointerSFX_Okay);
					Interface_BackToMain();
				}
				else {
					Pointer_SetCurrent_IfTimerFinished(Pointer_GetIn);
					goto multiSelect;
				}
			}
			goto multiSelect;
		}

		const GameFlags3 flags3 = legoGlobs.flags3;
		if ((flags3 & GAME3_LEGOMANDIG) || (flags3 & GAME3_VEHICLEDIG)) {
			if (flags3 & GAME3_LEGOMANDIG) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantDig);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantDig);
			}
			Text_DisplayMessage(Text_NoDrill, false, false);
			goto multiSelect;
		}

		if ((flags3 & GAME3_PICKUPOBJECT) || (flags3 & GAME3_LOADVEHICLE)) {
			if (flags3 & GAME3_PICKUPOBJECT) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantPickUp);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantPickUp);
			}

			const LegoObject_Type type = mouseObj->type;
			if (type == LegoObject_Ore || type == LegoObject_PowerCrystal ||
				(type == LegoObject_ElectricFence && !(mouseObj->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE)) ||
				(type == LegoObject_Dynamite && !(mouseObj->flags3 & LIVEOBJ3_UNK_10000)))
			{
				if (Lego_GetCrossTerrainType(Message_GetPrimarySelectedUnit(), mouseBlockX, mouseBlockY, mouseBlockX, mouseBlockY, false)) {
					if (mouseObj->type == LegoObject_Ore) {
						Pointer_SetCurrent_IfTimerFinished(Pointer_PickUpOre);
					}
					else {
						if (legoGlobs.flags3 & GAME3_PICKUPOBJECT) {
							Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManPickUp);
						}
						else {
							Pointer_SetCurrent_IfTimerFinished(Pointer_VehiclePickUp);
						}
					}
					if (*(volatile bool32*)&leftReleased) {
						collectObject(mouseObj, &legoGlobs.mouseBlockPos);
					}
				}
			}
			goto multiSelect;
		}

		if ((flags3 & GAME3_LEGOMANGOTO) || (flags3 & GAME3_VEHICLEGOTO)) {
			if (flags3 & GAME3_LEGOMANGOTO) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantGo);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantGo);
			}
			goto multiSelect;
		}

		if (flags3 & GAME3_ENCYCLOPEDIA) {
			legoGlobs.flags1 |= GAME1_MOUSEBUSY;
			Pointer_SetCurrent_IfTimerFinished(Pointer_Help);
			Text_DisplayMessage(Text_Encyclopedia, false, false);
			if (leftReleased) {
				Lego_SetPointerSFX(PointerSFX_Okay);
				Encyclopedia_SelectObject(mouseObj);
			}
			goto multiSelect;
		}

		if (!LegoObject_IsActive(mouseObj, true)) {
			goto multiSelect;
		}

		Pointer_SetCurrent_IfTimerFinished(Pointer_Selected);
		if (!gamectrlGlobs.mslb_Last_6) {
			Lego_ShowObjectToolTip(mouseObj);
		}

		// Stock form: the click branch first, the hover branch as its else.
		if (leftReleased) {
			// Clicked on the object.
			if (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOOBJECTS) {
				goto notOkaySFX;
			}
			if (NERPFunc__GetTutorialFlags(nullptr) != TUTORIAL_FLAG_NONE && !mouseObj->bool_3f8) {
				goto notOkaySFX;
			}
			if (!Interface_IsObjectAllowedInTutorial(mouseObj->type, mouseObj->id)) {
				goto multiSelect;
			}
			if (mouseObj->flags2 & LIVEOBJ2_THROWN) {
				goto multiSelect;
			}
			{
				const LegoObject_Type type = mouseObj->type;
				if (type == LegoObject_Vehicle && (mouseObj->flags1 & LIVEOBJ1_CLEARING)) {
					goto multiSelect;
				}
				if ((legoGlobs.flags1 & GAME1_LASERTRACKER) && !(mouseObj->flags4 & LIVEOBJ4_LASERTRACKERMODE)) {
					goto multiSelect;
				}

				if (type == LegoObject_Vehicle || type == LegoObject_Building || type == LegoObject_MiniFigure ||
					(type == LegoObject_ElectricFence && (mouseObj->flags2 & LIVEOBJ2_ACTIVEELECTRICFENCE)))
				{
					Lego_SetPointerSFX(PointerSFX_Okay);
					if (!keyDownAddSelection) {
						Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					}
					if (keyDownAddSelection) {
						if (Message_IsUnitSelected(mouseObj, nullptr)) {
							goto multiSelect;
						}
					}
					Lego_HandleWorld_PostEvent(Message_Select, mouseObj, 0, nullptr);
					Lego_HandleWorld_PostEvent(Message_ReduceSelection, nullptr, 0, nullptr);
				}
				else if (type == LegoObject_PowerCrystal || type == LegoObject_Ore) {
					LegoObject* primaryObj = Message_GetPrimarySelectedUnit();
					if (primaryObj != nullptr) {
						Point2I objBlockPos;
						LegoObject_GetBlockPos(mouseObj, &objBlockPos.x, &objBlockPos.y);
						if (Lego_GetCrossTerrainType(primaryObj, objBlockPos.x, objBlockPos.y, objBlockPos.x, objBlockPos.y, false)) {
							collectObject(mouseObj, &objBlockPos);
						}
					}
				}
				else {
					Lego_SetPointerSFX(PointerSFX_NotOkay);
				}
			}
		}
		else {
			// Show pickup pointers when hovering over crystals and ore.
			LegoObject* primaryObj = Message_GetPrimarySelectedUnit();
			if (primaryObj != nullptr && (mouseObj->type == LegoObject_PowerCrystal || mouseObj->type == LegoObject_Ore)) {
				Point2I objBlockPos;
				LegoObject_GetBlockPos(mouseObj, &objBlockPos.x, &objBlockPos.y);
				if (Lego_GetCrossTerrainType(primaryObj, objBlockPos.x, objBlockPos.y, objBlockPos.x, objBlockPos.y, false)) {
					if (mouseObj->type == LegoObject_Ore) {
						Pointer_SetCurrent_IfTimerFinished(Pointer_PickUpOre);
						goto multiSelect;
					}
					else if (primaryObj->type == LegoObject_MiniFigure) {
						Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManPickUp);
						goto multiSelect;
					}
					else if (primaryObj->type == LegoObject_Vehicle) {
						Pointer_SetCurrent_IfTimerFinished(Pointer_VehiclePickUp);
						goto multiSelect;
					}
				}
			}
		}
		goto multiSelect;
	}

	/////////////////////////////////////////////////////////////////////
	// Mouse over a block.

	if (legoGlobs.flags1 & GAME1_LASERTRACKER) {
		if (Lego_HandleWorld_IsWall(mouseBlockX, mouseBlockY)) {
			Level_SetPointer_FromSurfaceType((Lego_SurfaceType)block->terrain);
		}
		goto multiSelect;
	}

	if (*(volatile bool32*)&leftReleased) {
		block->clickCount++;
	}

	{
		const GameFlags3 flags3 = legoGlobs.flags3;
		if ((flags3 & GAME3_PICKUPOBJECT) || (flags3 & GAME3_LOADVEHICLE)) {
			if (flags3 & GAME3_PICKUPOBJECT) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantPickUp);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantPickUp);
			}
			goto multiSelect;
		}

		if ((flags3 & GAME3_LEGOMANDIG) || (flags3 & GAME3_VEHICLEDIG)) {
			if (flags3 & GAME3_LEGOMANDIG) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantDig);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantDig);
			}
			Text_DisplayMessage(Text_NoDrill, false, false);
			if (legoGlobs.flags1 & GAME1_VERTEXMODE) {
				// Unused vertex dig mode (SingleWidthDig).
				if (block->predug == Lego_PredugType_Cavern_Exposed ||
					(Message_AnyUnitSelected() && !Level_AnySelectedUnitCanDrill(mouseBlockX, mouseBlockY, true)))
				{
					legoGlobs.digVertexShowPointer = false;
				}
				else {
					legoGlobs.digVertexBlockPos.x = mouseBlockX;
					legoGlobs.digVertexBlockPos.y = mouseBlockY;
					legoGlobs.digVertexShowPointer = true;
					if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
						AITask_DoDig_AtBlockPos(&legoGlobs.mouseBlockPos, true, true);
						Lego_SetPointerSFX(PointerSFX_Okay);
						Interface_BackToMain();
					}
				}
			}
			else if (!(block->flags1 & BLOCK1_FLOOR) && block->terrain != Lego_SurfaceType_Immovable &&
					 block->terrain != Lego_SurfaceType_Lake && block->terrain != Lego_SurfaceType_RechargeSeam &&
					 !(block->flags1 & BLOCK1_INCORNER) &&
					 (!Message_AnyUnitSelected() || Level_AnySelectedUnitCanDrill(mouseBlockX, mouseBlockY, false)))
			{
				if (legoGlobs.flags3 & GAME3_LEGOMANDIG) {
					Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManDig);
				}
				else {
					Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleDig);
				}
				Text_DisplayMessage(Text_Drill, false, false);
				if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					AITask_DoDig_AtBlockPos(&legoGlobs.mouseBlockPos, false, true);
					Lego_SetPointerSFX(PointerSFX_Okay);
					Interface_BackToMain();
				}
			}
			goto multiSelect;
		}

		if ((flags3 & GAME3_LEGOMANGOTO) || (flags3 & GAME3_VEHICLEGOTO)) {
			if (flags3 & GAME3_LEGOMANGOTO) {
				Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantGo);
			}
			else {
				Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantGo);
			}
			if ((block->flags1 & BLOCK1_FLOOR) && Message_AnyUnitSelected() &&
				Lego_GetCrossTerrainType(Message_GetPrimarySelectedUnit(), mouseBlockX, mouseBlockY, mouseBlockX, mouseBlockY, false))
			{
				if (legoGlobs.flags3 & GAME3_LEGOMANGOTO) {
					Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManGo);
				}
				else {
					Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleGo);
				}
				Text_DisplayMessage(Text_Walk, false, false);
				if (*(volatile bool32*)&leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_HandleWorld_PostEvent(Message_UserGoto, nullptr, 0, &legoGlobs.mouseBlockPos);
					Lego_SetPointerSFX(PointerSFX_Okay);
					Interface_BackToMain();
				}
			}
			goto multiSelect;
		}

		if (flags3 & GAME3_ENCYCLOPEDIA) {
			legoGlobs.flags1 |= GAME1_MOUSEBUSY;
			Pointer_SetCurrent_IfTimerFinished(Pointer_CantHelp);
			Text_DisplayMessage(Text_Encyclopedia, false, false);
			if (leftReleased) {
				Lego_SetPointerSFX(PointerSFX_NotOkay);
			}
			goto multiSelect;
		}
	}

	if (!Lego_HandleWorld_IsSurveyed(mouseBlockX, mouseBlockY)) {
		if (leftReleased) {
			Lego_SetPointerSFX(PointerSFX_NotOkay);
		}
		goto multiSelect;
	}

	if (Lego_HandleWorld_IsWall(mouseBlockX, mouseBlockY) &&
		(Lego_HandleWorld_Terrain(&legoGlobs.mouseBlockPos) == Lego_SurfaceType_Immovable ||
		 Lego_HandleWorld_Terrain(&legoGlobs.mouseBlockPos) == Lego_SurfaceType_RechargeSeam))
	{
		// Undiggable wall.
		if (!(block->flags1 & BLOCK1_FLOOR)) {
			Level_SetPointer_FromSurfaceType((Lego_SurfaceType)block->terrain);
		}
		if (!gamectrlGlobs.mslb_Last_6) {
			Lego_ShowBlockToolTip(&legoGlobs.mouseBlockPos, true, true, false);
		}
		if (leftReleased) {
			Lego_SetPointerSFX(PointerSFX_NotOkay_ImmovableRock);
		}
		goto multiSelect;
	}

	{
		if (0) { }
		if (0) { }
		if (0) { }
		if (0) { }
		handled = false;

		if (!(block->flags1 & BLOCK1_FLOOR)) {
			Level_SetPointer_FromSurfaceType((Lego_SurfaceType)block->terrain);
		}
		if (!gamectrlGlobs.mslb_Last_6) {
			Lego_ShowBlockToolTip(&legoGlobs.mouseBlockPos, true, true, false);
		}

		if (Message_AnyUnitSelected()) {
			if (legoGlobs.flags1 & GAME1_VERTEXMODE) {
				// Unused vertex dig mode (SingleWidthDig).
				if (block->predug == Lego_PredugType_Cavern_Exposed ||
					!Level_AnySelectedUnitCanDrill(mouseBlockX, mouseBlockY, true))
				{
					legoGlobs.digVertexShowPointer = false;
				}
				else {
					handled = true;
					legoGlobs.digVertexBlockPos.x = mouseBlockX;
					legoGlobs.digVertexShowPointer = true;
					legoGlobs.digVertexBlockPos.y = mouseBlockY;
					if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
						AITask_DoDig_AtBlockPos(&legoGlobs.mouseBlockPos, true, true);
						Lego_SetPointerSFX(PointerSFX_Okay);
						Interface_BackToMain();
					}
				}
			}
			else if (!(block->flags1 & BLOCK1_FLOOR) && Level_AnySelectedUnitCanDrill(mouseBlockX, mouseBlockY, false)) {
				// Drill the wall with the selected units.
				if (Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure) {
					Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManCantDig);
				}
				else {
					Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleCantDig);
				}
				Text_DisplayMessage(Text_NoDrill, false, false);
				if (block->terrain != Lego_SurfaceType_Immovable && block->terrain != Lego_SurfaceType_Lake &&
					block->terrain != Lego_SurfaceType_RechargeSeam && !(block->flags1 & BLOCK1_INCORNER))
				{
					handled = true;
					if (Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure) {
						Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManDig);
					}
					else {
						Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleDig);
					}
					Text_DisplayMessage(Text_Drill, false, false);
					if (*(volatile bool32*)&leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
						AITask_DoDig_AtBlockPos(&legoGlobs.mouseBlockPos, false, true);
						AITask_BoostDuplicateRequests(AITask_Type_Dig, nullptr, &legoGlobs.mouseBlockPos);
						Lego_SetPointerSFX(PointerSFX_Okay);
						Interface_BackToMain();
					}
				}
			}

			if (!handled && (block->flags1 & BLOCK1_FLOOR)) {
				if (!Lego_HandleWorld_IsBuilding(mouseBlockX, mouseBlockY, true) && !(block->flags2 & BLOCK2_SLUGHOLE_EXPOSED)) {
					if (!(block->flags1 & BLOCK1_CLEARED)) {
						// Clear rubble with the selected units.
						if (StatsObject_GetStatsFlags1(Message_GetPrimarySelectedUnit()) & STATS1_CANCLEARRUBBLE) {
							if (Lego_GetCrossTerrainType(Message_GetPrimarySelectedUnit(), mouseBlockX, mouseBlockY, mouseBlockX, mouseBlockY, false)) {
								handled = true;
								if (Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure) {
									Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManClear);
								}
								else {
									Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleClear);
								}
								if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
									Lego_HandleWorld_PostEvent(Message_UserGoto, nullptr, 0, &legoGlobs.mouseBlockPos);
									AITask_BoostDuplicateRequests(AITask_Type_Clear, nullptr, &legoGlobs.mouseBlockPos);
									Lego_SetPointerSFX(PointerSFX_Okay);
									Interface_BackToMain();
								}
							}
						}
					}
					// Walk to the block with the selected units (jump-threaded with the handled test, as stock).
					if (!handled && Lego_GetCrossTerrainType(Message_GetPrimarySelectedUnit(), mouseBlockX, mouseBlockY, mouseBlockX, mouseBlockY, false)) {
						handled = true;
						if (Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure) {
							Pointer_SetCurrent_IfTimerFinished(Pointer_LegoManGo);
						}
						else {
							Pointer_SetCurrent_IfTimerFinished(Pointer_VehicleGo);
						}
						Text_DisplayMessage(Text_Walk, false, false);
						if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
							Lego_HandleWorld_PostEvent(Message_UserGoto, nullptr, 0, &legoGlobs.mouseBlockPos);
							Lego_SetPointerSFX(PointerSFX_Okay);
							Interface_BackToMain();
						}
					}
				}
			}
		}

		if (handled) {
			goto multiSelect;
		}

		// Open a block menu.
		if (Lego_HandleWorld_IsBuilding(mouseBlockX, mouseBlockY, true) || block->terrain == Lego_SurfaceType_Lava || block->terrain == Lego_SurfaceType_Lake ||
			(block->flags2 & BLOCK2_SLUGHOLE_EXPOSED)) {
		}
		else if (!handled && block->flags1 & BLOCK1_FLOOR) {
			// Erosion menu.
			if (!handled && blockValue(legoGlobs.currLevel, legoGlobs.mouseBlockPos.x, legoGlobs.mouseBlockPos.y).flags1 & BLOCK1_ERODEACTIVE) {
				handled = true;
				if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					Lego_SetPointerSFX(PointerSFX_Okay_Floor);
					Interface_OpenMenu(Interface_Menu_Erode, &legoGlobs.mouseBlockPos);
				}
			}

			/// NOTE: Building path tiles only suppress the later menus (and play NotOkay), without setting `handled`.
			if (!handled && (block->flags1 & BLOCK1_BUILDINGPATH)) {
				handled = true;
				if (leftReleased) {
					Lego_SetPointerSFX(PointerSFX_NotOkay);
				}
			}

			// Construction menu (foundations and layed paths).
			if (((block->flags1 & BLOCK1_FOUNDATION) || (blockValue(Lego_GetLevel(), legoGlobs.mouseBlockPos.x, legoGlobs.mouseBlockPos.y).flags1 & BLOCK1_LAYEDPATH)) &&
				!(blockValue(Lego_GetLevel(), legoGlobs.mouseBlockPos.x, legoGlobs.mouseBlockPos.y).flags1 & BLOCK1_BUILDINGPATH) && !Lego_HandleWorld_IsPath(&legoGlobs.mouseBlockPos))
			{
				keyDownT = leftReleased;
				handled = true;
				if (keyDownT && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_SetPointerSFX(PointerSFX_Okay_Floor);
					Interface_OpenMenu(Interface_Menu_Construction, &legoGlobs.mouseBlockPos);
				}
			}
			else {
				keyDownT = leftReleased;
			}

			// Ground menu (paths).
			if (!handled && ((blockValue(Lego_GetLevel(), legoGlobs.mouseBlockPos.x, legoGlobs.mouseBlockPos.y).flags1 & BLOCK1_LAYEDPATH) || Lego_HandleWorld_IsPath(&legoGlobs.mouseBlockPos))) {
				handled = true;
				if (keyDownT && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					Lego_SetPointerSFX(PointerSFX_Okay_Floor);
					Interface_OpenMenu(Interface_Menu_Ground, &legoGlobs.mouseBlockPos);
				}
			}
			if (!handled) {
				// Ground menu (cleared floor).
				if (block->flags1 & BLOCK1_CLEARED) {
					handled = true;
					if (keyDownT && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
						Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
						Lego_SetPointerSFX(PointerSFX_Okay_Floor);
						Interface_OpenMenu(Interface_Menu_Ground, &legoGlobs.mouseBlockPos);
					}
				}
			}
			if (handled) {
				goto multiSelect;
			}

			// Rubble menu.
			if (!(block->flags1 & BLOCK1_CLEARED)) {
				handled = true;
				if (keyDownT && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					Lego_SetPointerSFX(PointerSFX_Okay_Floor);
					Interface_OpenMenu(Interface_Menu_Rubble, &legoGlobs.mouseBlockPos);
				}
			}
		}
		else {
			// Wall menu.
			if (block->terrain != Lego_SurfaceType_Immovable && !(block->flags1 & BLOCK1_INCORNER)) {
				handled = true;
				if (leftReleased && !Level_BlockPointerCheck(&legoGlobs.mouseBlockPos)) {
					Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					Lego_SetPointerSFX(PointerSFX_Okay_Wall);
					Interface_OpenMenu(Interface_Menu_Wall, &legoGlobs.mouseBlockPos);
				}
			}
		}
		if (handled) {
			goto multiSelect;
		}
	}

notOkayIfReleased:
	if (!leftReleased) {
		goto multiSelect;
	}
notOkaySFX:
	Lego_SetPointerSFX(PointerSFX_NotOkay);
	goto multiSelect;

multiSelect:
	// Drag selection box.
	if (!(legoGlobs.flags3 & GAME3_PLACEBUILDING) && !(legoGlobs.flags1 & GAME1_LASERTRACKER) &&
		!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOMULTISELECT))
	{
		if (!Gods98::mslb()) {
			if (legoGlobs.flags1 & GAME1_MULTISELECTING) {
				// Finished dragging, select all units in the box.
				const Point2F dragEnd = { (real32)Gods98::msx(), (real32)Gods98::msy() };
				if (!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOOBJECTS)) {
					if (!keyDownAddSelection) {
						Lego_HandleWorld_PostEvent(Message_ClearSelection, nullptr, 0, nullptr);
					}
					Point2F dragStart;
					Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, &dragStart, &legoGlobs.vectorDragStartUnk_a4);
					LegoObject_DoDragSelection(legoGlobs.viewMain, &dragStart, &dragEnd);
					Lego_SetPointerSFX(PointerSFX_Okay);
				}
			}
			else {
				legoGlobs.vectorDragStartUnk_a4 = mouseWorldPos;
			}
			legoGlobs.float_b0 = (real32)mouseBlockX;
			legoGlobs.float_b4 = (real32)mouseBlockY;
		}

		if (gamectrlGlobs.mslb_Last_6 && !(legoGlobs.flags2 & GAME2_NOMULTISELECT) && !(legoGlobs.flags1 & GAME1_MOUSEBUSY)) {
			if (!(legoGlobs.flags1 & GAME1_MULTISELECTING) &&
				::sqrtf(gamectrlGlobs.pointf_8.x * gamectrlGlobs.pointf_8.x + gamectrlGlobs.pointf_8.y * gamectrlGlobs.pointf_8.y) > 10.0f)
			{
				legoGlobs.flags1 |= GAME1_MULTISELECTING;
			}
			legoGlobs.float_b8 = (real32)mouseBlockX;
			legoGlobs.float_bc = (real32)mouseBlockY;
		}
	}

	if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
		Lego_HandleWorldDebugKeys(mouseBlockX, mouseBlockY, mouseObj, gamectrlGlobs.handleWorldNoMouseButtonsElapsed);
	}
	}
	else
	{
		// The mouse is over the message panel: handle the next/repeat message buttons.
		bool32 buttonUsed = false;
		Gods98::Image* nextImage = legoGlobs.NextButtonImage;
		if (nextImage != nullptr && (legoGlobs.flags2 & GAME2_MESSAGE_HASNEXT)) {
			const uint32 imageWidth = nextImage->width;
			const uint32 imageHeight = nextImage->height;
			real32 mouseX, mouseY;
			{
				if ((mouseX = (real32)Gods98::msx()) > legoGlobs.NextButtonPos.x &&
					(mouseY = (real32)Gods98::msy()) > legoGlobs.NextButtonPos.y &&
					mouseX < ((real32)imageWidth + legoGlobs.NextButtonPos.x) &&
					mouseY < ((real32)imageHeight + legoGlobs.NextButtonPos.y))
				{
					ToolTip_Activate(ToolTip_NextMessage);
					if (leftReleased) {
						NERPsRuntime_AdvanceMessage();
						buttonUsed = true;
					}
				}
			}
		}

		Gods98::Image* repeatImage = legoGlobs.RepeatButtonImage;
		if (repeatImage != nullptr && (legoGlobs.flags2 & GAME2_MESSAGE_HASREPEAT)) {
			const uint32 imageWidth = repeatImage->width;
			const uint32 imageHeight = repeatImage->height;
			real32 mouseX, mouseY;
			{
				if ((mouseX = (real32)Gods98::msx()) > legoGlobs.RepeatButtonPos.x &&
					(mouseY = (real32)Gods98::msy()) > legoGlobs.RepeatButtonPos.y &&
					mouseX < ((real32)imageWidth + legoGlobs.RepeatButtonPos.x) &&
					mouseY < ((real32)imageHeight + legoGlobs.RepeatButtonPos.y))
				{
					ToolTip_Activate(ToolTip_PreviousMessage);
					if (!leftReleased) {
						goto end;
					}
					NERPsRuntime_RepeatMessage();
					buttonUsed = true;
				}
			}
		}

		if (leftReleased && !buttonUsed) {
			Lego_SetPointerSFX(PointerSFX_NotOkay);
		}
	}

end:
	if (!placementUpdated && (legoGlobs.flags3 & GAME3_PLACEBUILDING)) {
		if (!LegoObject_UpdateBuildingPlacement(legoGlobs.placeObjType, legoGlobs.placeObjID, leftReleased, rightReleased, nullptr,
												mouseBlockX, mouseBlockY, false, legoGlobs.selectPlace))
		{
			legoGlobs.flags3 &= ~GAME3_PLACEBUILDING;
		}
	}
	if (!gamectrlGlobs.mslb_Last_6) {
		legoGlobs.flags1 &= ~(GAME1_MOUSEBUSY|GAME1_MULTISELECTING);
	}
	gamectrlGlobs.mslb_Last_0 = Gods98::mslb();
	gamectrlGlobs.mslr_Last_0 = Gods98::msrb();
}

#undef collectObject

// <LegoRR.exe @00427e00>
/// Loads the ToolTipInfo text labels (health, energy, crystals, etc.).
void __cdecl LegoRR::Lego_LoadToolTipInfos(const Gods98::Config* config, const char* gameName)
{
	// gameName is unused, legoGlobs.gameName is used instead.
	legoGlobs.langHealth_toolTip      = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "HealthText"));
	legoGlobs.langEnergy_toolTip      = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "EnergyText"));
	legoGlobs.langCrystals_toolTip    = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "CrystalsText"));
	legoGlobs.langOre_toolTip         = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "OreText"));
	legoGlobs.langStuds_toolTip       = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "StudsText"));
	legoGlobs.langTools_toolTip       = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "ToolsText"));
	legoGlobs.langCarryObject_toolTip = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "CarryObjectText"));
	legoGlobs.langDrivenBy_toolTip    = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "DrivenByText"));
	legoGlobs.langOreRequired_toolTip = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, "ToolTipInfo", "OreRequiredText"));
}

// <LegoRR.exe @00427f80>
/// Loads the display names of upgrade levels (UpgradeNames::Level<N>).
void __cdecl LegoRR::Lego_LoadUpgradeNames(const Gods98::Config* config)
{
	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "UpgradeNames"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (::_strnicmp("Level", prop->itemName, std::strlen("Level")) == 0) {
			const uint32 level = (uint32)std::atoi(prop->itemName + std::strlen("Level"));
			if (level < OBJECT_MAXLEVELS) {
				legoGlobs.langUpgradeLevel_name[level] = Gods98::Util_StrCpy(prop->dataString);
			}
		}
	}
}

// <LegoRR.exe @00428020>

// Stock body: the whole tooltip is built here (no Lego_PrepareObjectToolTip helper, no debug text).
void __cdecl LegoRR::Lego_ShowObjectToolTip(LegoObject* liveObj)
{
	char buffText[256];
	char buffVal[128];
	uint32 i;

	if (LegoObject_GetLangName(liveObj) != nullptr && std::strlen(LegoObject_GetLangName(liveObj)) != 0) {
		if (gamectrlGlobs.toolTipObject != liveObj) {
			gamectrlGlobs.toolTipObject = liveObj;
			return;
		}

		if (liveObj->customName != nullptr && liveObj->customName[0] == '\0') {
			LegoObject_SetCustomName(liveObj, nullptr);
		}
		if (liveObj->customName != nullptr) std::strcpy(buffText, liveObj->customName);
		else std::strcpy(buffText, LegoObject_GetLangName(liveObj));

		if (liveObj->type == LegoObject_Building && legoGlobs.langUpgradeLevel_name[liveObj->objLevel] != nullptr) {
			std::sprintf(buffVal, " (%s)", legoGlobs.langUpgradeLevel_name[liveObj->objLevel]);
			std::strcat(buffText, buffVal);
		}

		if ((liveObj->flags3 & LIVEOBJ3_CANDAMAGE) && DamageText_CanShow(liveObj) &&
			liveObj->type != LegoObject_MiniFigure && liveObj->type != LegoObject_RockMonster)
		{
			std::sprintf(buffVal, "\n%s: %i", legoGlobs.langEnergy_toolTip,
						 (liveObj->health < 0.0f) ? 0 : (sint32)liveObj->health);
			std::strcat(buffText, buffVal);
		}

		if (liveObj->type == LegoObject_Vehicle && liveObj->driveObject != nullptr &&
			liveObj->driveObject->customName != nullptr && liveObj->driveObject->customName[0] != '\0' &&
			legoGlobs.langDrivenBy_toolTip != nullptr)
		{
			std::sprintf(buffVal, "\n%s: %s", legoGlobs.langDrivenBy_toolTip, liveObj->driveObject->customName);
			std::strcat(buffText, buffVal);
		}

		ToolTip_SetContent(ToolTip_UnitSelect, buffText);
		ToolTip_SetSFX(ToolTip_UnitSelect, LegoObject_GetObjTtSFX(liveObj));

		if (liveObj->type == LegoObject_MiniFigure) {
			for (i = 0; i < liveObj->numCarriedTools; i++) {
				const LegoObject_ToolType toolType = liveObj->carriedTools[i];
				if (objectGlobs.ToolTipIcons_Tools[toolType] != nullptr) {
					ToolTip_AddIcon(ToolTip_UnitSelect, objectGlobs.ToolTipIcons_Tools[toolType]);
				}
			}
			for (; i < StatsObject_GetNumOfToolsCanCarry(liveObj); i++) {
				if (objectGlobs.ToolTipIcon_Blank != nullptr) {
					ToolTip_AddIcon(ToolTip_UnitSelect, objectGlobs.ToolTipIcon_Blank);
				}
			}

			if (liveObj->abilityFlags != ABILITY_FLAG_NONE) {
				ToolTip_AddIcon(ToolTip_UnitSelect, nullptr);

				for (i = 0; i < LegoObject_AbilityType_Count; i++) {
					if (liveObj->abilityFlags & (1 << i)) {
						if (objectGlobs.ToolTipIcons_Abilities[i] != nullptr) {
							ToolTip_AddIcon(ToolTip_UnitSelect, objectGlobs.ToolTipIcons_Abilities[i]);
						}
					}
					else if (objectGlobs.ToolTipIcon_Blank != nullptr) {
						ToolTip_AddIcon(ToolTip_UnitSelect, objectGlobs.ToolTipIcon_Blank);
					}
				}
			}
		}

		ToolTip_Activate(ToolTip_UnitSelect);
	}
}

namespace LegoRR {
static __inline bool32 Level_Block_IsSolidBuilding_Inline(uint32 bx, uint32 by, bool32 includeToolStore)
{
	Lego_Level* level = Lego_GetLevel();
	if (includeToolStore) {
		if (((level->blocks[level->width * by + bx].flags1 & BLOCK1_BUILDINGSOLID) == 0) &&
			((level->blocks[level->width * by + bx].flags2 & BLOCK2_TOOLSTORE) == 0))
		{
			return false;
		}
		return true;
	}
	return (level->blocks[level->width * by + bx].flags1 & BLOCK1_BUILDINGSOLID);
}
}
// Level_Block_IsPath as stock inlines it in Lego_ShowBlockToolTip: a conditional expression on a `level`
// local that the caller loads just before (an inline function or Lego_GetLevel() per use gives other registers).
#define Level_Block_IsPath_Macro(level, bx, by) \
	(((bx) >= 0 && (by) >= 0 && (bx) < (sint32)(level)->width && (by) < (sint32)(level)->height) ? \
	 (blockValue((level), (bx), (by)).flags1 & LegoRR::BLOCK1_PATH) : 0)
// <LegoRR.exe @00428330>
// Stock body: construction and map-block tooltips are built here (no Lego_Prepare*ToolTip helpers, no debug text).
void __cdecl LegoRR::Lego_ShowBlockToolTip(const Point2I* blockPos, bool32 showConstruction, bool32 playSound, bool32 showCavern)
{
	char buffText[128];
	char buffVal[128];
	Lego_Block* block = &blockValue(Lego_GetLevel(), blockPos->x, blockPos->y);
	const char* name;
	SFX_ID sfx;
	bool32 show;
	Lego_Level* level;

	// Stock form: one shared reset block, entered from the x test and falling out of the y test.
	if (s_ShowBlockToolTip_MousePos.x != blockPos->x) goto resetMousePos;
	if (s_ShowBlockToolTip_MousePos.y != blockPos->y) {
	resetMousePos:
		s_ShowBlockToolTip_MousePos = *blockPos;
		return;
	}

	if ((block->flags1 & BLOCK1_FOUNDATION) && !Level_Block_IsSolidBuilding_Inline(blockPos->x, blockPos->y, true) &&
		!(block->flags1 & BLOCK1_BUILDINGPATH))
	{
		Construction_Zone* construct = block->construct;
		bool32 useStuds = (construct->flags & CONSTRUCTION_FLAG_USESTUDS);

		std::strcpy(buffText, Object_GetLangName(LegoObject_Building, construct->objID));

		if (showConstruction) {
			// Studs progress as an 8-byte struct: .x stays in memory and .y is promoted to a register, so the struct
			// keeps both halves and leaves stock's never-accessed frame hole (frame 0x110 as stock).
			Point2U oreProgress; // the same split shape for ore: packs the FOUNDATION temp below oreCost as stock
			Point2U studsProgress;
			uint32 crystals = Construction_Zone_CountOfResourcePlaced(construct, LegoObject_PowerCrystal, (LegoObject_ID)0);
			uint32 crystalsCost = Stats_GetCostCrystal(LegoObject_Building, construct->objID, 0);
			oreProgress.x = Construction_Zone_CountOfResourcePlaced(construct, LegoObject_Ore, (LegoObject_ID)0);
			oreProgress.y = Stats_GetCostOre(LegoObject_Building, construct->objID, 0);
			studsProgress.x = Construction_Zone_CountOfResourcePlaced(construct, LegoObject_Ore, (LegoObject_ID)1);
			studsProgress.y = Stats_GetCostRefinedOre(LegoObject_Building, construct->objID, 0);

			if (crystalsCost != 0) {
				std::sprintf(buffVal, "\n%s: %i/%i", legoGlobs.langCrystals_toolTip, crystals, crystalsCost);
				std::strcat(buffText, buffVal);
			}
			if (useStuds) {
				if (studsProgress.y != 0) {
					std::sprintf(buffVal, "\n%s: %i/%i", legoGlobs.langStuds_toolTip, studsProgress.x, studsProgress.y);
					std::strcat(buffText, buffVal);
				}
			}
			else if (oreProgress.y != 0) {
				std::sprintf(buffVal, "\n%s: %i/%i", legoGlobs.langOre_toolTip, oreProgress.x, oreProgress.y);
				std::strcat(buffText, buffVal);
			}
		}

		ToolTip_SetContent(ToolTip_Construction, buffText);
		ToolTip_SetSFX(ToolTip_Construction, SFX_NULL);
		ToolTip_Activate(ToolTip_Construction);
		return;
	}

	level = Lego_GetLevel();
	show = false;
	if (block->flags1 & BLOCK1_FLOOR) {
		if (block->flags1 & BLOCK1_ERODEACTIVE) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Tunnel);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Tunnel);
			show = true;
		}
		else if (!(block->flags1 & BLOCK1_CLEARED)) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Rubble);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Rubble);
			show = true;
		}
		else if (block->flags2 & BLOCK2_SLUGHOLE_EXPOSED) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_SlugHole);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_SlugHole);
			show = true;
		}
		else if (!Level_Block_IsPath_Macro(level, blockPos->x, blockPos->y) && !(block->flags1 & BLOCK1_BUILDINGPATH)) {
			if (!Level_Block_IsSolidBuilding_Inline(blockPos->x, blockPos->y, true) && !(block->flags1 & BLOCK1_FOUNDATION)) {
				if (showCavern) {
					name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Cavern);
					sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Cavern);
					show = true;
				}
				else {
					name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Tunnel);
					sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Tunnel);
					show = true;
				}
			}
		}
		else {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Path);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Path);
			show = true;
		}

		if (block->terrain == Lego_SurfaceType_Lake) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Lake);
			sfx = noinline(Lego_GetSurfaceTypeSFX)((Lego_SurfaceType)block->terrain);
			show = true;
		}
		else if (block->terrain == Lego_SurfaceType_Lava) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Lava);
			sfx = noinline(Lego_GetSurfaceTypeSFX)((Lego_SurfaceType)block->terrain);
			show = true;
		}
	}
	else {
		if (!(block->flags1 & BLOCK1_WALL) && (block->flags1 & BLOCK1_HIDDEN)) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Undiscovered);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Undiscovered);
		}
		else if (block->flags1 & BLOCK1_REINFORCED) {
			name = noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType_Reinforcement);
			sfx = noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType_Reinforcement);
		}
		else {
			name = noinline(Lego_GetSurfaceTypeDescription)((Lego_SurfaceType)block->terrain);
			sfx = noinline(Lego_GetSurfaceTypeSFX)((Lego_SurfaceType)block->terrain);
		}
		// Stock form: one `show = true` after the wall chain (fewer uses of `show`, so the level pointer wins ecx).
		show = true;
	}

	if (show) {
		ToolTip_SetContent(ToolTip_MapBlock, "%s", name);
		if (playSound) ToolTip_SetSFX(ToolTip_MapBlock, sfx);
		else ToolTip_SetSFX(ToolTip_MapBlock, SFX_NULL);
		ToolTip_Activate(ToolTip_MapBlock);
	}
}
// 5 pad symbols: restore the symbol counter for the later Game.cpp bodies after the stock-form changes above
VC5_SYMPAD_Y(5, 4045);

// <LegoRR.exe @00428780>
/// Returns if the tutorial allows interacting with the given block.
bool32 __cdecl LegoRR::Level_BlockPointerCheck(const Point2I* blockPos)
{
	if (NERPFunc__GetTutorialFlags(nullptr) != TUTORIAL_FLAG_NONE &&
		!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOOBJECTS) &&
		!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOMAP))
	{
		return true;
	}

	if (NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOBLOCKACTION) {
		if (blockValue(noinline(Lego_GetLevel)(), blockPos->x, blockPos->y).blockpointer == 0) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00428800>
/// Sets the pointer for a short duration and plays its matching SFX (outside of SFX queue mode).
void __cdecl LegoRR::Lego_SetPointerSFX(PointerSFX_Type pointerSFXType)
{
	const bool32 origQueueMode = SFX_IsQueueMode();
	SFX_SetQueueMode(false, false);

	switch (pointerSFXType) {
	case PointerSFX_Okay:
		Pointer_SetCurrent(Pointer_Okay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_Okay, false);
		break;
	case PointerSFX_NotOkay:
		Pointer_SetCurrent(Pointer_NotOkay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_NotOkay, false);
		break;
	case PointerSFX_NotOkay_ImmovableRock:
		Pointer_SetCurrent(Pointer_NotOkay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_ImmovableRock, false);
		break;
	case PointerSFX_Okay_TopPriority:
		Pointer_SetCurrent(Pointer_Okay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_TopPriority, false);
		break;
	case PointerSFX_Okay_Wall:
		Pointer_SetCurrent(Pointer_Okay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_Wall, false);
		break;
	case PointerSFX_Okay_Floor:
		Pointer_SetCurrent(Pointer_Okay, 12.5f);
		SFX_Random_PlaySoundNormal(SFX_Floor, false);
		break;
	}

	SFX_SetQueueMode(origQueueMode, false);
}

// mbx,mby : mouse-over block position.
// mouseOverObj: mouse-over object.
// <LegoRR.exe @004288e0>

void __cdecl LegoRR::Lego_HandleWorldDebugKeys(sint32 mbx, sint32 mby, LegoObject* mouseOverObj, real32 noMouseButtonsElapsed)
{
	Point2I mouseBlockPos;
	mouseBlockPos.x = mbx;
	mouseBlockPos.y = mby;

	if (Gods98::INPUT.Key_Map[0x1e] && (Gods98::INPUT.prevKey_Map[0x1e] ^ Gods98::INPUT.Key_Map[0x1e])) {
		Fallin_GenerateLandSlide(&mouseBlockPos, DIRECTION_FLAG_N, true);
		if (mouseOverObj != nullptr) LegoObject_DoSlip(mouseOverObj);
	}

	if (Gods98::INPUT.Key_Map[0xcf] && (Gods98::INPUT.prevKey_Map[0xcf] ^ Gods98::INPUT.Key_Map[0xcf]) && Message_AnyUnitSelected()) {
		StatsObject_Debug_ToggleSelfPowered(Message_GetPrimarySelectedUnit());
	}

	if (Gods98::INPUT.Key_Map[0x12] && (Gods98::INPUT.prevKey_Map[0x12] ^ Gods98::INPUT.Key_Map[0x12])) {
		LegoObject_TryGenerateRMonster(&legoGlobs.rockMonsterData[legoGlobs.currLevel->EmergeCreature],
									   LegoObject_RockMonster, legoGlobs.currLevel->EmergeCreature, mbx, mby);
	}

	if (Gods98::INPUT.Key_Map[0x11]) {
		Level_Debug_RestoreDrainWall(legoGlobs.currLevel, 0, mbx, mby);
	}

	if (Gods98::INPUT.Key_Map[0x2e] && (Gods98::INPUT.prevKey_Map[0x2e] ^ Gods98::INPUT.Key_Map[0x2e]) && Message_AnyUnitSelected()) {
		LegoObject_Debug_DropActivateDynamite(Message_GetPrimarySelectedUnit());
	}
	if (Gods98::INPUT.Key_Map[0x2e] && (Gods98::INPUT.prevKey_Map[0x2e] ^ Gods98::INPUT.Key_Map[0x2e]) && Message_AnyUnitSelected()) {
		LegoObject_Debug_DropActivateDynamite(Message_GetPrimarySelectedUnit());
	}

	if (Gods98::INPUT.Key_Map[0x58] && (Gods98::INPUT.prevKey_Map[0x58] ^ Gods98::INPUT.Key_Map[0x58])) {
		if (legoGlobs.flags1 & GAME1_DEBUG_NONERPS) {
			legoGlobs.flags1 &= ~GAME1_DEBUG_NONERPS;
		}
		else {
			sint32 tutFlags = 0;
			legoGlobs.flags1 |= GAME1_DEBUG_NONERPS;
			NERPFunc__SetTutorialFlags(&tutFlags);
		}
	}

	if (Gods98::INPUT.Key_Map[0x57] && (Gods98::INPUT.prevKey_Map[0x57] ^ Gods98::INPUT.Key_Map[0x57])) {
		Dependencies_SetEnabled(false);
	}

	if (Gods98::INPUT.Key_Map[0x44] && (Gods98::INPUT.prevKey_Map[0x44] ^ Gods98::INPUT.Key_Map[0x44])) {
		gamectrlGlobs.dbgF10InvertLighting = !gamectrlGlobs.dbgF10InvertLighting;
		if (gamectrlGlobs.dbgF10InvertLighting) {
			Gods98::Container_SetPosition(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, 250.0f, 190.0f, 20.0f);
			Gods98::Container_SetOrientation(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, -1.0f, -0.8f, 0.0f, 0.0f, 1.0f, 0.0f);
		}
		else {
			Gods98::Container_SetPosition(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, 200.0f, 140.0f, -130.0f);
			Gods98::Container_SetOrientation(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, -1.0f, -0.8f, 0.75f, 0.0f, 1.0f, 0.0f);
		}
		LightEffects_InvalidatePosition();
	}

	if (Gods98::INPUT.Key_Map[0x43] && (Gods98::INPUT.prevKey_Map[0x43] ^ Gods98::INPUT.Key_Map[0x43])) {
		gamectrlGlobs.dbgF9DisableLightEffects = !gamectrlGlobs.dbgF9DisableLightEffects;
		LightEffects_SetDisabled(gamectrlGlobs.dbgF9DisableLightEffects);
	}

	if (Message_AnyUnitSelected() &&
		((Gods98::INPUT.Key_Map[6] && (Gods98::INPUT.prevKey_Map[6] ^ Gods98::INPUT.Key_Map[6])) ||
		 (Gods98::INPUT.Key_Map[7] && (Gods98::INPUT.prevKey_Map[7] ^ Gods98::INPUT.Key_Map[7])) ||
		 (Gods98::INPUT.Key_Map[8] && (Gods98::INPUT.prevKey_Map[8] ^ Gods98::INPUT.Key_Map[8])) ||
		 (Gods98::INPUT.Key_Map[9] && (Gods98::INPUT.prevKey_Map[9] ^ Gods98::INPUT.Key_Map[9]))))
	{
		uint32 count;
		LegoObject** selectedUnits = Message_GetSelectedUnits2(&count);
		if (count) {
			UpgradesModel* upgrades;
			bool32 canUpgDrill, canUpgSpeed, canUpgScan, canUpgCarry;
			LegoObject* firstObj = selectedUnits[0];
			if (firstObj->type == LegoObject_Building) {
				upgrades = &firstObj->building->upgrades;
				canUpgDrill = Building_CanUpgradeType(Message_GetPrimarySelectedUnit()->building, LegoObject_UpgradeType_Drill, false);
				canUpgSpeed = Building_CanUpgradeType(Message_GetPrimarySelectedUnit()->building, LegoObject_UpgradeType_Speed, false);
				canUpgScan  = Building_CanUpgradeType(Message_GetPrimarySelectedUnit()->building, LegoObject_UpgradeType_Scan,  false);
				canUpgCarry = Building_CanUpgradeType(Message_GetPrimarySelectedUnit()->building, LegoObject_UpgradeType_Carry, false);
			}
			else if (firstObj->type == LegoObject_Vehicle) {
				upgrades = &firstObj->vehicle->upgrades;
				canUpgDrill = Vehicle_CanUpgradeType(Message_GetPrimarySelectedUnit()->vehicle, LegoObject_UpgradeType_Drill, false);
				canUpgSpeed = Vehicle_CanUpgradeType(Message_GetPrimarySelectedUnit()->vehicle, LegoObject_UpgradeType_Speed, false);
				canUpgScan  = Vehicle_CanUpgradeType(Message_GetPrimarySelectedUnit()->vehicle, LegoObject_UpgradeType_Scan,  false);
				canUpgCarry = Vehicle_CanUpgradeType(Message_GetPrimarySelectedUnit()->vehicle, LegoObject_UpgradeType_Carry, false);
			}
			else {
				upgrades = nullptr;
			}

			if (upgrades != nullptr) {
				uint32 oldLevel = upgrades->currentLevel;
				uint32 newLevel = oldLevel;
				if (Gods98::INPUT.Key_Map[6] && (Gods98::INPUT.prevKey_Map[6] ^ Gods98::INPUT.Key_Map[6]) && canUpgDrill) newLevel ^= UPGRADE_FLAG_CARRY;
				if (Gods98::INPUT.Key_Map[7] && (Gods98::INPUT.prevKey_Map[7] ^ Gods98::INPUT.Key_Map[7]) && canUpgSpeed) newLevel ^= UPGRADE_FLAG_SCAN;
				if (Gods98::INPUT.Key_Map[8] && (Gods98::INPUT.prevKey_Map[8] ^ Gods98::INPUT.Key_Map[8]) && canUpgScan)  newLevel ^= UPGRADE_FLAG_SPEED;
				if (Gods98::INPUT.Key_Map[9] && (Gods98::INPUT.prevKey_Map[9] ^ Gods98::INPUT.Key_Map[9]) && canUpgCarry) newLevel ^= UPGRADE_FLAG_DRILL;

				if (newLevel != oldLevel) {
					if (selectedUnits[0]->type == LegoObject_Building) {
						Building_SetUpgradeLevel(Message_GetPrimarySelectedUnit()->building, newLevel);
					}
					else if (selectedUnits[0]->type == LegoObject_Vehicle) {
						Vehicle_SetUpgradeLevel(Message_GetPrimarySelectedUnit()->vehicle, newLevel);
					}
				}
			}
		}
	}

	if (Gods98::INPUT.Key_Map[0x0e] && (Gods98::INPUT.prevKey_Map[0x0e] ^ Gods98::INPUT.Key_Map[0x0e])) {
		AITask_DoGather_Count(5);
	}

	if (Gods98::INPUT.Key_Map[0x53] && (Gods98::INPUT.prevKey_Map[0x53] ^ Gods98::INPUT.Key_Map[0x53])) {
		Level_DestroyWall(legoGlobs.currLevel, mbx, mby, false);
	}

	if (Gods98::INPUT.Key_Map[0x51]) {
		Level_DestroyWallConnection(legoGlobs.currLevel, mbx, mby);
	}

	if (Gods98::INPUT.Key_Map[0x11] && (Gods98::INPUT.prevKey_Map[0x11] ^ Gods98::INPUT.Key_Map[0x11]) && Message_AnyUnitSelected()) {
		LegoObject* primaryObj = Message_GetPrimarySelectedUnit();
		if (primaryObj->type == LegoObject_RockMonster) {
			Lego_Level* level = legoGlobs.currLevel;
			sint32 nearest_bx, nearest_by;
			LegoObject_FindNearestWall(primaryObj, &nearest_bx, &nearest_by, true, false, false);
			LegoObject* boulderObj = LegoObject_Create(legoGlobs.contBoulder, LegoObject_Boulder, (LegoObject_ID)0);
			LegoObject_Hide(boulderObj, true);
			LegoObject_RouteToBoulder(primaryObj, nearest_bx, nearest_by, boulderObj);
			LegoObject_SetBoulderTexture(boulderObj, Detail_GetTexture(level->textureSet, blockValue(level, nearest_bx, nearest_by).texture));
		}
	}

	if (Gods98::INPUT.Key_Map[0x31] && (Gods98::INPUT.prevKey_Map[0x31] ^ Gods98::INPUT.Key_Map[0x31]) && Message_AnyUnitSelected()) {
		LegoObject_Route_End(Message_GetPrimarySelectedUnit(), false);
	}

	if (Gods98::INPUT.Key_Map[0x2a] && Gods98::INPUT.Key_Map[0x1e] && (Gods98::INPUT.prevKey_Map[0x1e] ^ Gods98::INPUT.Key_Map[0x1e])) {
		AITask_DoBirdScarer_AtPosition(&mouseBlockPos);
	}

	if (Gods98::INPUT.Key_Map[0x30] && (Gods98::INPUT.prevKey_Map[0x30] ^ Gods98::INPUT.Key_Map[0x30])) {
		Point2F pushVec2D;
		pushVec2D.x = 2.0f;
		pushVec2D.y = 1.0f;
		if (mouseOverObj != nullptr) LegoObject_Push(mouseOverObj, &pushVec2D, 40.0f);
	}

	if (Gods98::INPUT.Key_Map[0x23] && (Gods98::INPUT.prevKey_Map[0x23] ^ Gods98::INPUT.Key_Map[0x23])) {
		SpiderWeb_SpawnAt(mbx, mby);
	}

	if (Gods98::INPUT.Key_Map[0x21] && (Gods98::INPUT.prevKey_Map[0x21] ^ Gods98::INPUT.Key_Map[0x21]) && Message_AnyUnitSelected()) {
		uint32 numSelected = Message_GetNumSelectedUnits();
		if (numSelected > 0) {
			LegoObject** units = Message_GetSelectedUnits();
			for (uint32 i = 0; i < numSelected; i++) {
				LegoObject_AddDamage2(units[i], 40.0f, true, noMouseButtonsElapsed);
			}
		}
	}

	if (Gods98::INPUT.Key_Map[0x23] && (Gods98::INPUT.prevKey_Map[0x23] ^ Gods98::INPUT.Key_Map[0x23]) && Message_AnyUnitSelected()) {
		LegoObject* primaryObj = Message_GetPrimarySelectedUnit();
		if (primaryObj->type == LegoObject_Building) {
			ElectricFence_ChainBeamsFromBuildingOrBlock(primaryObj, 0, 0);
		}
	}

	if (Gods98::INPUT.Key_Map[0x24] && (Gods98::INPUT.prevKey_Map[0x24] ^ Gods98::INPUT.Key_Map[0x24])) {
		if (ElectricFence_HasFence(mbx, mby))
			ElectricFence_Debug_RemoveFence(mbx, mby);
		else
			ElectricFence_Debug_PlaceFence(mbx, mby);
	}

	if (Gods98::INPUT.Key_Map[0x15] && (Gods98::INPUT.prevKey_Map[0x15] ^ Gods98::INPUT.Key_Map[0x15])) {
		Point2I blockPos = { 1, 1 };
		Info_Send(Info_CrystalFound, nullptr, nullptr, &blockPos);
	}

	if (Gods98::INPUT.Key_Map[0x2a]) {
		if (Gods98::INPUT.Key_Map[0x16] && (Gods98::INPUT.prevKey_Map[0x16] ^ Gods98::INPUT.Key_Map[0x16])) {
			Panel_SetCurrentAdvisorFromButton(Panel_Radar, (PanelButton_Type)0, true);
		}
	}
	else {
		if (Gods98::INPUT.Key_Map[0x16] && (Gods98::INPUT.prevKey_Map[0x16] ^ Gods98::INPUT.Key_Map[0x16])) {
			Advisor_End();
		}
	}

	if (Gods98::INPUT.Key_Map[0x25] && (Gods98::INPUT.prevKey_Map[0x25] ^ Gods98::INPUT.Key_Map[0x25]) && Message_AnyUnitSelected()) {
		if (Message_GetPrimarySelectedUnit()->type == LegoObject_Vehicle) {
			gamectrlGlobs.dbgGetInVehicle = Message_GetPrimarySelectedUnit();
		}
		else if (Message_GetPrimarySelectedUnit()->type == LegoObject_MiniFigure && gamectrlGlobs.dbgGetInVehicle != nullptr) {
			LegoObject_TryFindDriver(Message_GetPrimarySelectedUnit(), gamectrlGlobs.dbgGetInVehicle);
		}
	}

	VC5_SYMPAD_Y(3, 4329);
	VC5_SYMPAD_Y(1, 4330);
}
VC5_SYMPAD_Y(255, 4332);

// <LegoRR.exe @00429110>
/// Block iteration callback: unhides the smoke on a block if it has any.
void __cdecl LegoRR::Lego_XYCallback_AddVisibleSmoke(sint32 bx, sint32 by)
{
Lego_Level* level = Lego_GetLevel();
		if (blockValue(level, bx, by).flags1 & BLOCK1_SMOKE) {
		Smoke_Hide(blockValue(Lego_GetLevel(), bx, by).smoke, false);
	}
}

VC5_SYMPAD_Y(3, 4890); // symbol padding for the Lego_HandleWorld body

// <LegoRR.exe @00429160>
/// Returns the detail texture used by a block's surface texture.
Gods98::Container_Texture* __cdecl LegoRR::Lego_GetBlockDetail_ContainerTexture(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return Detail_GetTexture(level->textureSet, blockValue(level, blockPos->x, blockPos->y).texture);
}

// <LegoRR.exe: address not established>
/// Updates visible blocks: topdown (around the camera's look target), FP (high-poly blocks), or the radar track view (pass2).

VC5_SYMPAD_Y(1, 4903);

VC5_SYMPAD_Y(1, 11699);
void __cdecl LegoRR::Lego_UpdateVisibleBlocks(real32 elapsedAbs, bool32 pass2)
{
	sint32 bx, by;

	if (!pass2) {
		if (legoGlobs.viewMode == ViewMode_Top) {
			Vector3F dir, camPos;
			Gods98::Container_GetPosition(legoGlobs.cameraMain->cont2, nullptr, &camPos);
			// Result is unused (overwritten below).
			Map3D_WorldToBlockPos_NoZ(Lego_GetLevel()->map, camPos.x, camPos.y, &bx, &by);

			// Look 3 blocks ahead in the direction of the camera.
			Gods98::Container_GetOrientation(legoGlobs.cameraMain->contCam, nullptr, &dir, nullptr);

			const real32 blockSize = (real32)Map3D_BlockSize(LegoRR::noinline(Lego_GetMap)());
			const real32 dist = blockSize * 3.0f;
			
			dir.x *= dist;
			dir.y *= dist;
			dir.z *= dist;

			camPos.x += dir.x;
			camPos.y += dir.y;
			camPos.z += dir.z;
			Map3D_WorldToBlockPos_NoZ(Lego_GetLevel()->map, camPos.x, camPos.y, &bx, &by);
			Map3D_AddVisibleBlocksInRadius_AndDoCallbacks(Lego_GetLevel()->map, bx, by, 8, Lego_XYCallback_AddVisibleSmoke);
		}
		else if (legoGlobs.viewMode == ViewMode_FP) {
			const real32 fpClipBlocks = (Lego_GetLevel()->map->BlockSize * legoGlobs.FPClipBlocks);
			uint32 highPolyBlocks = (uint32)legoGlobs.HPBlocks;
			if ((legoGlobs.flags1 & GAME1_DYNAMICPM) && elapsedAbs != 0.0f) {
				// Fewer high-poly blocks at lower framerates (HPBlocks converted as unsigned, truncated by __ftol).
				highPolyBlocks = (uint32)(sint64)((real64)(uint32)legoGlobs.HPBlocks / (real64)elapsedAbs);
			}
			Lego_UpdateFPVisibleBlocks(legoGlobs.cameraFP->contCam, legoGlobs.viewMain, fpClipBlocks, highPolyBlocks);
		}
	}
	else if ((legoGlobs.flags1 & GAME1_RADARON) && (legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTVIEW)) {
		Vector3F camPos;
		Gods98::Container_GetPosition(legoGlobs.cameraTrack->cont2, nullptr, &camPos);
		Map3D_WorldToBlockPos_NoZ(Lego_GetLevel()->map, camPos.x, camPos.y, &bx, &by);
		Map3D_AddVisibleBlocksInRadius_AndDoCallbacks(Lego_GetLevel()->map, bx, by, 2, nullptr);
	}
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @004293b0>

void __cdecl LegoRR::Lego_DrawDragSelectionBox(Lego_Level* level)
{
	Point2F start;
	Point2F mousePos;
	Point2F lineList[5];

	if (legoGlobs.flags1 & GAME1_MULTISELECTING) {
		mousePos.x = (real32)Gods98::msx();
		mousePos.y = (real32)Gods98::msy();
		Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, &start, &legoGlobs.vectorDragStartUnk_a4);
		lineList[0].x = start.x;
		lineList[0].y = start.y;
		lineList[1].x = mousePos.x;
		lineList[1].y = start.y;
		lineList[2].x = mousePos.x;
		lineList[2].y = mousePos.y;
		lineList[3].x = start.x;
		lineList[3].y = mousePos.y;
		lineList[4].x = start.x;
		lineList[4].y = start.y;
		Gods98::Draw_LineListEx(lineList, lineList + 1, 4, legoGlobs.DragBoxRGB.r,
								legoGlobs.DragBoxRGB.g, legoGlobs.DragBoxRGB.b,
								Gods98::DrawEffect::HalfTrans);
	}
}

// <LegoRR.exe @00429470>
/// Projects a screen position in the main view onto the z=0 world plane.
void __cdecl LegoRR::Lego_MainView_MouseTransform(uint32 mouseX, uint32 mouseY, OUT real32* xPos, OUT real32* yPos)
{
	const Vector3F planePoint  = { 0.0f, 0.0f,  0.0f };
	const Vector3F planeNormal = { 0.0f, 0.0f, -1.0f };

	Vector4F screenPos;
	Vector3F nearPos, farPos, endPoint;

	screenPos.x = (real32)mouseX;
	screenPos.y = (real32)mouseY;
	screenPos.z = 0.0f;
	screenPos.w = 1.0f;
	Gods98::Viewport_InverseTransform(legoGlobs.viewMain, &nearPos, &screenPos);

	screenPos.x = (real32)mouseX;
	screenPos.y = (real32)mouseY;
	screenPos.z = 1.0f;
	screenPos.w = 1.0f;
	Gods98::Viewport_InverseTransform(legoGlobs.viewMain, &farPos, &screenPos);

	Vector3F* ray = Gods98::Maths_Vector3DSubtract(&farPos, &farPos, &nearPos);
	if (Gods98::Maths_RayPlaneIntersection(&endPoint, &nearPos, ray, &planePoint, &planeNormal)) {
		*xPos = endPoint.x;
		*yPos = endPoint.y;
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetCurrentViewLight.
Gods98::Container* __cdecl LegoRR::noinline(Lego_GetCurrentViewLight)(void)
{
	return Lego_GetCurrentViewLight();
}

// Returns TRUE if liveObj (or its drivenObj) is the first-person unit.
// BUG: When in topdown view, returns TRUE if the objectFP is not NULL and matches the unit's drivenObj.
// <LegoRR.exe @004295c0>

bool32 __cdecl LegoRR::Lego_IsFPObject(LegoObject* liveObj)
{
	if ((legoGlobs.viewMode == ViewMode_FP && liveObj == legoGlobs.objectFP) ||
		(liveObj->driveObject != nullptr && liveObj->driveObject == legoGlobs.objectFP))
	{
		return true;
	}
	return false;
}

// <LegoRR.exe @004295f0>
void __cdecl LegoRR::Lego_SetViewMode(ViewMode viewMode, LegoObject* liveObj, uint32 fpCameraFrame)
{
	if (viewMode == ViewMode_FP) {

		real32 smoothFOV = (fpCameraFrame == 0) ? 0.9f : 0.6f;

		Camera_SetFPObject(legoGlobs.cameraFP, liveObj, fpCameraFrame);
		Water_ChangeViewMode_removed(true);
		Map3D_SetEmissive(legoGlobs.currLevel->map, true);

		legoGlobs.objectFP = liveObj;

		if (liveObj->type == LegoObject_MiniFigure) {
			LegoObject_DropCarriedObject(liveObj, false);
		}

		Gods98::Viewport_SetCamera(legoGlobs.viewMain, legoGlobs.cameraFP->contCam);

		Gods98::Sound3D_MakeListener(legoGlobs.cameraFP->contCam->masterFrame);

		Gods98::Sound3D_SetMinDistForAtten(50.0f);
		Gods98::Viewport_SmoothSetField(legoGlobs.viewMain, smoothFOV);
		Gods98::Viewport_SetBackClip(legoGlobs.viewMain, legoGlobs.currLevel->BlockSize * legoGlobs.FPClipBlocks);
	}
	else if (viewMode == ViewMode_Top) {
		if (legoGlobs.objectFP != nullptr) {
			Lego_Goto(legoGlobs.objectFP, nullptr, false);
		}
		legoGlobs.cameraFP->trackObj = nullptr;
		legoGlobs.objectFP = nullptr;

		Water_ChangeViewMode_removed(false);
		Map3D_SetEmissive(legoGlobs.currLevel->map, false);
		Gods98::Viewport_SetCamera(legoGlobs.viewMain, legoGlobs.cameraMain->contCam);

		Gods98::Sound3D_MakeListener(legoGlobs.cameraMain->contListener->masterFrame);

		Gods98::Sound3D_SetMinDistForAtten(legoGlobs.MinDistFor3DSoundsOnTopView);
		Gods98::Viewport_SetField(legoGlobs.viewMain, 0.5f);
		Gods98::Viewport_SetBackClip(legoGlobs.viewMain, legoGlobs.TVClipDist);
	}

	legoGlobs.viewMode = viewMode;
}

// <LegoRR.exe @004297a0>
void __cdecl LegoRR::Lego_CDTrackPlayNextCallback(void)
{
	/// NOTE: This callback is only hit from Sound_Update when passing cdtrack = true.
	///       Meaning this function will only be reached when music is enabled+actively playing.
	Gods98::Sound_StopCD();
	Lego_SetMusicPlaying(true);
}

// <LegoRR.exe @004297b0>
void __cdecl LegoRR::Lego_SetMusicPlaying(bool32 on)
{
	if (on) {
		uint32 track = (uint32)Gods98::Maths_Rand() % legoGlobs.CDTracks + legoGlobs.CDStartTrack - 1;
		legoGlobs.flags1 |= GAME1_MUSICPLAYING;
		Gods98::Sound_PlayCDTrack(track, Gods98::SoundMode::Once, Lego_CDTrackPlayNextCallback);
	}
	else {
		legoGlobs.flags1 &= ~GAME1_MUSICPLAYING;
		Gods98::Sound_StopCD();
		Gods98::Sound_Update(false);
	}
}

// <LegoRR.exe @00429810>
void __cdecl LegoRR::Lego_SetSoundOn(bool32 on)
{
	if (on) {
		legoGlobs.flags1 |= GAME1_USESFX;
	} else {
		legoGlobs.flags1 &= ~GAME1_USESFX;
	}
	SFX_SetSoundOn_AndStopAll(on);
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetEmergeCreatureID.
LegoRR::LegoObject_ID __cdecl LegoRR::noinline(Lego_GetEmergeCreatureID)(void)
{
	return Lego_GetEmergeCreatureID();
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetObjectUpgradeTime.
real32 __cdecl LegoRR::noinline(Lego_GetObjectUpgradeTime)(LegoObject_Type objType)
{
	return Lego_GetObjectUpgradeTime(objType);
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetTrainTime.
real32 __cdecl LegoRR::noinline(Lego_GetTrainTime)(void)
{
	return Lego_GetTrainTime();
}

// <LegoRR.exe @00429890>
/// Loads a level from its Lego.cfg block: properties, maps, objects, scripts and the starting view.

bool32 __cdecl LegoRR::Lego_LoadLevel(char* levelName)
{
	Lego_Level* level;
	const Gods98::Config* config = legoGlobs.config;
	char* sharedParts[10];

		char* surfaceMap;
	char* predugMap;
	char* terrainMap;
	char* blockPointersMap;
	char* cryOreMap;
	char* erodeMap;
	char* emergeMap;
	char* aiMap;
	char* pathMap;
	char* fallinMap;

	Front_PlayLevelMovie(levelName, true);
	Teleporter_Restart();
	Front_UpdateOptionsSliders();
	HelpWindow_IfFlag4_AndParam_Clear1_Set2_Else_Clear3(false);
	Construction_DisableCryOreDrop(false);
	LegoObject_SetLevelEnding(false);

	SaveData* saveData = Front_Save_GetCurrentSaveData();
	Object_Save_OverwriteStruct18(saveData != nullptr ? &saveData->saveStruct18_1c : nullptr);
	if (!ObjectRecall_IsLoaded()) {
		const sint32 saveNumber = Front_Save_GetSaveNumber();
		if (saveNumber != -1) {
			char buff[260];
			std::sprintf(buff, "%s\\%i.osf", "Saves", saveNumber);
			ObjectRecall_LoadRROSFile(buff);
		}
	}

	level = (Lego_Level*)Gods98::Mem_Alloc(sizeof(Lego_Level));
	if (level != nullptr) {
		std::memset(level, 0, sizeof(Lego_Level));
		legoGlobs.flags1 |= GAME1_LEVELSTART;
		legoGlobs.currLevel = level;
		Loader_display_loading_bar(levelName);
		Priorities_LoadLevel(config, legoGlobs.gameName, levelName);

		const uint32 seed = (uint32)std::atoi(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "Seed")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "Seed")) : ""
		);
		if (seed != 0) {
			Gods98::Maths_SeedRand(seed);
		}

		const char* boulderAnimation = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BoulderAnimation"));
		if (boulderAnimation == nullptr || ::_stricmp(boulderAnimation, "Rock") == 0) {
			level->BoulderAnimation = TEXTURES_ROCK;
		}
		else if (::_stricmp(boulderAnimation, "Lava") == 0) {
			level->BoulderAnimation = TEXTURES_LAVA;
		}
		else if (::_stricmp(boulderAnimation, "Ice") == 0) {
			level->BoulderAnimation = TEXTURES_ICE;
		}
		else {
			level->BoulderAnimation = TEXTURES_ROCK;
		}

		legoGlobs.fallinGlobalWaitTime = (uint32)std::atoi(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FallinMultiplier")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FallinMultiplier")) : ""
		);
		if (legoGlobs.fallinGlobalWaitTime == 0) {
			legoGlobs.fallinGlobalWaitTime = 1;
		}

		level->BlockSize  = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "blocksize")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "blocksize")) : ""
		);
		level->DigDepth   = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "digdepth")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "digdepth")) : ""
		);
		level->UseRoof    = Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "useroof"));
		level->RoofHeight = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "roofheight")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "roofheight")) : ""
		);
		level->RoughLevel = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "roughlevel")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "roughlevel")) : ""
		);

		surfaceMap       = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "surfacemap"));
		predugMap        = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "predugmap"));
		terrainMap       = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "terrainmap"));
		blockPointersMap = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "blockPointersMap"));
		cryOreMap        = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "CryOreMap"));
		erodeMap         = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeMap"));
		emergeMap        = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EmergeMap"));
		aiMap            = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "AIMap"));
		pathMap          = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "PathMap"));
		fallinMap        = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FallinMap"));
		const char* textureSet = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "textureset"));

		level->EmergeTimeOut = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EmergeTimeOut")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EmergeTimeOut")) : ""
		);
		if (level->EmergeTimeOut == 0.0f) {
			level->EmergeTimeOut = 1500.0f;
		}

		const char* filenameObjectList = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "olistfile"));
		Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "elistfile")); // Unused.
		level->SelBoxHeight = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "selboxheight")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "selboxheight")) : ""
		);
		const char* filenamePTL          = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "PTLFile"));
		const char* filenameNERP         = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "NERPFile"));
		const char* filenameNERPMessage  = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "NERPMessageFile"));
		const char* nameEmergeCreature   = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EmergeCreature"));
		level->safeCaverns = Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "SafeCaverns"));
		const char* filenameIntroAVI     = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "IntroAVI"));
		level->StartFP = (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "StartFP")) == BoolTri::BOOL3_TRUE);
		level->NoDrain = (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "NoDrain")) == BoolTri::BOOL3_TRUE);
		level->OxygenRate = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "OxygenRate")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "OxygenRate")) : ""
		) * 0.001f;

		// Upgrade times (mult: 25.0), with type-specific overrides.
		const real32 upgradeTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "UpgradeTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "UpgradeTime")) : ""
		) * 25.0f;
		for (uint32 i = 0; i < LegoObject_Type_Count; i++) {
			level->UpgradeTimes[i] = upgradeTime;
		}
		const real32 minifigureUpgradeTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "MinifigureUpgradeTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "MinifigureUpgradeTime")) : ""
		);
		level->UpgradeTimes[LegoObject_MiniFigure] = minifigureUpgradeTime;
		if (0.0f == minifigureUpgradeTime) level->UpgradeTimes[LegoObject_MiniFigure] = upgradeTime;
		else level->UpgradeTimes[LegoObject_MiniFigure] = minifigureUpgradeTime * 25.0f;
		const real32 vehicleUpgradeTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "VehicleUpgradeTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "VehicleUpgradeTime")) : ""
		);
		level->UpgradeTimes[LegoObject_Vehicle] = vehicleUpgradeTime;
		if (0.0f == vehicleUpgradeTime) level->UpgradeTimes[LegoObject_Vehicle] = upgradeTime;
		else level->UpgradeTimes[LegoObject_Vehicle] = vehicleUpgradeTime * 25.0f;
		const real32 buildingUpgradeTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingUpgradeTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingUpgradeTime")) : ""
		);
		level->UpgradeTimes[LegoObject_Building] = buildingUpgradeTime;
		if (0.0f == buildingUpgradeTime) level->UpgradeTimes[LegoObject_Building] = upgradeTime;
		else level->UpgradeTimes[LegoObject_Building] = buildingUpgradeTime * 25.0f;

		level->TrainTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "TrainTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "TrainTime")) : ""
		) * 25.0f;

		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "NoMultiSelect")) == BoolTri::BOOL3_TRUE) {
			legoGlobs.flags2 |= GAME2_NOMULTISELECT;
		}
		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "NoAutoEat")) == BoolTri::BOOL3_TRUE) legoGlobs.flags2 |= GAME2_NOAUTOEAT;
		else                                              legoGlobs.flags2 &= ~GAME2_NOAUTOEAT;

		legoGlobs.EndGameAVI1 = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EndGameAVI1"));
		legoGlobs.EndGameAVI2 = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "EndGameAVI2"));

		if (legoGlobs.RenameReplace != nullptr) {
			if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "AllowRename")) == BoolTri::BOOL3_TRUE) legoGlobs.flags2 |= GAME2_ALLOWRENAME;
			else                                                legoGlobs.flags2 &= ~GAME2_ALLOWRENAME;
		}
		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "RecallOLObjects")) == BoolTri::BOOL3_TRUE) legoGlobs.flags2 |= GAME2_RECALLOLOBJECTS;
		else                                                    legoGlobs.flags2 &= ~GAME2_RECALLOLOBJECTS;
		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "GenerateSpiders")) == BoolTri::BOOL3_TRUE) legoGlobs.flags2 |= GAME2_GENERATESPIDERS;
		else                                                    legoGlobs.flags2 &= ~GAME2_GENERATESPIDERS;
		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "DisableToolTipSound")) == BoolTri::BOOL3_TRUE) legoGlobs.flags2 |= GAME2_DISABLETOOLTIPSOUND;
		else                                                        legoGlobs.flags2 &= ~GAME2_DISABLETOOLTIPSOUND;

		if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "DisableEndTeleport")) == BoolTri::BOOL3_TRUE) Objective_SetEndTeleportEnabled(false);
		else Objective_SetEndTeleportEnabled(true);

		char* dragBoxRGB = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "DragBoxRGB"));
		if (dragBoxRGB != nullptr) {
			char** stringParts = sharedParts;
			if (Gods98::Util_Tokenise(dragBoxRGB, stringParts, ":") == 3) {
				for (uint32 i = 0; i < 3; i++) {
					(&legoGlobs.DragBoxRGB.r)[i] = (real32)std::atoi(stringParts[i]) * (1.0f / 255.0f);
				}
			}
			Gods98::Mem_Free(dragBoxRGB);
		}

		level->BuildingTolerance = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingTolerance")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingTolerance")) : ""
		);
		level->BuildingMaxVariation = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingMaxVariation")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "BuildingMaxVariation")) : ""
		);
		if (0.0f == level->BuildingTolerance) {
			level->BuildingTolerance = 4.0f;
		}
		if (0.0f == level->BuildingMaxVariation) {
			level->BuildingMaxVariation = 6.0f;
		}

		level->MaxStolen = (uint32)std::atoi(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "MaxStolen")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "MaxStolen")) : ""
		);

		const char* slugName = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "Slug"));
		if (slugName != nullptr) {
			LegoObject_Type slugType;
			/// NOTE: Vanilla calls this with only 3 arguments, so objModel is whatever was on the stack (the caller's EDI).
			if (Lego_GetObjectByName(slugName, &slugType, &level->Slug, nullptr)) {
				const real32 slugTime = (real32)std::atof(
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "SlugTime")) != nullptr ?
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "SlugTime")) : ""
				);
				level->SlugTime = slugTime;
				if (0.0f == slugTime) {
					level->SlugTime = 60.0f;
				}
				level->SlugTime = level->SlugTime * 25.0f;

				real32 initialSlugTime = (real32)std::atof(
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialSlugTime")) != nullptr ?
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialSlugTime")) : ""
				);
				if (0.0f == initialSlugTime) {
					initialSlugTime = 60.0f;
				}
				legoGlobs.InitialSlugTime = initialSlugTime * 25.0f;
			}
		}
		else {
			level->Slug = (LegoObject_ID)20; // No slug.
		}

		/// NOTE: Vanilla does not initialise the index (uses stack garbage if the style is not found).
		uint32 rockFallStyle;
		const char* rockFallStyleName = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "RockFallStyle"));
		Effect_FindRockFallStyle(rockFallStyleName, &rockFallStyle);
		Effect_SetRockFallStyle(rockFallStyle);

		legoGlobs.randomFallins = (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "noFallins")) != BoolTri::BOOL3_TRUE);
		Panel_Crystals_LoadRewardQuota(config, legoGlobs.gameName, levelName);

		{
			LegoObject_Type emergeType;
			/// NOTE: Vanilla calls this with only 3 arguments, so objModel is whatever was on the stack (the caller's EDI).
			Lego_GetObjectByName(nameEmergeCreature, &emergeType, &level->EmergeCreature, nullptr);
		}

		if (Gods98::Config_GetRGBValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "FogColourRGB"),
									   &legoGlobs.FogColourRGB.r, &legoGlobs.FogColourRGB.g, &legoGlobs.FogColourRGB.b))
		{
			if (Gods98::Config_GetRGBValue(legoGlobs.config, Config_ID(legoGlobs.gameName, levelName, "HighFogColourRGB"),
										   &legoGlobs.HighFogColourRGB.r, &legoGlobs.HighFogColourRGB.g, &legoGlobs.HighFogColourRGB.b))
			{
				legoGlobs.flags1 |= GAME1_HIGHFOGCOLOURRGB;
				legoGlobs.float_364 = 1.0f;
				real32 fogRate;
				legoGlobs.FogRate = (0.0f == (fogRate = (real32)std::atof(
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FogRate")) != nullptr ?
					Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FogRate")) : ""
				)) ? 60.0f : fogRate) * 25.0f;
			}
			else {
				legoGlobs.flags1 &= ~GAME1_HIGHFOGCOLOURRGB;
			}
			Gods98::Container_SetFogColour(legoGlobs.FogColourRGB.r, legoGlobs.FogColourRGB.g, legoGlobs.FogColourRGB.b);
			Gods98::Container_SetFogMode(2); // D3DRMFOGMETHOD_TABLE
			Gods98::Container_SetFogParams(0.0f, Lego_GetLevel()->BlockSize * legoGlobs.FPClipBlocks, 0.0032f);
			legoGlobs.flags1 |= GAME1_FOGCOLOURRGB;
		}
		else {
			legoGlobs.flags1 &= ~GAME1_FOGCOLOURRGB;
		}

		level->nextLevelID = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "nextlevel"));
		char* fullName = Gods98::Config_GetStringValue(config, Config_ID(legoGlobs.gameName, levelName, "FullName"));
		level->FullName = fullName;
		if (fullName != nullptr) {
			for (uint32 i = 0; i < std::strlen(level->FullName); i++) {
				((unsigned char*)level->FullName)[i] = (((unsigned char*)level->FullName)[i] == '_') ? 32 : ((unsigned char*)level->FullName)[i];
			}
		}
		else {
			level->FullName = nullptr;
		}

		Objective_LoadLevel(config, legoGlobs.gameName, levelName, level, Gods98::appWidth(), Gods98::appHeight());

		{
		real32 triggerTime;
		if (0.0f == (triggerTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeTriggerTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeTriggerTime")) : ""
		))) triggerTime = 10.0f;
		real32 erodeTime;
		if (0.0f == (erodeTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeErodeTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeErodeTime")) : ""
		))) erodeTime = 5.0f;
		real32 lockTime;
		if (0.0f == (lockTime = (real32)std::atof(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeLockTime")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "ErodeLockTime")) : ""
		))) lockTime = 60.0f;
		Erosion_Initialise(triggerTime, erodeTime, lockTime);
		}

		const sint32 numLandSlides = std::atoi(
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "NumberOfLandSlidesTillCaveIn")) != nullptr ?
			Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "NumberOfLandSlidesTillCaveIn")) : ""
		);
		if (numLandSlides == 0) Fallin_Initialise(3);
		else Fallin_Initialise(numLandSlides);

		level->IsStartTeleportEnabled = (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "DisableStartTeleport")) != BoolTri::BOOL3_TRUE);
		level->name = levelName;
		level->oxygenLevelMessage = 100.0f;
		level->oxygenLevel = 100.0f;
		level->crystals = 0;
		level->ore = 0;
		level->unused_crystals_90 = 0;
		level->unused_ore_a4 = 0;
		level->crystalsPickedUp = 0;
		level->orePickedUp = 0;
		level->status = LEVELSTATUS_INCOMPLETE;
		legoGlobs.placeDestSmallTeleporter = nullptr;
		legoGlobs.placeDestBigTeleporter = nullptr;

		NERPsFile_LoadScriptFile(filenameNERP);
		NERPsFile_LoadMessageFile(filenameNERPMessage);
		if (PTL_Initialise(filenamePTL, legoGlobs.gameName)) {
			// Map names may be followed by ":<modifier>".
			char* stringParts[10];
			sint32 pathParam = 0;
			sint32 cryOreParam = 0;
			sint32 blockPointersParam = 0;
			sint32 terrainParam = 0;
			sint32 predugParam = 0;
			if (surfaceMap != nullptr && Gods98::Util_Tokenise(surfaceMap, stringParts, ":") == 2) {
				std::atoi(stringParts[1]); // Unused.
			}
			if (predugMap != nullptr && Gods98::Util_Tokenise(predugMap, stringParts, ":") == 2) {
				predugParam = std::atoi(stringParts[1]);
			}
			if (terrainMap != nullptr && Gods98::Util_Tokenise(terrainMap, stringParts, ":") == 2) {
				terrainParam = std::atoi(stringParts[1]);
			}
			if (blockPointersMap != nullptr && Gods98::Util_Tokenise(blockPointersMap, stringParts, ":") == 2) {
				blockPointersParam = std::atoi(stringParts[1]);
			}
			if (cryOreMap != nullptr && Gods98::Util_Tokenise(cryOreMap, stringParts, ":") == 2) {
				cryOreParam = std::atoi(stringParts[1]);
			}
			if (pathMap != nullptr && Gods98::Util_Tokenise(pathMap, stringParts, ":") == 2) {
				pathParam = std::atoi(stringParts[1]);
			}
			if (fallinMap != nullptr && Gods98::Util_Tokenise(fallinMap, stringParts, ":") == 2) {
				std::atoi(stringParts[1]); // Unused.
			}
			if (emergeMap != nullptr && Gods98::Util_Tokenise(emergeMap, stringParts, ":") == 2) {
				/// NOTE: Vanilla stores the emerge map modifier in the path map modifier variable.
				pathParam = std::atoi(stringParts[1]);
			}

			if (((bool32 (__cdecl*)(Lego_Level*, const char*, const char*, sint32, const char*, sint32, const char*, sint32, const char*, sint32, const char*, const char*, sint32, const char*, const char*, const char*, const char*))Lego_LoadMapSet)(level, surfaceMap, predugMap, predugParam, terrainMap, terrainParam, blockPointersMap, blockPointersParam,
								cryOreMap, cryOreParam, erodeMap, pathMap, pathParam, textureSet, emergeMap, aiMap, fallinMap))
			{
				Gods98::Mem_Free(surfaceMap);
				Gods98::Mem_Free(predugMap);
				Gods98::Mem_Free(terrainMap);
				Gods98::Mem_Free(blockPointersMap);
				Gods98::Mem_Free(cryOreMap);
				Gods98::Mem_Free(erodeMap);
				Gods98::Mem_Free(emergeMap);
				Gods98::Mem_Free(aiMap);
				Gods98::Mem_Free(fallinMap);
				if (pathMap != nullptr) {
					Gods98::Mem_Free(pathMap);
				}

				ElectricFence_Restart(level);
				SpiderWeb_Restart(level);
				Objective_SetStatus(LEVELSTATUS_INCOMPLETE);
				Objective_Update(legoGlobs.textOnlyWindow, Lego_GetLevel(), 1.0f, 1.0f);

				if (Lego_LoadOLObjectList(level, filenameObjectList)) {
					SearchAddCryOre_c search;
					search.crystalCount = (uint32)std::atoi(
						Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialCrystals")) != nullptr ?
						Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialCrystals")) : ""
					);
					search.oreCount = (uint32)std::atoi(
						Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialOre")) != nullptr ?
						Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, levelName, "InitialOre")) : ""
					);
					LegoObject_RunThroughListsSkipUpgradeParts((LegoObject_RunThroughListsCallback)Level_AddCryOreToToolStore, &search);

					Loader_display_loading_bar(nullptr);

					const Point2F introPos = { 350.0f, 70.0f };
					Lego_PlayMovie_old(filenameIntroAVI, &introPos);

					AITask_Game_SetNoGather(Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "NoGather")) == BoolTri::BOOL3_TRUE);
					Info_SetFlag4(true);

					if (level->StartFP && objectGlobs.startFPMiniFigure != nullptr) {
						Lego_SetViewMode(ViewMode_FP, objectGlobs.startFPMiniFigure, 1);
						((void (__cdecl*)(Message_Type, LegoObject*, sint32, const Point2I*))Message_PostEvent)(Message_Select, objectGlobs.startFPMiniFigure, 0, nullptr);
						Interface_OpenMenu(Interface_Menu_FP, nullptr);
					}
					else {
						Lego_SetViewMode(ViewMode_Top, nullptr, 0);
					}

					NERPs_InitBlockPointersTable(level);

					if (Gods98::Config_GetBoolValue(config, Config_ID(legoGlobs.gameName, levelName, "Precreate")) == BoolTri::BOOL3_TRUE) {
						// Create and remove some minifigures ahead of time (warms up the object allocations).
						LegoObject** precreated = (LegoObject**)sharedParts;
						for (uint32 i = 0; i < 10; i++) {
							precreated[i] = LegoObject_Create(legoGlobs.miniFigureData, LegoObject_MiniFigure, (LegoObject_ID)0);
						}
						for (uint32 i = 0; i < 10; i++) {
							LegoObject_Remove(precreated[i]);
						}
					}
					return true;
				}
				/// NOTE: Vanilla falls through to the failure path here, freeing the map names a second time.
			}
		}
		Gods98::Mem_Free(level);
	}

	Gods98::Mem_Free(surfaceMap);
	Gods98::Mem_Free(predugMap);
	Gods98::Mem_Free(terrainMap);
	Gods98::Mem_Free(blockPointersMap);
	Gods98::Mem_Free(cryOreMap);
	Gods98::Mem_Free(erodeMap);
	Gods98::Mem_Free(emergeMap);
	Loader_display_loading_bar(nullptr);
	legoGlobs.currLevel = nullptr;
	return false;
	VC5_SYMPAD_Y(127, 5734);
	VC5_SYMPAD_Y(83, 5735);
	VC5_SYMPAD_Y(13, 5736);
	VC5_SYMPAD_Y(2, 5737);
}

// <LegoRR.exe @0042b2f0>
/// Search callback: adds the level's starting crystals and ore to an object that can store them.
bool32 __cdecl LegoRR::Level_AddCryOreToToolStore(LegoObject* liveObj, SearchAddCryOre_c* search)
{
	/// NOTE: Vanilla adds the starting resources once for EVERY ToolStore-type building in the level,
	///       multiplying the initial resources by the number of such buildings.
	if (StatsObject_GetStatsFlags1(liveObj) & STATS1_STOREOBJECTS) {
		LegoObject_AddCrystalsStored(liveObj, search->crystalCount);
		LegoObject_AddOreStored(liveObj, search->oreCount);
	}
	return false; // Continue search.
}

// <LegoRR.exe @0042b330>
/// Loads the detail (promesh) grid for each surface texture, unless promeshes are reduced.
bool32 __cdecl LegoRR::Lego_LoadDetailMeshes(Lego_Level* level, const char* meshBaseName)
{
	uint32 x, y;
	uint32 width  = (uint32)level->textureSetSize.width;
	uint32 height = (uint32)level->textureSetSize.height;

	if (level->promeshGrid = (Detail_Mesh**)Gods98::Mem_Alloc(height * width * sizeof(Detail_Mesh*))) {
		if (!(Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEPROMESHES)) {
			for (y = 0; y < height; y++) {
				for (x = 0; x < width; x++) {
					char meshNames[2][256]; // [0] = a, [1] = b
					std::sprintf(meshNames[0], "%s%0.1x%0.1xa", meshBaseName, x, y);
					std::sprintf(meshNames[1], "%s%0.1x%0.1xb", meshBaseName, x, y);
					level->promeshGrid[(y * width) + x] = Detail_LoadMeshes(legoGlobs.rootCont, meshNames[0], meshNames[1], level->BlockSize, level->textureSet);
				}
			}
		}
		else {
			std::memset(level->promeshGrid, 0, height * width * sizeof(Detail_Mesh*));
		}
		return true;
	}
	return false;
}

// <LegoRR.exe @0042b480>
/// Frees the detail (promesh) grid of a level.
void __cdecl LegoRR::Lego_FreeDetailMeshes(Lego_Level* level)
{
	const uint32 width  = (uint32)level->textureSetSize.width;
	const uint32 height = (uint32)level->textureSetSize.height;

	for (uint32 y = 0; y < height; y++) {
		for (uint32 x = 0; x < width; x++) {
			// No null check here (vanilla).
			Detail_FreeMesh(level->promeshGrid[y * width + x]);
		}
	}
	Gods98::Mem_Free(level->promeshGrid);
	level->promeshGrid = nullptr;
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetRadarMap.
LegoRR::RadarMap* __cdecl LegoRR::noinline(Lego_GetRadarMap)(void)
{
	return Lego_GetRadarMap();
}

VC5_SYMPAD_Y(1, 6357); // the vanilla Lego_LoadMapSet body has no block pointer local

// <LegoRR.exe @0042b850>
/// Registers all floor/roof to wall texture transitions with the map.

void __cdecl LegoRR::Lego_InitTextureMappings(Map3D* map)
{
	// Values read from the binary.
	const SurfaceTexture roofTypes[6] = {
		TEXTURE_TUNNEL, TEXTURE_TUNNEL, TEXTURE_TUNNEL, TEXTURE_TUNNEL, TEXTURE_TUNNEL, TEXTURE_TUNNEL,
	};
	const SurfaceTexture floorTypes[31] = {
		TEXTURE_GROUND, TEXTURE_GROUND, TEXTURE_GROUND, TEXTURE_GROUND,
		TEXTURE_LAVA, TEXTURE_LAVA_NOTHOT, TEXTURE_WATER, TEXTURE_GROUND,
		TEXTURE_FOUNDATION, TEXTURE_FOUNDATION_POWERED,
		TEXTURE_RUBBLE_FULL, TEXTURE_RUBBLE_HIGH, TEXTURE_RUBBLE_MEDIUM, TEXTURE_RUBBLE_LOW,
		TEXTURE_ERODE_LOW, TEXTURE_ERODE_MEDIUM, TEXTURE_ERODE_HIGH, TEXTURE_ERODE_FULL,
		TEXTURE_07, TEXTURE_PATH_BUILD,
		TEXTURE_PATH_4, TEXTURE_PATH_2, TEXTURE_PATH_C, TEXTURE_PATH_3, TEXTURE_PATH_1,
		TEXTURE_PATH_4_POWERED, TEXTURE_PATH_2_POWERED, TEXTURE_PATH_C_POWERED, TEXTURE_PATH_3_POWERED, TEXTURE_PATH_1_POWERED,
		TEXTURE_SLUGHOLE,
	};
	const SurfaceTexture forwardWalls[16] = {
		TEXTURE_WALL_F_IMMOVABLE, TEXTURE_WALL_F_HARD, TEXTURE_WALL_F_MEDIUM, TEXTURE_WALL_F_LOOSE,
		TEXTURE_WALL_F_SOIL, TEXTURE_WALL_F_ORESEAM, TEXTURE_WALL_F_CRYSTALSEAM, TEXTURE_WALL_F_RECHARGESEAM,
		TEXTURE_WALL_F_IMMOVABLE, TEXTURE_WALL_F_HARD, TEXTURE_WALL_F_MEDIUM, TEXTURE_WALL_F_LOOSE,
		TEXTURE_WALL_F_SOIL, TEXTURE_WALL_F_ORESEAM, TEXTURE_WALL_F_CRYSTALSEAM, TEXTURE_WALL_F_RECHARGESEAM,
	};
	const SurfaceTexture reinWalls[5] = {
		TEXTURE_WALL_R_IMMOVABLE, TEXTURE_WALL_R_HARD, TEXTURE_WALL_R_MEDIUM, TEXTURE_WALL_R_LOOSE, TEXTURE_WALL_R_SOIL,
	};
	const SurfaceTexture inCorners[5] = {
		TEXTURE_WALL_C_IMMOVABLE, TEXTURE_WALL_C_HARD, TEXTURE_WALL_C_MEDIUM, TEXTURE_WALL_C_LOOSE, TEXTURE_WALL_C_SOIL,
	};
	const SurfaceTexture reinInCorners[5] = { // Same as inCorners.
		TEXTURE_WALL_C_IMMOVABLE, TEXTURE_WALL_C_HARD, TEXTURE_WALL_C_MEDIUM, TEXTURE_WALL_C_LOOSE, TEXTURE_WALL_C_SOIL,
	};
	const SurfaceTexture outCorners[5] = {
		TEXTURE_WALL_O_IMMOVABLE, TEXTURE_WALL_O_HARD, TEXTURE_WALL_O_MEDIUM, TEXTURE_WALL_O_LOOSE, TEXTURE_WALL_O_SOIL,
	};
	const SurfaceTexture reinOutCorners[5] = { // Same as outCorners.
		TEXTURE_WALL_O_IMMOVABLE, TEXTURE_WALL_O_HARD, TEXTURE_WALL_O_MEDIUM, TEXTURE_WALL_O_LOOSE, TEXTURE_WALL_O_SOIL,
	};
	const SurfaceTexture diagonalWalls[5] = {
		TEXTURE_WALL_GAP, TEXTURE_WALL_GAP, TEXTURE_WALL_GAP, TEXTURE_WALL_GAP, TEXTURE_WALL_GAP,
	};

		uint32 i, j;

	for (i = 0; i < 31; i++) {
		for (j = 0; j < 16; j++) Map3D_AddTextureMapping(map, floorTypes[i], forwardWalls[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], reinWalls[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], inCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], reinInCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], outCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], reinOutCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, floorTypes[i], diagonalWalls[j]);
	}
	for (i = 0; i < 6; i++) {
		for (j = 0; j < 16; j++) Map3D_AddTextureMapping(map, roofTypes[i], forwardWalls[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], reinWalls[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], inCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], reinInCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], outCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], reinOutCorners[j]);
		for (j = 0; j < 5; j++)  Map3D_AddTextureMapping(map, roofTypes[i], diagonalWalls[j]);
	}
}

// <LegoRR.exe @0042bb60>
/// Loads the level's surface texture set, detail meshes and roof texture from the texture set config block.

bool32 __cdecl LegoRR::Lego_LoadTextureSet(Lego_Level* level, const char* keyTexturePath)
{
	Gods98::Config* prop = legoGlobs.config;
	bool32 result = false;

	const char* str = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "surftextwidth", 0));
	if (str != nullptr) str = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "surftextwidth", 0));
	else                str = "";
	sint32 width = std::atoi(str);
	if (width != 0) {
		str = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "surftextheight", 0));
		if (str != nullptr) str = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "surftextheight", 0));
		else                str = "";
		sint32 height = std::atoi(str);
		if (height != 0) {
			level->textureSetSize.width  = width;
			level->textureSetSize.height = height;
			Lego_InitTextureMappings(level->map);
			Map3D_UpdateAllBlockNormals(level->map);

			const char* meshBaseName = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "meshbasename", 0));
			if (meshBaseName != nullptr) {
				const char* textureBaseName = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "texturebasename", 0));
				if (textureBaseName != nullptr) {
					Detail_TextureSet* tset = Detail_LoadTextureSet(textureBaseName, level->textureSetSize.width, level->textureSetSize.height);
					level->textureSet = tset;
					if (tset != nullptr) {
						Map3D_SetTextureSet(level->map, tset);
						if (Lego_LoadDetailMeshes(level, meshBaseName)) {
							const char* roofTexture = Gods98::Config_GetTempStringValue(prop, Gods98::Config_BuildStringID(legoGlobs.gameName, keyTexturePath, "rooftexture", 0));
							if (roofTexture != nullptr) {
								if (Roof_SetTexture(roofTexture)) {
									result = true;
								}
							}
						}
					}
				}
			}
		}
	}
	return result;
}

// <LegoRR.exe @0042bd20>
/// Loads the predug map: exposes caverns (and their surrounding blocks), marks hidden caverns and slug holes.
bool32 __cdecl LegoRR::Lego_LoadPreDugMap(Lego_Level* level, const char* filename, sint32 modifier)
{
	if (filename == nullptr) return false;

	const uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
	if (handle == (uint32)MEMORY_HANDLE_INVALID) return false;

	uint32 width, height;
	MapShared_GetDimensions(handle, &width, &height);
	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	// Border blocks are ignored.
	for (uint32 by = 1; by < height - 1; by++) {
		for (uint32 bx = 1; bx < width - 1; bx++) {
			// type: Lego_PredugType
			const sint32 predug = (sint32)MapShared_GetBlock(handle, bx, by) - modifier;

			if (predug == Lego_PredugType_Cavern_Exposed || predug == Lego_PredugType_SlugHole_Exposed) {
				Level_DestroyWall(level, bx, by, true);

				Point2I DIRECTIONS[9] = {
					{ -1, -1 }, {  0, -1 }, {  1, -1 },
					{  1,  0 }, {  1,  1 }, {  0,  1 },
					{ -1,  1 }, { -1,  0 },
				};
				for (uint32 i = 0; i < 9; i++) {
					blockValue(level, bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y).flags1 |= BLOCK1_INITIALLYEXPOSED;
				}
			}
			else if (predug == Lego_PredugType_Cavern_Hidden || predug == Lego_PredugType_SlugHole_Hidden) {
				blockValue(level, bx, by).flags1 |= BLOCK1_HIDDEN;
			}

			if (predug == Lego_PredugType_SlugHole_Exposed) {
				const Point2I blockPos = { (sint32)bx, (sint32)by };
				blockValue(level, bx, by).flags2 |= BLOCK2_SLUGHOLE_EXPOSED;
				LegoObject_RegisterSlimySlugHole(&blockPos);
			}
			if (predug == Lego_PredugType_SlugHole_Hidden) {
				blockValue(level, bx, by).flags2 |= BLOCK2_SLUGHOLE_HIDDEN;
			}
		}
	}

	Gods98::Mem_FreeHandle(handle);
	return true;
}

// <LegoRR.exe @0042bf40>
bool32 __cdecl LegoRR::Lego_LoadErodeMap(Lego_Level* level, const char* filename)
{

	uint32 handle, width, height, bx, by, erodeType;
	bool32 source;
	Point2I blockPos;

	// One combined early return saves one back-end symbol number (the parity ternary below costs two).
	if (filename == nullptr || (handle = Gods98::File_LoadBinaryHandle(filename, nullptr)) == (uint32)MEMORY_HANDLE_INVALID) return false;

	MapShared_GetDimensions(handle, &width, &height);
	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	for (by = 0; by < height; by++) {
		for (bx = 0; bx < width; bx++) {
			blockPos.x = bx;
			blockPos.y = by;
			erodeType = MapShared_GetBlock(handle, bx, by);
			source = false;
			// The parity is an unnamed temporary in the original (a named one wins ecx over `source`). The
			// identical-value ternary stops the front end folding the byte test into `test al,1`; VC5 removes it
			// later, leaving the original's `mov edx,eax; and edx,1; test dl,dl` with source in ecx.
			if (erodeType != 0 && (uint8)((erodeType % 2) ? (erodeType % 2) : 0) == 0) source = true;
			else erodeType++;
			blockValue(level, bx, by).erodeSpeed = (uint8)(erodeType / 2);
			if (source) Erosion_AddActiveBlock(&blockPos, Gods98::Maths_Rand() % 4);
		}
	}
	Gods98::Mem_FreeHandle(handle);
	return true;

}

// 2 pad symbols (was 4): the vanilla body of Lego_LoadErodeMap above now takes two more of VC5's
// symbol numbers (the local `odd` and one compiler temporary for the assignment inside the
// test), which these pads used to supply to the functions below.
VC5_SYMPAD_Y(3, 6706); // (2) before the stock-form LoadErodeMap parity spelling
// <LegoRR.exe @0042c060>
/// Loads the AI node map.
bool32 __cdecl LegoRR::Lego_LoadAIMap(Lego_Level* level, const char* filename)
{
	if (filename == nullptr) return false;

	const uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
	if (handle == (uint32)MEMORY_HANDLE_INVALID) return false;

	uint32 width, height;
	MapShared_GetDimensions(handle, &width, &height);
	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	for (uint32 by = 0; by < height; by++) {
		for (uint32 bx = 0; bx < width; bx++) {
			blockValue(level, bx, by).aiNode = (uint8)MapShared_GetBlock(handle, bx, by);
		}
	}
	Gods98::Mem_FreeHandle(handle);
	return true;
}

// <LegoRR.exe: address not established>
/// Loads the emerge map: emerge trigger blocks and up to 5 emerge points per trigger.

VC5_SYMPAD_Y(124, 903511);

bool32 __cdecl LegoRR::Lego_LoadEmergeMap(Lego_Level* level, const char* filename)
{
	VC5_SYMPAD_Y(2, 6738);
	if (filename != nullptr) {
		uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
		uint32 width, height;
		if (handle != (uint32)MEMORY_HANDLE_INVALID) {
			MapShared_GetDimensions(handle, &width, &height);
			if (width == level->width && height == level->height) {
				for (uint32 by = 0; by < height; by++) {
					for (uint32 bx = 0; bx < width; bx++) {
						uint32 value = MapShared_GetBlock(handle, bx, by);
						if (value != 0) {
							value--;
							uint32 emergeType = value % 6;
							uint32 emergeID = value / 6;
							if (emergeID + 1 > level->emergeCount) {
								if (level->emergeTriggers == nullptr) {
									level->emergeTriggers = (EmergeTrigger*)Gods98::Mem_Alloc((emergeID + 1) * sizeof(EmergeTrigger));
								}
								else {
									level->emergeTriggers = (EmergeTrigger*)Gods98::Mem_ReAlloc(level->emergeTriggers, (emergeID + 1) * sizeof(EmergeTrigger));
								}
								std::memset(&level->emergeTriggers[level->emergeCount], 0, ((emergeID - level->emergeCount) + 1) * sizeof(EmergeTrigger));
								level->emergeCount = emergeID + 1;
							}
							if (emergeType != 0) {
								level->blocks[by * level->width + bx].flags2 |= BLOCK2_EMERGE_POINT;
								level->emergeTriggers[emergeID].emergePoints[emergeType - 1].blockPos.x = bx;
								level->emergeTriggers[emergeID].emergePoints[emergeType - 1].blockPos.y = by;
								level->emergeTriggers[emergeID].emergePoints[emergeType - 1].used = true;
							}
							else {
								level->blocks[by * level->width + bx].flags2 |= BLOCK2_EMERGE_TRIGGER;
								level->emergeTriggers[emergeID].blockPos.x = bx;
								level->emergeTriggers[emergeID].blockPos.y = by;
							}
						}
					}
				}
				Gods98::Mem_FreeHandle(handle);
				return true;
			}
		}
		Gods98::Mem_FreeHandle(handle);
	}
	return false;
}

VC5_SYMPAD_Y(78, 12566);
// <LegoRR.exe @0042c330>
bool32 __cdecl LegoRR::Level_HandleEmergeTriggers(Lego_Level* level, const Point2I* blockPos, OUT Point2I* emergeBlockPos)
{
    for (uint32 i = 0; i < level->emergeCount; i++) {
        if (blockPos->x == level->emergeTriggers[i].blockPos.x &&
            blockPos->y == level->emergeTriggers[i].blockPos.y &&
            level->emergeTriggers[i].timeout <= 0.0f)
        {
            for (uint32 j = 0; j < EMERGE_MAXPOINTS; j++) {
                if (level->emergeTriggers[i].emergePoints[j].used) {
                    LegoObject* legoObj = LegoObject_TryGenerateRMonster(
                        &legoGlobs.rockMonsterData[level->EmergeCreature],
                        LegoObject_RockMonster, level->EmergeCreature,
                        level->emergeTriggers[i].emergePoints[j].blockPos.x,
                        level->emergeTriggers[i].emergePoints[j].blockPos.y);
                    if (legoObj != nullptr) {
                        level->emergeTriggers[i].timeout = level->EmergeTimeOut;
                        if (emergeBlockPos != nullptr) {
                            emergeBlockPos->x = level->emergeTriggers[i].emergePoints[j].blockPos.x;
                            emergeBlockPos->y = level->emergeTriggers[i].emergePoints[j].blockPos.y;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// <LegoRR.exe @0042c440>
/// Counts down the timeouts of all active emerge triggers.
void __cdecl LegoRR::Level_UpdateEmergeTimeouts(Lego_Level* level, real32 elapsedAbs)
{
	for (uint32 i = 0; i < level->emergeCount; i++) {
		if (level->emergeTriggers[i].timeout > 0.0f) {
			level->emergeTriggers[i].timeout -= elapsedAbs;
		}
	}
}

// <LegoRR.exe @0042c480>

bool32 __cdecl LegoRR::Lego_LoadTerrainMap(Lego_Level* level, const char* filename, sint32 modifier)
{
	uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
	if (handle == (uint32)MEMORY_HANDLE_INVALID)
		return false;

	uint32 width, height;
	MapShared_GetDimensions(handle, &width, &height);

	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	for (uint32 by = 0; by < height; by++) {
		for (uint32 bx = 0; bx < width; bx++) {
			uint32 terrain = MapShared_GetBlock(handle, (int)bx, by);
			terrain = terrain - modifier;
			if (terrain == 5) {
				terrain = 4;
			}
			level->blocks[(int)(bx + by * level->width)].terrain = (uint8)terrain;
			uint8 terrainType = level->blocks[(int)(bx + by * level->width)].terrain;
			if (terrainType == 6) {
				level->blocks[(int)(bx + by * level->width)].erodeStage = 4;
			}
			else if (terrainType == 11) {
				Point2I seamPos;
				seamPos.x = (int)bx;
				seamPos.y = by;
				LegoObject_RegisterRechargeSeam(&seamPos);
				Level_BlockActivity_Create(level, &seamPos, 1);
			}
		}
	}
	Gods98::Mem_FreeHandle(handle);
	return true;
}

// <LegoRR.exe @0042c5b0>
/// Gets the number of crystals/ore (by level) contained in a block's seam/wall, returns false if none.
bool32 __cdecl LegoRR::Lego_GetBlockCryOre(const Point2I* blockPos, OUT uint32* crystalLv0, OUT uint32* crystalLv1, OUT uint32* oreLv0, OUT uint32* oreLv1)
{
	uint32 cryOre = (uint32)blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).cryOre;

	/// NOTE: Vanilla does not bounds check this table (cryOre types above 20 read past it).
	const uint32 CRYORE_COUNTS[5] = { 1, 3, 5, 10, 25 };

	*oreLv1 = 0;
	*oreLv0 = 0;
	*crystalLv1 = 0;
	*crystalLv0 = 0;
	if (cryOre-- == 0) {
		return false;
	}

	const uint32 count = CRYORE_COUNTS[cryOre / 4];
	switch (cryOre % 4) {
	case 0: *crystalLv0 = count; break;
	case 1: *oreLv0     = count; break;
	case 2: *crystalLv1 = count; break;
	case 3: *oreLv1     = count; break;
	}
	return true;
}

// <LegoRR.exe @0042c6a0>
/// Loads the crystal/ore map.
bool32 __cdecl LegoRR::Lego_LoadCryOreMap(Lego_Level* level, const char* filename, sint8 modifier)
{
	/// NOTE: Unlike the other map loaders, vanilla does not check for a null filename here.
	const uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
	if (handle == (uint32)MEMORY_HANDLE_INVALID) return false;

	uint32 width, height;
	MapShared_GetDimensions(handle, &width, &height);
	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	for (uint32 by = 0; by < height; by++) {
		for (uint32 bx = 0; bx < width; bx++) {
			blockValue(level, bx, by).cryOre = (Lego_CryOreType)((uint8)MapShared_GetBlock(handle, bx, by) - (uint8)modifier);
		}
	}
	Gods98::Mem_FreeHandle(handle);
	return true;
}

// <LegoRR.exe @0042c760>
/// Loads the path map: 2 = power path, 1 = rubble (on floor blocks only).

// Stock body: Fallin-style nested loader with AITask_DoClearTypeAction expanded inline
// (its matched body, including the Lego_GetLevel() reloads).
bool32 __cdecl LegoRR::Lego_LoadPathMap(Lego_Level* level, const char* filename, sint32 modifier)
{
	uint32 handle;
	uint32 bx, by;
	sint32 pathType;
	Point2I blockPos;

	if (filename != nullptr) {
		if ((handle = Gods98::File_LoadBinaryHandle(filename, nullptr)) != (uint32)-1) {
			uint32 height, width;
			MapShared_GetDimensions(handle, &width, &height);
			if (width == level->width && height == level->height) {
				for (by = 0; by < height; by++) {
					for (bx = 0; bx < width; bx++) {
						blockPos.x = bx;
						blockPos.y = by;
						pathType = MapShared_GetBlock(handle, bx, by) - modifier;
						if (blockValue(level, bx, by).flags1 & BLOCK1_FLOOR) {
							if (pathType == 2) {
								blockValue(level, bx, by).flags1 |= BLOCK1_PATH;
							}
							else if (pathType == 1) {
								Lego_Level* currLevel = Lego_GetLevel();
								if (!(blockValue(currLevel, blockPos.x, blockPos.y).flags1 & BLOCK1_BUILDINGSOLID) &&
									!(blockValue(currLevel, blockPos.x, blockPos.y).flags2 & BLOCK2_TOOLSTORE) &&
									!(blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 & BLOCK1_BUILDINGPATH) &&
									!Construction_Zone_ExistsAtBlock(&blockPos))
								{
									blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_CLEARED;
									blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_PATH;
									blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_LAYEDPATH;
									LegoObject_RequestPowerGridUpdate();
									AITask_RemoveAttackPathReferences(&blockPos);
									File_ErrorFile((char*)&blockPos);
									for (pathType = 0; pathType < 4; pathType++) {
										AITask_DoClear_AtPosition(&blockPos, Message_ClearInitialComplete);
									}
									blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 |= BLOCK1_RUBBLE_FULL;
								}
							}
						}
					}
				}
				Gods98::Mem_FreeHandle(handle);
				return true;
			}
			Gods98::Mem_FreeHandle(handle);
		}
	}
	return false;
}

// <LegoRR.exe @0042c9d0>
bool32 __cdecl LegoRR::Lego_LoadFallinMap(Lego_Level* level, const char* filename)
{
	uint32 handle;
	uint32 bx, by;
	uint32 fallinType;

	legoGlobs.fallinMapUsed = false;

	if (filename != nullptr) {
		if ((handle = Gods98::File_LoadBinaryHandle(filename, nullptr)) != (uint32)-1) {
			uint32 height, width;
			MapShared_GetDimensions(handle, &width, &height);
			if (width == level->width && height == level->height) {
				for (by = 0; by < height; by++) {
					for (bx = 0; bx < width; bx++) {
						fallinType = MapShared_GetBlock(handle, bx, by);
						blockValue(level, bx, by).fallinWaitTime = 0;
						if (fallinType != 0) {
							blockValue(level, bx, by).fallinWaitTime = fallinType;
							blockValue(level, bx, by).fallinTimer = (real32)((uint32)blockValue(level, bx, by).randomness % (fallinType * legoGlobs.fallinGlobalWaitTime * 25));
							blockValue(level, bx, by).fallinCaveIns = false;
							if (fallinType > 4) {
								blockValue(level, bx, by).fallinWaitTime = fallinType - 4;
								blockValue(level, bx, by).fallinCaveIns = true;
							}
						}
					}
				}
				legoGlobs.fallinMapUsed = true;
				Gods98::Mem_FreeHandle(handle);
				return true;
			}
			Gods98::Mem_FreeHandle(handle);
		}
	}
	return false;
}

// <LegoRR.exe @0042cb70>

void __cdecl LegoRR::Lego_UpdateFallins(real32 elapsedWorld)
{
	Lego_Level* level = noinline(Lego_GetLevel)();

	if (legoGlobs.fallinMapUsed && level->width != 0 && level->height != 0) {
		uint32 width = level->width;
		uint32 height = level->height;

		for (uint32 by = 0; by < height; by++) {
			for (uint32 bx = 0; bx < width; bx++) {
				Point2I blockPos = { (sint32)bx, (sint32)by };

				if (blockValue(level, bx, by).fallinWaitTime != 0) {
					blockValue(level, bx, by).fallinTimer = elapsedWorld + blockValue(level, bx, by).fallinTimer;

					if ((real32)(blockValue(level, bx, by).fallinWaitTime * legoGlobs.fallinGlobalWaitTime * STANDARD_FRAMERATEI) < blockValue(level, bx, by).fallinTimer) {
						blockValue(level, bx, by).fallinTimer = 0.0f;

						if (Fallin_TryGenerateLandSlide(&blockPos, blockValue(level, bx, by).fallinCaveIns)) {
							Info_Send(Info_Landslide, nullptr, nullptr, &blockPos);
						}
					}
				}
			}
		}
	}
}

// <LegoRR.exe @0042cc90>
/// Loads the block pointers (tutorial) map.
bool32 __cdecl LegoRR::Lego_LoadBlockPointersMap(Lego_Level* level, const char* filename, sint32 modifier)
{
	if (filename == nullptr) return false;

	uint32 handle = Gods98::File_LoadBinaryHandle(filename, nullptr);
	if (handle == (uint32)MEMORY_HANDLE_INVALID) return false;

	uint32 width, height;
	MapShared_GetDimensions(handle, &width, &height);
	if (width != level->width || height != level->height) {
		Gods98::Mem_FreeHandle(handle);
		return false;
	}

	for (uint32 by = 0; by < height; by++) {
		for (uint32 bx = 0; bx < width; bx++) {
			sint32 value = MapShared_GetBlock(handle, bx, by) - modifier;
			blockValue(level, bx, by).blockpointer = (uint8)value;
		}
	}
	Gods98::Mem_FreeHandle(handle);
	return true;
}

// <LegoRR.exe @0042cd50>
/// Looks up an upgrade part model by name (case-insensitive).
LegoRR::Upgrade_PartModel* __cdecl LegoRR::Lego_GetUpgradePartModel(const char* upgradeName)
{
	for (uint32 i = 0; i < legoGlobs.upgradeCount; i++) {
		if (::_stricmp(upgradeName, legoGlobs.upgradeName[i]) == 0) {
			return &legoGlobs.upgradeData[i];
		}
	}
	return nullptr;
}

// <LegoRR.exe @0042cda0>
/// Loads all VehicleTypes models and their names from the config, returns false on failure.
bool32 __cdecl LegoRR::Lego_LoadVehicleTypes(void)
{
	legoGlobs.vehicleCount = 0;

	uint32 index = 0;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "VehicleTypes"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		legoGlobs.vehicleCount++;
	}

	if (legoGlobs.vehicleCount == 0) return false;

	legoGlobs.vehicleData = (VehicleModel*)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(VehicleModel));
	if (legoGlobs.vehicleData == nullptr) return false;

	legoGlobs.vehicleName = (char**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(char*));
	if (legoGlobs.vehicleName != nullptr) {

		const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "VehicleTypes"));
		while (prop != nullptr && Vehicle_Load(&legoGlobs.vehicleData[index], (LegoObject_ID)index, legoGlobs.rootCont, prop->dataString, legoGlobs.gameName)) {
			Vehicle_Hide(&legoGlobs.vehicleData[index], true);
			legoGlobs.vehicleName[index] = (char*)Gods98::Mem_Alloc(std::strlen(prop->itemName) + 1);

			std::memcpy(legoGlobs.vehicleName[index], prop->itemName, std::strlen(prop->itemName) + 1);

			index++;
			prop = Gods98::Config_GetNextItem(prop);
		}
		if (prop == nullptr) {
			return true;
		}
		/// NOTE: Vanilla leaves the freed pointers (and count) assigned, and leaks the names already copied.
		Gods98::Mem_Free(legoGlobs.vehicleName);
	}
	Gods98::Mem_Free(legoGlobs.vehicleData);
	return false;
}

// <LegoRR.exe @0042cf50>
/// Loads all MiniFigureTypes models and their names from the config, returns false on failure.
bool32 __cdecl LegoRR::Lego_LoadMiniFigureTypes(void)
{
	legoGlobs.miniFigureCount = 0;

	uint32 index = 0;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "MiniFigureTypes"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		legoGlobs.miniFigureCount++;
	}

	if (legoGlobs.miniFigureCount == 0) return false;

	legoGlobs.miniFigureData = (CreatureModel*)Gods98::Mem_Alloc(legoGlobs.miniFigureCount * sizeof(CreatureModel));
	if (legoGlobs.miniFigureData == nullptr) return false;

	legoGlobs.miniFigureName = (char**)Gods98::Mem_Alloc(legoGlobs.miniFigureCount * sizeof(char*));
	if (legoGlobs.miniFigureName != nullptr) {

		const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "MiniFigureTypes"));
		while (prop != nullptr && Creature_Load(&legoGlobs.miniFigureData[index], (LegoObject_ID)index, legoGlobs.rootCont, prop->dataString, legoGlobs.gameName)) {
			Creature_Hide(&legoGlobs.miniFigureData[index], true);
			legoGlobs.miniFigureName[index] = (char*)Gods98::Mem_Alloc(std::strlen(prop->itemName) + 1);

			std::memcpy(legoGlobs.miniFigureName[index], prop->itemName, std::strlen(prop->itemName) + 1);

			index++;
			prop = Gods98::Config_GetNextItem(prop);
		}
		if (prop == nullptr) {
			return true;
		}
		/// NOTE: Vanilla leaves the freed pointers (and count) assigned, and leaks the names already copied.
		Gods98::Mem_Free(legoGlobs.miniFigureName);
	}
	Gods98::Mem_Free(legoGlobs.miniFigureData);
	return false;
}

// <LegoRR.exe @0042d100>
/// Loads all RockMonsterTypes models and their names from the config, returns false on failure.

bool32 __cdecl LegoRR::Lego_LoadRockMonsterTypes(void)
{
	legoGlobs.rockMonsterCount = 0;
	uint32 index = 0;
	for (const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, "RockMonsterTypes", 0));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		legoGlobs.rockMonsterCount++;
	}

	if (legoGlobs.rockMonsterCount == 0) return false;

	legoGlobs.rockMonsterData = (CreatureModel*)Gods98::Mem_Alloc(legoGlobs.rockMonsterCount * sizeof(CreatureModel));
	if (legoGlobs.rockMonsterData == nullptr) return false;

	legoGlobs.rockMonsterName = (char**)Gods98::Mem_Alloc(legoGlobs.rockMonsterCount * sizeof(char*));
	if (legoGlobs.rockMonsterName != nullptr) {
		const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, "RockMonsterTypes", 0));
		while (prop != nullptr && Creature_Load(&legoGlobs.rockMonsterData[index], (LegoObject_ID)index, legoGlobs.rootCont, prop->dataString, legoGlobs.gameName)) {
			Creature_Hide(&legoGlobs.rockMonsterData[index], true);
			legoGlobs.rockMonsterName[index] = (char*)Gods98::Mem_Alloc(std::strlen(prop->itemName) + 1);
			std::memcpy(legoGlobs.rockMonsterName[index], prop->itemName, std::strlen(prop->itemName) + 1);
			index++;
			prop = Gods98::Config_GetNextItem(prop);
		}
		if (prop == nullptr) {
			return true;
		}
		/// NOTE: Vanilla leaves the freed pointers (and count) assigned, and leaks the names already copied.
		Gods98::Mem_Free(legoGlobs.rockMonsterName);
	}
	Gods98::Mem_Free(legoGlobs.rockMonsterData);
	return false;
}

// <LegoRR.exe @0042d2b0>
/// Loads all BuildingTypes models and their names from the config, returns false on failure.
bool32 __cdecl LegoRR::Lego_LoadBuildingTypes(void)
{
	legoGlobs.buildingCount = 0;

	uint32 index = 0;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "BuildingTypes"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		legoGlobs.buildingCount++;
	}

	if (legoGlobs.buildingCount == 0) return false;

	legoGlobs.buildingData = (BuildingModel*)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(BuildingModel));
	if (legoGlobs.buildingData == nullptr) return false;

	legoGlobs.buildingName = (char**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(char*));
	if (legoGlobs.buildingName != nullptr) {

		const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "BuildingTypes"));
		while (prop != nullptr && Building_Load(&legoGlobs.buildingData[index], (LegoObject_ID)index, legoGlobs.rootCont, prop->dataString, legoGlobs.gameName)) {
			Building_Hide(&legoGlobs.buildingData[index], true);
			legoGlobs.buildingName[index] = (char*)Gods98::Mem_Alloc(std::strlen(prop->itemName) + 1);

			std::memcpy(legoGlobs.buildingName[index], prop->itemName, std::strlen(prop->itemName) + 1);

			index++;
			prop = Gods98::Config_GetNextItem(prop);
		}
		if (prop == nullptr) {
			return true;
		}
		/// NOTE: Vanilla leaves the freed pointers (and count) assigned, and leaks the names already copied.
		Gods98::Mem_Free(legoGlobs.buildingName);
	}
	Gods98::Mem_Free(legoGlobs.buildingData);
	return false;
}

// <LegoRR.exe @0042d460>
/// Loads all UpgradeTypes models and their names from the config, returns false on failure.
bool32 __cdecl LegoRR::Lego_LoadUpgradeTypes(void)
{
	legoGlobs.upgradeCount = 0;

	uint32 index = 0;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "UpgradeTypes"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		legoGlobs.upgradeCount++;
	}

	if (legoGlobs.upgradeCount == 0) return false;

	legoGlobs.upgradeData = (Upgrade_PartModel*)Gods98::Mem_Alloc(legoGlobs.upgradeCount * sizeof(Upgrade_PartModel));
	if (legoGlobs.upgradeData == nullptr) return false;

	legoGlobs.upgradeName = (char**)Gods98::Mem_Alloc(legoGlobs.upgradeCount * sizeof(char*));
	if (legoGlobs.upgradeName != nullptr) {

		const Gods98::Config* prop = Gods98::Config_FindArray(legoGlobs.config, Config_ID(legoGlobs.gameName, "UpgradeTypes"));
		/// NOTE: Vanilla does not check for upgrade part load failure.
		while (prop != nullptr) {
			Upgrade_Part_Load(&legoGlobs.upgradeData[index], (LegoObject_ID)index, legoGlobs.rootCont, prop->dataString);
			Upgrade_Part_Hide(&legoGlobs.upgradeData[index], true);
			legoGlobs.upgradeName[index] = (char*)Gods98::Mem_Alloc(std::strlen(prop->itemName) + 1);

			std::memcpy(legoGlobs.upgradeName[index], prop->itemName, std::strlen(prop->itemName) + 1);

			index++;
			prop = Gods98::Config_GetNextItem(prop);
		}
		if (prop == nullptr) {
			return true;
		}
		/// NOTE: Vanilla leaves the freed pointers (and count) assigned, and leaks the names already copied.
		Gods98::Mem_Free(legoGlobs.upgradeName);
	}
	Gods98::Mem_Free(legoGlobs.upgradeData);
	return false;
}

// <LegoRR.exe @0042d600>
/// Loads the display names (ObjectNames) of all object types.
void __cdecl LegoRR::Lego_LoadObjectNames(const Gods98::Config* config)
{
	legoGlobs.langVehicle_name = (char**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.vehicleCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", legoGlobs.vehicleName[id]));
		legoGlobs.langVehicle_name[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langMiniFigure_name = (char**)Gods98::Mem_Alloc(legoGlobs.miniFigureCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.miniFigureCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", legoGlobs.miniFigureName[id]));
		legoGlobs.langMiniFigure_name[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langRockMonster_name = (char**)Gods98::Mem_Alloc(legoGlobs.rockMonsterCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.rockMonsterCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", legoGlobs.rockMonsterName[id]));
		legoGlobs.langRockMonster_name[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langBuilding_name = (char**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.buildingCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", legoGlobs.buildingName[id]));
		legoGlobs.langBuilding_name[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langUpgrade_name = (char**)Gods98::Mem_Alloc(legoGlobs.upgradeCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.upgradeCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", legoGlobs.upgradeName[id]));
		if (str != nullptr) {
			legoGlobs.langUpgrade_name[id] = Gods98::Util_RemoveUnderscores(str);
		}
		/// NOTE: Vanilla always overwrites the upgrade name with null afterwards (leaking any loaded name).
		legoGlobs.langUpgrade_name[id] = nullptr;
	}

	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "PowerCrystal"))) {
		legoGlobs.langPowerCrystal_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "Ore"))) {
		legoGlobs.langOre_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "ProcessedOre"))) {
		legoGlobs.langProcessedOre_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "Dynamite"))) {
		legoGlobs.langDynamite_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "Barrier"))) {
		legoGlobs.langBarrier_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "ElectricFence"))) {
		legoGlobs.langElectricFence_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "SpiderWeb"))) {
		legoGlobs.langSpiderWeb_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "OohScary"))) {
		legoGlobs.langOohScary_name = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectNames", "Path"))) {
		legoGlobs.langPath_name = Gods98::Util_RemoveUnderscores(str);
	}
}

// <LegoRR.exe @0042da20>
/// Loads the display names with articles (ObjectTheNames) of all object types.
void __cdecl LegoRR::Lego_LoadObjectTheNames(const Gods98::Config* config)
{
	legoGlobs.langVehicle_theName = (char**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.vehicleCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", legoGlobs.vehicleName[id]));
		legoGlobs.langVehicle_theName[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langMiniFigure_theName = (char**)Gods98::Mem_Alloc(legoGlobs.miniFigureCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.miniFigureCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", legoGlobs.miniFigureName[id]));
		legoGlobs.langMiniFigure_theName[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langRockMonster_theName = (char**)Gods98::Mem_Alloc(legoGlobs.rockMonsterCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.rockMonsterCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", legoGlobs.rockMonsterName[id]));
		legoGlobs.langRockMonster_theName[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langBuilding_theName = (char**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.buildingCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", legoGlobs.buildingName[id]));
		legoGlobs.langBuilding_theName[id] = Gods98::Util_RemoveUnderscores(str);
	}

	legoGlobs.langUpgrade_theName = (char**)Gods98::Mem_Alloc(legoGlobs.upgradeCount * sizeof(char*));
	for (uint32 id = 0; id < legoGlobs.upgradeCount; id++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", legoGlobs.upgradeName[id]));
		if (str != nullptr) {
			legoGlobs.langUpgrade_theName[id] = Gods98::Util_RemoveUnderscores(str);
		}
		/// NOTE: Vanilla always overwrites the upgrade name with null afterwards (leaking any loaded name).
		legoGlobs.langUpgrade_theName[id] = nullptr;
	}

	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "PowerCrystal"))) {
		legoGlobs.langPowerCrystal_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "Ore"))) {
		legoGlobs.langOre_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "ProcessedOre"))) {
		legoGlobs.langProcessedOre_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "Dynamite"))) {
		legoGlobs.langDynamite_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "Barrier"))) {
		legoGlobs.langBarrier_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "ElectricFence"))) {
		legoGlobs.langElectricFence_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "SpiderWeb"))) {
		legoGlobs.langSpiderWeb_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "OohScary"))) {
		legoGlobs.langOohScary_theName = Gods98::Util_RemoveUnderscores(str);
	}
	if (const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(legoGlobs.gameName, "ObjectTheNames", "Path"))) {
		legoGlobs.langPath_theName = Gods98::Util_RemoveUnderscores(str);
	}
}

// <LegoRR.exe @0042de40>
/// Moves the camera to an object or block (instantly or smoothly), keeping it inside the mouse scroll border.
void __cdecl LegoRR::Lego_Goto(OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos, bool32 smooth)
{
	Lego_Level* level = Lego_GetLevel();
	legoGlobs.gotoSmooth = smooth;

	Point2I targetBlockPos;
	if (liveObj != nullptr) {
		if (smooth) {
			LegoObject_GetPosition(liveObj, &legoGlobs.gotoTargetPos.x, &legoGlobs.gotoTargetPos.y);
		}
		else {
			LegoObject_GetPosition(liveObj, &legoGlobs.gotoNewPos.x, &legoGlobs.gotoNewPos.y);
		}
		LegoObject_GetBlockPos(liveObj, &targetBlockPos.x, &targetBlockPos.y);
	}
	else {
		if (smooth) {
			Map3D_BlockToWorldPos(legoGlobs.currLevel->map, blockPos->x, blockPos->y, &legoGlobs.gotoTargetPos.x, &legoGlobs.gotoTargetPos.y);
		}
		else {
			Map3D_BlockToWorldPos(legoGlobs.currLevel->map, blockPos->x, blockPos->y, &legoGlobs.gotoNewPos.x, &legoGlobs.gotoNewPos.y);
		}
		targetBlockPos = *blockPos;
	}

	sint32 scrollBX = targetBlockPos.x;
	sint32 scrollBY = targetBlockPos.y;
	if (targetBlockPos.x < Camera_GetMouseScrollIndent()) {
		scrollBX = Camera_GetMouseScrollIndent();
	}
	if (targetBlockPos.x >= (sint32)(level->map->blockWidth - Camera_GetMouseScrollIndent())) {
		scrollBX = (level->map->blockWidth - Camera_GetMouseScrollIndent()) - 1;
	}
	if (targetBlockPos.y < Camera_GetMouseScrollIndent()) {
		scrollBY = Camera_GetMouseScrollIndent();
	}
	if (targetBlockPos.y >= (sint32)(level->map->blockHeight - Camera_GetMouseScrollIndent())) {
		scrollBY = (level->map->blockHeight - Camera_GetMouseScrollIndent()) - 1;
	}

	if (targetBlockPos.x != scrollBX || targetBlockPos.y != scrollBY) {
		if (smooth) {
			Map3D_BlockToWorldPos(legoGlobs.currLevel->map, scrollBX, scrollBY, &legoGlobs.gotoTargetPos.x, &legoGlobs.gotoTargetPos.y);
		}
		else {
			Map3D_BlockToWorldPos(legoGlobs.currLevel->map, scrollBX, scrollBY, &legoGlobs.gotoNewPos.x, &legoGlobs.gotoNewPos.y);
		}
	}

	legoGlobs.flags1 |= GAME1_CAMERAGOTO;
}

// <LegoRR.exe @0042dfc0>
/// Removes an object from the record objects table (clears its slot).
void __cdecl LegoRR::Lego_RemoveRecordObject(LegoObject* liveObj)
{
	for (uint32 i = 0; i < legoGlobs.recordObjsCount; i++) {
		if (liveObj == legoGlobs.recordObjs[i]) {
			legoGlobs.recordObjs[i] = nullptr;
		}
	}
}

// <LegoRR.exe @0042dff0>
/// Gets a recorded object by index, returns false if out of range or the slot is empty.
bool32 __cdecl LegoRR::Lego_GetRecordObject(uint32 recordObjPtr, OUT LegoObject** liveObj)
{
	if (recordObjPtr < legoGlobs.recordObjsCount) {
		*liveObj = legoGlobs.recordObjs[recordObjPtr];
		if (*liveObj != nullptr) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0042e8b0>
/// Looks up an object type, ID, and optionally its model by its config name (rock monsters are checked first).

bool32 __cdecl LegoRR::Lego_GetObjectByName(const char* objName, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID, OPTIONAL OUT ObjectModel** objModel)
{
	uint32 i;

	*objID = (LegoObject_ID)0;

	for (i = 0; i < legoGlobs.rockMonsterCount; i++) {
		if (!::_stricmp(legoGlobs.rockMonsterName[i], objName)) {
			*objType = LegoObject_RockMonster;
			*objID = (LegoObject_ID)i;
			if (objModel) *objModel = &legoGlobs.rockMonsterData[i];
			return true;
		}
	}
	if (!::_stricmp("tvcamera", objName)) {
		*objType = LegoObject_TVCamera;
		if (objModel) *objModel = (ObjectModel*)nullptr;
		return true;
	}
	if (!::_stricmp("PowerCrystal", objName)) {
		*objType = LegoObject_PowerCrystal;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contCrystal;
		return true;
	}
	if (!::_stricmp("Ore", objName)) {
		*objType = LegoObject_Ore;
		*objID = (LegoObject_ID)0;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contOresTable[0];
		return true;
	}
	if (!::_stricmp("ProcessedOre", objName)) {
		*objType = LegoObject_Ore;
		*objID = (LegoObject_ID)1;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contOresTable[1];
		return true;
	}
	if (!::_stricmp("Boulder", objName)) {
		*objType = LegoObject_Boulder;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contBoulder;
		return true;
	}
	if (!::_stricmp("Pusher", objName)) {
		*objType = LegoObject_Pusher;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contPusher;
		return true;
	}
	if (!::_stricmp("LaserShot", objName)) {
		*objType = LegoObject_LaserShot;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contLaserShot;
		return true;
	}
	if (!::_stricmp("Freezer", objName)) {
		*objType = LegoObject_Freezer;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contFreezer;
		return true;
	}
	if (!::_stricmp("Dynamite", objName)) {
		*objType = LegoObject_Dynamite;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contDynamite;
		return true;
	}
	if (!::_stricmp("ElectricFence", objName)) {
		*objType = LegoObject_ElectricFence;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contElectricFence;
		return true;
	}
	if (!::_stricmp("SpiderWeb", objName)) {
		*objType = LegoObject_SpiderWeb;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contSpiderWeb;
		return true;
	}
	if (!::_stricmp("Barrier", objName)) {
		*objType = LegoObject_Barrier;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contBarrier;
		return true;
	}
	if (!::_stricmp("OohScary", objName)) {
		*objType = LegoObject_OohScary;
		if (objModel) *objModel = (ObjectModel*)legoGlobs.contOohScary;
		return true;
	}
	if (!::_stricmp("Path", objName)) {
		*objType = LegoObject_Path;
		if (objModel) *objModel = (ObjectModel*)nullptr;
		return true;
	}
	for (i = 0; i < legoGlobs.vehicleCount; i++) {
		if (!::_stricmp(legoGlobs.vehicleName[i], objName)) {
			*objType = LegoObject_Vehicle;
			*objID = (LegoObject_ID)i;
			if (objModel) *objModel = &legoGlobs.vehicleData[i];
			return true;
		}
	}
	for (i = 0; i < legoGlobs.miniFigureCount; i++) {
		if (!::_stricmp(legoGlobs.miniFigureName[i], objName)) {
			*objType = LegoObject_MiniFigure;
			*objID = (LegoObject_ID)i;
			if (objModel) *objModel = &legoGlobs.miniFigureData[i];
			return true;
		}
	}
	for (i = 0; i < legoGlobs.buildingCount; i++) {
		if (!::_stricmp(legoGlobs.buildingName[i], objName)) {
			*objType = LegoObject_Building;
			*objID = (LegoObject_ID)i;
			if (objModel) *objModel = &legoGlobs.buildingData[i];
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0042ed70>
/// Gets the model of an object type and ID, returns false for types without models.
BOOL __cdecl LegoRR::Lego_GetObjectTypeModel(LegoObject_Type objType, LegoObject_ID objID, OUT ObjectModel** objModel)
{
	if (objType == LegoObject_TVCamera) {
		*objModel = nullptr;
		return TRUE;
	}
	if (objType == LegoObject_PowerCrystal) {
		*objModel = legoGlobs.contCrystal;
		return TRUE;
	}
	if (objType == LegoObject_Ore) {
		*objModel = legoGlobs.contOresTable[objID];
		return TRUE;
	}
	if (objType == LegoObject_Dynamite) {
		*objModel = legoGlobs.contDynamite;
		return TRUE;
	}
	if (objType == LegoObject_Barrier) {
		*objModel = legoGlobs.contBarrier;
		return TRUE;
	}
	if (objType == LegoObject_ElectricFence) {
		*objModel = legoGlobs.contElectricFence;
		return TRUE;
	}
	if (objType == LegoObject_SpiderWeb) {
		*objModel = legoGlobs.contSpiderWeb;
		return TRUE;
	}
	if (objType == LegoObject_OohScary) {
		*objModel = legoGlobs.contOohScary;
		return TRUE;
	}
	if (objType == LegoObject_Path) {
		*objModel = nullptr;
		return TRUE;
	}
	if (objType == LegoObject_Boulder) {
		*objModel = legoGlobs.contBoulder;
		return TRUE;
	}
	if (objType == LegoObject_Vehicle) {
		*objModel = (ObjectModel *)(legoGlobs.vehicleData + objID);
		return TRUE;
	}
	if (objType == LegoObject_MiniFigure) {
		*objModel = (ObjectModel *)(legoGlobs.miniFigureData + objID);
		return TRUE;
	}
	if (objType == LegoObject_RockMonster) {
		*objModel = (ObjectModel *)(legoGlobs.rockMonsterData + objID);
		return TRUE;
	}
	if (objType == LegoObject_Building) {
		*objModel = (ObjectModel *)(legoGlobs.buildingData + objID);
		return TRUE;
	}
	if (objType == LegoObject_Pusher) {
		*objModel = legoGlobs.contPusher;
		return TRUE;
	}
	if (objType == LegoObject_LaserShot) {
		*objModel = legoGlobs.contLaserShot;
		return TRUE;
	}
	if (objType == LegoObject_Freezer) {
		*objModel = legoGlobs.contFreezer;
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @0042ef40>
/// Returns the number of object IDs (models) available for an object type.
uint32 __cdecl LegoRR::Lego_GetObjectTypeIDCount(LegoObject_Type objType)
{
	uint32 result = (uint32)(objType - 1);
	switch (objType) {
	case LegoObject_MiniFigure:  return legoGlobs.miniFigureCount;
	case LegoObject_Vehicle:     return legoGlobs.vehicleCount;
	case LegoObject_RockMonster: return legoGlobs.rockMonsterCount;
	case LegoObject_Building:    return legoGlobs.buildingCount;
	case LegoObject_UpgradePart: return legoGlobs.upgradeCount;
	case LegoObject_Ore:         return 2; // Ore and processed ore (studs).
	case LegoObject_Boulder:
	case LegoObject_PowerCrystal:
	case LegoObject_Dynamite:
	case LegoObject_Barrier:
	case LegoObject_ElectricFence:
	case LegoObject_SpiderWeb:
	case LegoObject_OohScary:
	case LegoObject_ElectricFenceStud:
	case LegoObject_Path:
	case LegoObject_Pusher:
	case LegoObject_Freezer:
	case LegoObject_IceCube:
	case LegoObject_LaserShot:
		result = 1;
		break;
	}
	return result;
}

VC5_SYMPAD_Y(128, 904502); VC5_SYMPAD_Y(128, 954502); VC5_SYMPAD_Y(128, 1004502); VC5_SYMPAD_Y(99, 1054502);


// <LegoRR.exe @0042efc0>
/// Old movie playback, supports playing at a screen position (unskippable, unscaled).
void __cdecl LegoRR::Lego_PlayMovie_old(const char* fName, OPTIONAL const Point2F* screenPt)
{
	if (fName != nullptr) {
		Gods98::Movie_t* mov = Gods98::Movie_Load(fName);
		if (mov != nullptr) {
			Rect2I rect;
			bool32 fullScreen;
			if (screenPt != nullptr) {
				uint32 width, height;
				Gods98::Movie_GetSize(mov, &width, &height);
				rect.left   = (sint32)screenPt->x;
				rect.top    = (sint32)screenPt->y;
				rect.right  = (sint32)((real64)(sint64)width  + (real64)screenPt->x);
				rect.bottom = (sint32)((real64)(sint64)height + (real64)screenPt->y);
				fullScreen = false;
			}
			else {
				fullScreen = true;
			}

			if (!fullScreen) Gods98::DirectDraw_ReturnFrontBuffer();

			while (Gods98::Movie_Update(mov, 1.0f, (fullScreen ? nullptr : &rect))) {
				Gods98::Main_LoopUpdate(fullScreen);
			}
			Gods98::Movie_Free(mov);
		}
	}
}

// <LegoRR.exe @0042f0c0>
const char* __cdecl LegoRR::Level_Free(void)
{
	Lego_Level* level = legoGlobs.currLevel;
	const char* nextLevelName = nullptr;

	if (legoGlobs.currLevel != nullptr) {
		Gods98::Mem_Free((legoGlobs.currLevel)->emergeTriggers);
		if (legoGlobs.EndGameAVI1 != nullptr) {
			Gods98::Mem_Free(legoGlobs.EndGameAVI1);
		}
		if (legoGlobs.EndGameAVI2 != nullptr) {
			Gods98::Mem_Free(legoGlobs.EndGameAVI2);
		}
		Gods98::Mem_Free(level->FullName);

		// Statement order and one flag per statement as in stock 0x0042f0c0 (VC5 schedules the stores from it).
		legoGlobs.flags1 &= ~GAME1_CAMERAGOTO;
		legoGlobs.gotoSmooth = false;
		legoGlobs.objTeleportQueue_COUNT = 0;
		objectGlobs.startFPMiniFigure = nullptr;
		objectGlobs.cycleUnitCount = 0;
		objectGlobs.cycleBuildingCount = 0;
		objectGlobs.flags &= ~LegoObject_GlobFlags::OBJECT_GLOB_FLAG_CYCLEUNITS;
		legoGlobs.flags1 &= ~GAME1_LEVELENDING;
		legoGlobs.flags2 &= ~GAME2_LEVELEXITING;
		legoGlobs.flags2 &= ~GAME2_NOMULTISELECT;

		Lego_SetCallToArmsOn(false);

		legoGlobs.flags2 &= ~GAME2_ATTACKDEFER;
		legoGlobs.flags1 &= ~GAME1_LASERTRACKER;
		legoGlobs.flags2 &= ~GAME2_MESSAGE_HASNEXT;
		legoGlobs.flags2 &= ~GAME2_MESSAGE_HASREPEAT;
		legoGlobs.flags2 &= ~GAME2_MENU_HASNEXT;

		// These fields have been replaced by the above vectors, but clear anyway for sanity.

		legoGlobs.poweredBlockCount = 0;
		legoGlobs.unpoweredBlockCount = 0;

		Camera_Shake(legoGlobs.cameraMain, 0.0f, 0.0f);
		Camera_SetZoom(legoGlobs.cameraMain, 200.0f);

		Smoke_RemoveAll();
		Lego_StopUserAction();

		nextLevelName = level->nextLevelID;

		Text_Clear();
		HelpWindow_ClearFlag1();
		Dependencies_Reset_ClearAllLevelFlags_10c();
		NERPs_FreeBlockPointers();

		AITask_CleanupLevel(false);
		LegoObject_CleanupLevel();
		Construction_RemoveAll();
		Effect_StopAll();
		AITask_CleanupLevel(true);

		Info_SetFlag4(false);
		Roof_Shutdown();
		Camera_TrackObject(legoGlobs.cameraTrack, nullptr, 0.0f, 0.0f, 0.0f, 0.0f);
		Camera_SetFPObject(legoGlobs.cameraFP, nullptr, 0);
		Message_CleanupSelectedUnitsCount();
		NERPsFile_Free();
		RadarMap_Free(level->radarMap);
		Map3D_Remove(level->map);
		Lego_FreeDetailMeshes(level);
		Detail_FreeTextureSet(level->textureSet);
		Level_BlockActivity_RemoveAll(level);
		Effect_RemoveAll_BoulderExplode();

		/// NEW: Free memory allocated for level name (because name was being taken from inconsistent sources).

		Gods98::Mem_Free(level->blocks);
		Gods98::Mem_Free(level);

		Info_ClearAllMessages();
		Interface_ClearStates();
		Lego_SetGameSpeed(1.0f);
		Panel_ResetAll();
		Advisor_Stop();
		Gods98::Sound3D_StopAllSounds();
		DamageText_RemoveAll();
	}
	legoGlobs.currLevel = nullptr;
	return nextLevelName;
}

// <LegoRR.exe @0042f2e0>
/// Sets or clears whether a block is safe from lava damage, and updates its surface.
void __cdecl LegoRR::Level_Block_SetNotHot(Lego_Level* level, uint32 bx, uint32 by, bool32 notHot)
{
	if (notHot) blockValue(level, bx, by).flags1 |= BLOCK1_NOTHOT;
	else        blockValue(level, bx, by).flags1 &= ~BLOCK1_NOTHOT;
	Level_BlockUpdateSurface(level, bx, by, 0); // 0 = reserved
}

namespace LegoRR {
static __inline uint32 Level_Block_PathFlag_Inline(sint32 bx, sint32 by)
{
	if (bx >= 0 && by >= 0 && bx < (sint32)Lego_GetLevel()->width && by < (sint32)Lego_GetLevel()->height) {
		return (Lego_GetLevel()->blocks[by * (sint32)Lego_GetLevel()->width + bx].flags1 & BLOCK1_PATH);
	}
	return 0;
}
}

// <LegoRR.exe @0042f350>
/// Chooses the (powered or unpowered) path texture and direction for a path block from its connections.
LegoRR::SurfaceTexture __cdecl LegoRR::Level_Block_ChoosePathTexture(sint32 bx, sint32 by, IN OUT uint8* direction, bool32 powered)
{

	// Stock: the level is fetched before the direction table is built, and isPath is set
	// on both branches of the bounds check.
	Lego_Level* level = Lego_GetLevel();
	const Point2I DIRECTIONS[4] = {
		{  0, -1 }, // bit 0
		{  1,  0 }, // bit 1
		{  0,  1 }, // bit 2
		{ -1,  0 }, // bit 3
	};
	uint32 connections = 0;
	for (uint32 i = 0; i < 4; i++) {
		const sint32 x = bx + DIRECTIONS[i].x;
		const sint32 y = by + DIRECTIONS[i].y;
		if (Level_Block_PathFlag_Inline(x, y) || (level->blocks[y * (sint32)level->width + x].flags1 & BLOCK1_BUILDINGSOLID)) {
			connections |= (1 << i);
		}
	}

	// Stock body: two switches over the connection bits (case order as laid out in stock),
	// each case setting the direction and returning its texture; out-of-range falls through
	// to an uninitialised result.
	SurfaceTexture texture;
	if (powered) {
		switch (connections) {
		case 15: *direction = 0; return TEXTURE_PATH_4_POWERED;
		case 5: *direction = 0; return TEXTURE_PATH_2_POWERED;
		case 10: *direction = 1; return TEXTURE_PATH_2_POWERED;
		case 6: *direction = 0; return TEXTURE_PATH_C_POWERED;
		case 12: *direction = 1; return TEXTURE_PATH_C_POWERED;
		case 9: *direction = 2; return TEXTURE_PATH_C_POWERED;
		case 3: *direction = 3; return TEXTURE_PATH_C_POWERED;
		case 7: *direction = 0; return TEXTURE_PATH_3_POWERED;
		case 14: *direction = 1; return TEXTURE_PATH_3_POWERED;
		case 13: *direction = 2; return TEXTURE_PATH_3_POWERED;
		case 11: *direction = 3; return TEXTURE_PATH_3_POWERED;
		case 1: *direction = 2; return TEXTURE_PATH_1_POWERED;
		case 2: *direction = 3; return TEXTURE_PATH_1_POWERED;
		case 4: *direction = 0; return TEXTURE_PATH_1_POWERED;
		case 8: *direction = 1; return TEXTURE_PATH_1_POWERED;
		case 0: *direction = 0; return TEXTURE_PATH_1_POWERED;
		}
	}
	else {
		switch (connections) {
		case 15: *direction = 0; return TEXTURE_PATH_4;
		case 5: *direction = 0; return TEXTURE_PATH_2;
		case 10: *direction = 1; return TEXTURE_PATH_2;
		case 6: *direction = 0; return TEXTURE_PATH_C;
		case 12: *direction = 1; return TEXTURE_PATH_C;
		case 9: *direction = 2; return TEXTURE_PATH_C;
		case 3: *direction = 3; return TEXTURE_PATH_C;
		case 7: *direction = 0; return TEXTURE_PATH_3;
		case 14: *direction = 1; return TEXTURE_PATH_3;
		case 13: *direction = 2; return TEXTURE_PATH_3;
		case 11: *direction = 3; return TEXTURE_PATH_3;
		case 1: *direction = 2; return TEXTURE_PATH_1;
		case 2: *direction = 3; return TEXTURE_PATH_1;
		case 4: *direction = 0; return TEXTURE_PATH_1;
		case 8: *direction = 1; return TEXTURE_PATH_1;
		case 0: *direction = 0; return TEXTURE_PATH_1;
		}
	}
	return texture;

}

// <LegoRR.exe @0042f6f0>
/// Updates a block's type (floor, wall, corner, diagonal, roof), texture and direction from its surrounding predug state.

// Stock form: written from the disc executable's code (texture values from its jump tables).
void __cdecl LegoRR::Level_BlockUpdateSurface(Lego_Level* level, sint32 bx, sint32 by, bool32 reserved)
{
	uint32 i;
	uint32 exposedCount;
	uint8 lastExposedIndex;
	uint8 unexposedIndices[4];
	uint8* unexposedPtr;
	uint8 wallType;
	real32 x, z0, z1;

	if ((uint32)bx >= (level->width - 1) || (uint32)by >= (level->height - 1)) {
		return;
	}

	Map3D* map = level->map;
	Lego_Block* block = &blockValue(level, bx, by);
	exposedCount = 0;
	const Point2I VERTEX_DIRECTIONS[4] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
	// Stock keeps useBlockFade in its own stack slot and re-reads it for the fade test.
	volatile bool32 useBlockFade = true;

	const bool32 isPath = (block->flags1 & BLOCK1_PATH);
	if (isPath && !(block->flags2 & BLOCK2_PATHSBUILTCOUNTED)) {
		LegoObject_IncLevelPathsBuilt(true);
		block->flags2 |= BLOCK2_PATHSBUILTCOUNTED;
	}
	else if (!isPath && (block->flags2 & BLOCK2_PATHSBUILTCOUNTED)) {
		LegoObject_IncLevelPathsBuilt(false);
		block->flags2 &= ~BLOCK2_PATHSBUILTCOUNTED;
	}

	unexposedPtr = unexposedIndices;
	for (i = 0; i < 4; i++) {
		if (blockValue(level, bx + VERTEX_DIRECTIONS[i].x, by + VERTEX_DIRECTIONS[i].y).predug == Lego_PredugType_Cavern_Exposed) {
			lastExposedIndex = (uint8)i;
			exposedCount++;
		}
		else {
			*unexposedPtr++ = (uint8)i;
		}
	}

	BlockFlags1 flags1 = block->flags1;
	const bool32 wasFloor = (flags1 & BLOCK1_FLOOR);
	flags1 &= ~(BLOCK1_FLOOR|BLOCK1_WALL|BLOCK1_INCORNER|BLOCK1_OUTCORNER|BLOCK1_DIAGONAL);
	block->flags1 = flags1;

	if (exposedCount == 4) {
		Point2I blockPos = { bx, by };
		block->flags1 = (flags1 & ~BLOCK1_REINFORCED) | (BLOCK1_FLOOR|BLOCK1_SURVEYED);
		block->direction = 0;

		if (!wasFloor) {
			Point2I wallPos = { bx, by };
			AITask_RemoveWallReferences(&blockPos, false);
			Level_BlockActivity_Destroy(level, &wallPos, true);
			if (legoGlobs.flags1 & GAME1_ALWAYSROCKFALL) {
				// Message_Argument is passed by value as a plain 32-bit word (its constructor is not inlined here).
				typedef void (__cdecl* PostEventFunc)(Message_Type, LegoObject*, uint32, const Point2I*);
				((PostEventFunc)Message_PostEvent)(Message_DigComplete, nullptr, blockValue(Lego_GetLevel(), bx, by).direction, &wallPos);
			}
		}

		if (!(block->flags1 & BLOCK1_EXPOSEDFLOORCHECKS)) {
			// AITask_DoClearTypeAction(&blockPos, Message_ClearComplete), inlined as in stock.
			{
				const Point2I* clearPos = &blockPos;
				Lego_Level* clearLevel = Lego_GetLevel();
				if (!(blockValue(clearLevel, clearPos->x, clearPos->y).flags1 & BLOCK1_BUILDINGSOLID) &&
					!(blockValue(clearLevel, clearPos->x, clearPos->y).flags2 & BLOCK2_TOOLSTORE) &&
					!(blockValue(Lego_GetLevel(), clearPos->x, clearPos->y).flags1 & BLOCK1_BUILDINGPATH) &&
					!Construction_Zone_ExistsAtBlock(clearPos))
				{
					blockValue(Lego_GetLevel(), clearPos->x, clearPos->y).flags1 &= ~BLOCK1_CLEARED;
					blockValue(Lego_GetLevel(), clearPos->x, clearPos->y).flags1 &= ~BLOCK1_PATH;
					blockValue(Lego_GetLevel(), clearPos->x, clearPos->y).flags1 &= ~BLOCK1_LAYEDPATH;
					LegoObject_RequestPowerGridUpdate();
					AITask_RemoveAttackPathReferences(clearPos);
					Gods98::File_ErrorFile((char*)clearPos);
					for (i = 0; i < 4; i++) {
						AITask_DoClear_AtPosition(clearPos, Message_ClearComplete);
					}
					blockValue(Lego_GetLevel(), clearPos->x, clearPos->y).flags1 |= BLOCK1_RUBBLE_FULL;
				}
			}
			blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 |= BLOCK1_EXPOSEDFLOORCHECKS;
			Interface_BackToMain_IfSelectedWall_IsBlockPos(&blockPos);
		}

		if (ElectricFence_IsBlockBetweenConnection(level, bx, by)) {
			ElectricFence_AddOrRemoveEStud(level, bx, by, true);
		}
		else {
			ElectricFence_AddOrRemoveEStud(level, bx, by, false);
		}

		if (block->terrain == Lego_SurfaceType_Lava || (block->flags1 & BLOCK1_ERODEACTIVE)) {
			Erosion_AddOrRemoveLavaBlock(&blockPos, true);
			if (block->flags1 & BLOCK1_NOTHOT) {
				Map3D_SetBlockUVWobbles(level->map, bx, by, false);
				block->texture = (SurfaceTexture)0x47;
				if (block->flags1 & BLOCK1_SMOKE) {
					Smoke_Hide(block->smoke, true);
				}
			}
			else if (block->erodeStage == 4) {
				block->texture = (SurfaceTexture)0x46;
				Map3D_SetBlockUVWobbles(level->map, bx, by, true);
				if (block->flags1 & BLOCK1_SMOKE) {
					Smoke_Hide(block->smoke, false);
				}
				else if ((block->randomness % 3) == 0) {
					Vector3F dir;
					dir.x = 0.1f;
					dir.y = 0.1f;
					dir.z = -1.0f;
					block->smoke = Smoke_CreateSmokeArea(nullptr, bx, by, &dir, 0.6f, 0.4f, 0.0f, 1.0f, 0.3f,
														 Smoke_Type_Looping, block->randomness, SFX_Lava);
					block->flags1 |= BLOCK1_SMOKE;
				}
			}
			else {
				Map3D_SetBlockUVWobbles(level->map, bx, by, false);
				switch (block->erodeStage) {
				case 0: block->texture = (SurfaceTexture)0x06; break;
				case 1: block->texture = (SurfaceTexture)0x16; break;
				case 2: block->texture = (SurfaceTexture)0x26; break;
				case 3: block->texture = (SurfaceTexture)0x36; break;
				}
			}
		}
		else if (block->terrain == Lego_SurfaceType_Lake) {
			block->texture = (SurfaceTexture)0x45;
			Map3D_SetBlockUVWobbles(level->map, bx, by, true);
		}
		else if (block->flags1 & BLOCK1_FOUNDATION) {
			if (block->flags2 & BLOCK2_POWERED) block->texture = (SurfaceTexture)0x66;
			else block->texture = (SurfaceTexture)0x76;
		}
		else if (block->flags1 & BLOCK1_PATH) {
			block->texture = Level_Block_ChoosePathTexture(bx, by, &block->direction, (block->flags2 & BLOCK2_POWERED));
		}
		else if (block->flags2 & BLOCK2_SLUGHOLE_EXPOSED) {
			block->texture = (SurfaceTexture)0x30;
		}
		else if (!(block->flags1 & BLOCK1_CLEARED)) {
			switch (block->flags1 & BLOCK1_RUBBLE_FULL) {
			case 0: block->texture = (SurfaceTexture)0x13; break;
			case 1: block->texture = (SurfaceTexture)0x12; break;
			case 2: block->texture = (SurfaceTexture)0x11; break;
			case 3: block->texture = (SurfaceTexture)0x10; break;
			}
		}
		else if (block->flags1 & BLOCK1_LAYEDPATH) {
			block->texture = (SurfaceTexture)0x61;
		}
		else if (block->flags1 & BLOCK1_REINFORCED) {
			block->texture = (SurfaceTexture)0x00; // (stock tests REINFORCED here; both arms pick the same texture)
		}
		else {
			block->texture = (SurfaceTexture)0x00;
		}
	}
	else if (exposedCount == 2) {
		const uint32 UNEXPOSED_PAIRS[6][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 0, 3 }, { 0, 2 }, { 1, 3 } };
		block->flags1 = flags1 | (BLOCK1_WALL|BLOCK1_SURVEYED);

		// wallType is left uninitialised as in stock (the fallback is unreachable for sorted indices).
		for (i = 0; i < 6; i++) {
			if (UNEXPOSED_PAIRS[i][0] == unexposedIndices[0] && UNEXPOSED_PAIRS[i][1] == unexposedIndices[1]) {
				wallType = (uint8)i;
				break;
			}
		}

		if (wallType < 4) {
			if (block->flags1 & BLOCK1_REINFORCED) { // read from memory (stock)
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:   block->texture = (SurfaceTexture)0x24; break;
				case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x23; break;
				case Lego_SurfaceType_Loose:  block->texture = (SurfaceTexture)0x22; break;
				case Lego_SurfaceType_Soil:   block->texture = (SurfaceTexture)0x21; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:  block->texture = (SurfaceTexture)0x25; break;
				}
			}
			else if ((block->randomness % 10) != 0) {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:         block->texture = (SurfaceTexture)0x04; break;
				case Lego_SurfaceType_Medium:       block->texture = (SurfaceTexture)0x03; break;
				case Lego_SurfaceType_Loose:        block->texture = (SurfaceTexture)0x02; break;
				case Lego_SurfaceType_Soil:         block->texture = (SurfaceTexture)0x01; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:        block->texture = (SurfaceTexture)0x05; break;
				case Lego_SurfaceType_OreSeam:      block->texture = (SurfaceTexture)0x40; break;
				case Lego_SurfaceType_CrystalSeam:  block->texture = (SurfaceTexture)0x20; break;
				case Lego_SurfaceType_RechargeSeam: block->texture = (SurfaceTexture)0x67; break;
				}
			}
			else {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:         block->texture = (SurfaceTexture)0x04; break;
				case Lego_SurfaceType_Medium:       block->texture = (SurfaceTexture)0x03; break;
				case Lego_SurfaceType_Loose:        block->texture = (SurfaceTexture)0x02; break;
				case Lego_SurfaceType_Soil:         block->texture = (SurfaceTexture)0x01; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:        block->texture = (SurfaceTexture)0x05; break;
				case Lego_SurfaceType_OreSeam:      block->texture = (SurfaceTexture)0x40; break;
				case Lego_SurfaceType_CrystalSeam:  block->texture = (SurfaceTexture)0x20; break;
				case Lego_SurfaceType_RechargeSeam: block->texture = (SurfaceTexture)0x67; break;
				}
			}
			block->direction = wallType;
		}
		else {
			switch (block->terrain) {
			case Lego_SurfaceType_Immovable: block->texture = (SurfaceTexture)0x77; break;
			case Lego_SurfaceType_Hard: block->texture = (SurfaceTexture)0x77; break;
			case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x77; break;
			case Lego_SurfaceType_Loose: block->texture = (SurfaceTexture)0x77; break;
			case Lego_SurfaceType_Soil: block->texture = (SurfaceTexture)0x77; break;
			}
			block->direction = (uint8)(wallType - 4);
			block->flags1 |= BLOCK1_DIAGONAL; // after direction: the new flags overlap wallType-4 in eax, so VC5 copies them to edx (stock)
			Map3D_SetBlockRotated(map, bx, by, ((uint8)(wallType - 4) % 2));
				}
	}
	else if (exposedCount == 1 || exposedCount == 3) {
		flags1 &= ~BLOCK1_REINFORCED;
		block->flags1 = flags1 | (BLOCK1_WALL|BLOCK1_SURVEYED);

		if (exposedCount == 1) {
			if (block->flags1 & BLOCK1_REINFORCED) {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:   block->texture = (SurfaceTexture)0x34; break;
				case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x33; break;
				case Lego_SurfaceType_Loose:  block->texture = (SurfaceTexture)0x32; break;
				case Lego_SurfaceType_Soil:   block->texture = (SurfaceTexture)0x31; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:  block->texture = (SurfaceTexture)0x35; break;
				}
			}
			else {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:   block->texture = (SurfaceTexture)0x34; break;
				case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x33; break;
				case Lego_SurfaceType_Loose:  block->texture = (SurfaceTexture)0x32; break;
				case Lego_SurfaceType_Soil:   block->texture = (SurfaceTexture)0x31; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:  block->texture = (SurfaceTexture)0x35; break;
				}
			}
			block->direction = (uint8)((lastExposedIndex + 2) % 4);
			block->flags1 |= BLOCK1_INCORNER;
			{
				Point2I cornerPos = { bx, by };
				Level_BlockActivity_Destroy(level, &cornerPos, true);
			}
		}
		else if (exposedCount == 3) {
			if (block->flags1 & BLOCK1_REINFORCED) {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:   block->texture = (SurfaceTexture)0x54; break;
				case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x53; break;
				case Lego_SurfaceType_Loose:  block->texture = (SurfaceTexture)0x52; break;
				case Lego_SurfaceType_Soil:   block->texture = (SurfaceTexture)0x51; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:  block->texture = (SurfaceTexture)0x55; break;
				}
			}
			else {
				switch (block->terrain) {
				case Lego_SurfaceType_Hard:   block->texture = (SurfaceTexture)0x54; break;
				case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x53; break;
				case Lego_SurfaceType_Loose:  block->texture = (SurfaceTexture)0x52; break;
				case Lego_SurfaceType_Soil:   block->texture = (SurfaceTexture)0x51; break;
				case Lego_SurfaceType_Immovable:
				case Lego_SurfaceType_Water:  block->texture = (SurfaceTexture)0x55; break;
				}
			}
			{
				Point2I cornerPos = { bx, by };
				Level_BlockActivity_Destroy(level, &cornerPos, true);
				AITask_RemoveReinforceReferences(&cornerPos);
			}
			block->direction = unexposedIndices[0];
			block->flags1 |= BLOCK1_OUTCORNER;
		}

		// Rotate the block's triangles along the shallower diagonal.
		// Stock form: one dummy for both x and y, and two z outputs reused for both diagonals.
		Map3D_BlockVertexToWorldPos(map, bx,  by,  &x, &x, &z0);
		Map3D_BlockVertexToWorldPos(map, bx + 1, by + 1, &x, &x, &z1);
		const real32 diag1 = z0 - z1;
		Map3D_BlockVertexToWorldPos(map, bx + 1, by,  &x, &x, &z0);
		Map3D_BlockVertexToWorldPos(map, bx,  by + 1, &x, &x, &z1);
		// real64 local plus a volatile read: stock's fld; fabs; fcomp st(1); ...; fstp st(0) compare
		const real64 d2 = std::fabs(*(volatile real32*)&z0 - z1);
		if (std::fabs(diag1) > d2) {
			Map3D_SetBlockRotated(map, bx, by, true);
		}
		else {
			Map3D_SetBlockRotated(map, bx, by, false);
		}
		{
			Point2I cornerPos = { bx, by };
			Level_BlockActivity_Destroy(level, &cornerPos, true);
		}
	}
	else {
		if (flags1 & BLOCK1_SURVEYED) {
			switch (block->terrain) {
			case Lego_SurfaceType_Immovable: block->texture = (SurfaceTexture)0x70; break;
			case Lego_SurfaceType_Hard: block->texture = (SurfaceTexture)0x70; break;
			case Lego_SurfaceType_Medium: block->texture = (SurfaceTexture)0x70; break;
			case Lego_SurfaceType_Loose: block->texture = (SurfaceTexture)0x70; break;
			case Lego_SurfaceType_Soil: block->texture = (SurfaceTexture)0x70; break;
			}
		}
		else {
			block->texture = (SurfaceTexture)0x70;
		}
		block->direction = 0;
	}

	if ((block->flags1 & BLOCK1_SURVEYED) && (block->flags1 & BLOCK1_DIGREQUEST) &&
		(block->terrain == Lego_SurfaceType_Immovable || block->terrain == Lego_SurfaceType_Water || (block->flags1 & BLOCK1_FLOOR)))
	{
		block->flags1 &= ~BLOCK1_DIGREQUEST;
		Map3D_ClearBlockHighlight(level->map, bx, by);
	}

	const bool32 fade = (!(Gods98::noinline(Main_GetCLFlags)() & Gods98::MainCLFlags::CL_FLAG_BLOCKFADE) ? false : useBlockFade);
	if (fade) {
		Map3D_SetBlockFadeInTexture(level->map, bx, by, block->texture, block->direction);
	}
	else {
		Map3D_SetBlockTexture(level->map, bx, by, block->texture, block->direction);
	}

	if (level->UseRoof) {
		Level_Block_LowerRoofVertices(level, bx, by);
	}
}

// <LegoRR.exe @004302b0>
/// Removes the power path flags from a block and cancels attack-path tasks on it.
void __cdecl LegoRR::Level_Block_RemovePath(const Point2I* blockPos)
{
	BlockFlags1* blockFlags;

	blockFlags = &blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1;
	*blockFlags = *blockFlags & ~BLOCK1_PATH;
	blockFlags = &blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1;
	*blockFlags = *blockFlags & ~BLOCK1_LAYEDPATH;
	LegoObject_RequestPowerGridUpdate();
	AITask_RemoveAttackPathReferences(blockPos);

	File_ErrorFile((char*)blockPos);

}

// <LegoRR.exe @00430320>
/// Turns a non-building floor block back into full rubble (removing any path), and creates clear tasks for it.
void __cdecl LegoRR::AITask_DoClearTypeAction(const Point2I* blockPos, Message_Type completeAction)
{
	Lego_Level* level = Lego_GetLevel();
	if (!(blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_BUILDINGSOLID) &&
		!(blockValue(level, blockPos->x, blockPos->y).flags2 & BLOCK2_TOOLSTORE) &&
		!(blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1 & BLOCK1_BUILDINGPATH) &&
		!Construction_Zone_ExistsAtBlock(blockPos))
	{
		blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1 &= ~BLOCK1_CLEARED;
		blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1 &= ~BLOCK1_PATH;
		blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1 &= ~BLOCK1_LAYEDPATH;
		LegoObject_RequestPowerGridUpdate();
		AITask_RemoveAttackPathReferences(blockPos);
		// Vanilla also calls a removed (empty) debug log function here, with blockPos as the argument.

		File_ErrorFile((char*)blockPos);

		// One clear task per rubble layer.
		for (uint32 i = 0; i < 4; i++) {
			AITask_DoClear_AtPosition(blockPos, completeAction);
		}
		blockValue(Lego_GetLevel(), blockPos->x, blockPos->y).flags1 |= BLOCK1_RUBBLE_FULL;
	}
}

// <LegoRR.exe @00430470>
/// Debug: turns a floor block next to a water pool drain back into a wall and dams it.
void __cdecl LegoRR::Level_Debug_RestoreDrainWall(Lego_Level* level, bool32 unused, uint32 bx, uint32 by)
{
	if (bx > 0 && by > 0 && bx < (level->width - 2) && by < (level->height - 2) &&
		(blockValue(level, bx, by).flags1 & BLOCK1_FLOOR))
	{
		if (Water_FindPoolDrain(bx, by, nullptr) != nullptr) {
			blockValue(level, bx, by).flags1 &= ~BLOCK1_FLOOR;
			blockValue(level, bx, by).flags1 |= BLOCK1_WALL;
			Level_BlockUpdateSurface(level, bx, by, 0); // 0 = reserved
			Water_DamBlock(bx, by);
		}
	}
}

// <LegoRR.exe @00430530>
/// Digs out a wall block (or one layer of a crystal/ore seam), updating the surrounding blocks, returns true if the wall was destroyed.

bool32 __cdecl LegoRR::Level_DestroyWall(Lego_Level* level, uint32 bx, uint32 by, bool32 isHiddenCavern)
{
	Map3D* map = level->map;
	const Point2I VERTEX_DIRECTIONS[4] = {
		{ 0, 0 },
		{ 1, 0 },
		{ 1, 1 },
		{ 0, 1 },
	};

	// Stock frame: blockPos (-0x50) is function-scoped; seamPos, destroyPos, cavernPos and wallPos are block-scoped and share -0x48.
	Point2I blockPos;
	uint32 y; // one y for the three 3x3/4x4 loops (stock's spill-slot priorities)
	// Border blocks cannot be destroyed.
	if (bx <= 0 || by <= 0 || bx >= (level->width - 2) || by >= (level->height - 2)) {
		return false;
	}
	Lego_Block* block = &blockValue(level, bx, by);
	if (block->flags1 & BLOCK1_FLOOR) {
		return false;
	}

	if (block->terrain == Lego_SurfaceType_OreSeam || block->terrain == Lego_SurfaceType_CrystalSeam) {
		// Seams take 4 digs to destroy, each dig lowers the vertices a bit and generates a resource.
		Point2I seamPos;
		seamPos.x = bx; seamPos.y = by;
		blockValue(level, bx, by).damage = 0.0f;

		for (uint32 i = 0; i < 4; i++) {
			Lego_Block* vertBlock = &blockValue(level, bx + VERTEX_DIRECTIONS[i].x, by + VERTEX_DIRECTIONS[i].y);
			if (vertBlock->predug == Lego_PredugType_Wall) {
				// First dig of this vertex, the predug value is used as a dig counter (5 -> 1).
				blockPos.x = bx; blockPos.y = by;
				vertBlock->predug = (Lego_PredugType)5;

				const uint8 terrain = blockValue(level, bx, by).terrain;
				if (terrain == Lego_SurfaceType_OreSeam || terrain == Lego_SurfaceType_CrystalSeam) {
					Info_Send(Info_GenericSeamFound, nullptr, nullptr, &blockPos);
				}
				if (blockValue(level, bx, by).terrain == Lego_SurfaceType_OreSeam) {
					Info_Send(Info_OreSeamFound, nullptr, nullptr, &blockPos);
				}
				else if (blockValue(level, bx, by).terrain == Lego_SurfaceType_CrystalSeam) {
					Info_Send(Info_CrystalSeamFound, nullptr, nullptr, &blockPos);
				}
			}

			vertBlock = &blockValue(level, bx + VERTEX_DIRECTIONS[i].x, by + VERTEX_DIRECTIONS[i].y);
			if (vertBlock->predug != Lego_PredugType_Cavern_Exposed) {
				vertBlock->predug = (Lego_PredugType)(vertBlock->predug - 1);
				Map3D_MoveBlockVertices(map, bx + VERTEX_DIRECTIONS[i].x, by + VERTEX_DIRECTIONS[i].y, level->DigDepth * 0.25f);
			}
		}

		Level_Block_GenerateSeamResource(&seamPos);

		blockValue(level, bx, by).seamDigCount++;
		if (blockValue(level, bx, by).seamDigCount == 4) {
			// Last dig, turn the seam into a normal wall and destroy it.
			blockValue(level, bx, by).terrain = Lego_SurfaceType_Soil;
			for (uint32 i = 0; i < 4; i++) {
				blockValue(level, bx + VERTEX_DIRECTIONS[i].x, by + VERTEX_DIRECTIONS[i].y).predug = Lego_PredugType_Cavern_Exposed;
			}
			Level_DestroyWall(level, bx, by, isHiddenCavern);
			return true;
		}
		Level_Block_LowerRoofVertices(Lego_GetLevel(), bx, by);
		Construction_FlattenGround(&seamPos);
		return false;
	}

	// Lower the 4 vertices of the block (written out, as stock).
	if (blockValue(level, bx, by).predug == Lego_PredugType_Wall) {
		Map3D_MoveBlockVertices(map, bx, by, level->DigDepth);
		blockValue(level, bx, by).predug = Lego_PredugType_Cavern_Exposed;
	}
	if (blockValue(level, bx + 1, by).predug == Lego_PredugType_Wall) {
		Map3D_MoveBlockVertices(map, bx + 1, by, level->DigDepth);
		blockValue(level, bx + 1, by).predug = Lego_PredugType_Cavern_Exposed;
	}
	if (blockValue(level, bx + 1, by + 1).predug == Lego_PredugType_Wall) {
		Map3D_MoveBlockVertices(map, bx + 1, by + 1, level->DigDepth);
		blockValue(level, bx + 1, by + 1).predug = Lego_PredugType_Cavern_Exposed;
	}
	if (blockValue(level, bx, by + 1).predug == Lego_PredugType_Wall) {
		Map3D_MoveBlockVertices(map, bx, by + 1, level->DigDepth);
		blockValue(level, bx, by + 1).predug = Lego_PredugType_Cavern_Exposed;
	}

	// All surrounding non-floor blocks become walls.
	const Point2I DIRECTIONS[8] = {
		{ -1, -1 }, {  0, -1 }, {  1, -1 },
		{ -1,  0 },             {  1,  0 },
		{ -1,  1 }, {  0,  1 }, {  1,  1 },
	};
	// Stock clears DESTROYEDCONNECTION only on non-floor neighbours, re-indexing the block for each flag.
	for (uint32 i = 0; i < 8; i++) {
		if (!(blockValue(level, bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y).flags1 & BLOCK1_FLOOR)) {
			blockValue(level, bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y).flags1 |= BLOCK1_WALL;
			blockValue(level, bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y).flags1 &= ~BLOCK1_DESTROYEDCONNECTION;
		}
	}

	blockValue(level, bx, by).flags1 |= BLOCK1_FLOOR;
	{
		const Point2I destroyPos = { (sint32)bx, (sint32)by };
		Level_BlockActivity_Destroy(level, &destroyPos, true);
	}
	blockValue(level, bx, by).flags1 &= ~BLOCK1_REINFORCED;
	blockValue(level, bx, by).flags1 |= BLOCK1_EXPOSEDFLOORCHECKS;

	const BlockFlags1 flags1 = blockValue(level, bx, by).flags1;
	if ((!(flags1 & BLOCK1_INITIALLYEXPOSED) || (flags1 & BLOCK1_HIDDEN)) && (flags1 & BLOCK1_DIGREQUEST)) {
		RewardQuota_WallDestroyed();
	}

	if (isHiddenCavern) {
		blockValue(level, bx, by).flags1 |= BLOCK1_CLEARED;
	}
	else {
		// Uncover any adjacent hidden caverns.
		Point2I cavernPos = { (sint32)bx, (sint32)by };
		for (y = by - 1; y <= by + 1; y++) {
			for (uint32 x = bx - 1; x <= bx + 1; x++) {
				if (blockValue(level, x, y).flags1 & BLOCK1_HIDDEN) {
					Level_UncoverHiddenCavern(x, y);
					if (NERPFunc__GetTutorialFlags(nullptr) == TUTORIAL_FLAG_NONE) {
						Info_Send(Info_CavernLocated, nullptr, nullptr, &cavernPos);
						Text_DisplayMessage(Text_CavernDiscovered, true, false);
						RewardQuota_CavernDiscovered();
					}
				}
			}
		}

		blockValue(Lego_GetLevel(), bx, by).flags1 |= BLOCK1_ROCKFALLFX;
		((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_DigComplete, nullptr, blockValue(Lego_GetLevel(), bx, by).direction, &cavernPos);
		Water_DestroyWallComplete(level, bx, by);
		blockPos.x = bx; blockPos.y = by;

		// Newly exposed floors start out as rubble. (Inlined in vanilla)
		// The stock caller contains this clear-action body inline.
		{
			Lego_Level* clearLevel = Lego_GetLevel();
			if (!(blockValue(clearLevel, blockPos.x, blockPos.y).flags1 & BLOCK1_BUILDINGSOLID) &&
				!(blockValue(clearLevel, blockPos.x, blockPos.y).flags2 & BLOCK2_TOOLSTORE) &&
				!(blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 & BLOCK1_BUILDINGPATH) &&
				!Construction_Zone_ExistsAtBlock(&blockPos))
			{
				blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_CLEARED;
				blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_PATH;
				blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 &= ~BLOCK1_LAYEDPATH;
				LegoObject_RequestPowerGridUpdate();
				AITask_RemoveAttackPathReferences(&blockPos);
				File_ErrorFile((char*)&blockPos);
				for (uint32 i = 0; i < 4; i++) {
					AITask_DoClear_AtPosition(&blockPos, Message_ClearComplete);
				}
				blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).flags1 |= BLOCK1_RUBBLE_FULL;
			}
		}
		Interface_BackToMain_IfSelectedWall_IsBlockPos(&blockPos);
	}

	{
		Point2I wallPos;
		wallPos.x = bx; wallPos.y = by;
		AITask_RemoveWallReferences(&wallPos, false);
	}

	for (y = by - 1; y < by + 2; y++) {
		for (uint32 x = bx - 1; x < bx + 2; x++) {
			Level_BlockUpdateSurface(level, x, y, isHiddenCavern);
		}
	}

	blockValue(level, bx, by).flags1 &= ~BLOCK1_DIGREQUEST;

	for (y = by - 1; y <= by + 2; y++) {
		for (uint32 x = bx - 1; x <= bx + 2; x++) {
			Map3D_SetBlockVertexModified(map, x, y);
		}
	}

	if (!isHiddenCavern && (legoGlobs.flags2 & GAME2_GENERATESPIDERS)) {
		const sint32 randomness = (sint32)blockValue(level, bx, by).randomness;
		if ((randomness % 4) == 0) {
			LegoObject_GenerateSmallSpiders(bx, by, (uint32)(randomness % 1353));
		}
	}

	blockPos.x = bx; blockPos.y = by; HiddenObject_ExposeBlock(&blockPos);

	if (blockValue(level, bx, by).flags2 & BLOCK2_SLUGHOLE_HIDDEN) {
		blockValue(level, bx, by).flags2 &= ~BLOCK2_SLUGHOLE_HIDDEN;
		blockValue(level, bx, by).flags2 |= BLOCK2_SLUGHOLE_EXPOSED;
		LegoObject_RegisterSlimySlugHole(&blockPos);
		Level_BlockUpdateSurface(level, bx, by, 0); // 0 = reserved
	}

	if (!isHiddenCavern) {
		Info_Send(Info_WallDug, nullptr, nullptr, &blockPos);
	}
	return true;
}

// 7 pad symbols: restore the symbol counter after the Level_DestroyWall changes
VC5_SYMPAD_Y(5, 9390); // was (7): the stock-form BlockUpdateSurface compare adds 2 symbols

// <LegoRR.exe @00430df0>
/// Generates the seam's ore or crystal on the first adjacent floor block (not lake or lava).
void __cdecl LegoRR::Level_Block_GenerateSeamResource(const Point2I* blockPos)
{
	const Point2I DIRECTIONS[4] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};

	// Stock reads blockPos inside the loop through x/y locals and declares bx/by only after it; this gives its
	// prologue (blockPos before the level) and its tail (the reloaded level in eax, `by` multiplied in place).
	uint32 i;

	for (i = 0; i < 4; i++) {
		const sint32 x = blockPos->x + DIRECTIONS[i].x;
		const sint32 y = blockPos->y + DIRECTIONS[i].y;
		const Lego_Block* block = &blockValue(Lego_GetLevel(), x, y);
		if ((block->flags1 & BLOCK1_FLOOR) && block->terrain != Lego_SurfaceType_Lake && block->terrain != Lego_SurfaceType_Lava) {
			break;
		}
	}

	if (i != 4) {
		const sint32 by = blockPos->y;
		const sint32 bx = blockPos->x;
		const Point2I genBlockPos = { bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y };
		const uint8 terrain = blockValue(Lego_GetLevel(), bx, by).terrain;
		if (terrain == Lego_SurfaceType_OreSeam) {
			Level_GenerateOre(&genBlockPos, 0, nullptr, true);
		}
		else if (terrain == Lego_SurfaceType_CrystalSeam) {
			Level_GenerateCrystal(&genBlockPos, 0, nullptr, true);
		}
	}
}

// <LegoRR.exe @00430ee0>
/// Destroys a wall connection vertex (unused SingleWidthDig feature), returns false for border blocks.
bool32 __cdecl LegoRR::Level_DestroyWallConnection(Lego_Level* level, uint32 bx, uint32 by)
{

	Map3D* map = level->map;
	Point2I vertexBlocks[4] = {
		{ -1, -1 }, {  0, -1 }, {  0,  0 }, { -1,  0 },
	};

	if (bx > 0 && by > 0 && bx < (level->width - 2) && by < (level->height - 2)) {
		if (blockValue(level, bx, by).predug == Lego_PredugType_Wall) {
			uint32 x, y;
			Map3D_MoveBlockVertices(map, bx, by, level->DigDepth);
			blockValue(level, bx, by).predug = Lego_PredugType_Cavern_Exposed;
			for (uint32 i = 0; i < 4; i++) {
				uint32 x = bx + vertexBlocks[i].x;
				uint32 y = by + vertexBlocks[i].y;
				blockValue(level, x, y).flags1 |= BLOCK1_DESTROYEDCONNECTION;
			}
			for (y = by - 1; y <= by; y++) {
				for (x = bx - 1; x <= bx; x++) {
					Level_BlockUpdateSurface(level, x, y, 0); // 0 = reserved
				}
			}
			for (y = by - 1; y <= by + 1; y++) {
				for (x = bx - 1; x <= bx + 1; x++) {
					Map3D_SetBlockVertexModified(map, x, y);
				}
			}
			{
				// Separate scope: blockPos shares map's stack slot in stock.
				Point2I blockPos = { (sint32)bx, (sint32)by };
				uint32 exposedCount = 0;
				uint32 lastExposedDir; // stock leaves this uninitialised (only used when exactly one is exposed)
				Point2I directions[4] = {
					{  0, -1 }, {  1,  0 }, {  0,  1 }, { -1,  0 },
				};
				for (uint32 i = 0; i < 4; i++) {
					if (blockValue(level, bx + directions[i].x, by + directions[i].y).predug == Lego_PredugType_Cavern_Exposed) {
						lastExposedDir = i;
						exposedCount++;
					}
				}
				// LOWORD: wall direction, HIWORD: isWallConnection.
				uint32 wallDir = (lastExposedDir - 2) & 0x3;
				if (exposedCount == 1) {
					{ Message_Argument arg2; arg2.uinteger = wallDir | 0x10000; Message_PostEvent(Message_DigComplete, nullptr, arg2, &blockPos); }
				}
				AITask_RemoveWallReferences(&blockPos, true);
			}
		}
		return true;
	}
	return false;

}

// <LegoRR.exe @004310f0>
void __cdecl LegoRR::Level_Block_RemoveReinforcement(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	Level_BlockActivity_Destroy(level, blockPos, false);

	blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_REINFORCED;

	Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0);
}

// <LegoRR.exe @00431140>
void __cdecl LegoRR::Level_Block_Reinforce(uint32 bx, uint32 by)
{
	BlockFlags1* blockFlags;
	Lego_Level* level;
	Point2I blockPos;
	BlockFlags1 flags1;
	
	level = Lego_GetLevel();
	blockFlags = &blockValue(level, bx, by).flags1;
	flags1 = *blockFlags;
	if ((flags1 & BLOCK1_WALL) && !(flags1 & (BLOCK1_OUTCORNER | BLOCK1_INCORNER | BLOCK1_REINFORCED))) {
		*blockFlags = flags1 | BLOCK1_REINFORCED;
		Level_BlockUpdateSurface(level, bx, by, 0);
		blockPos.x = bx;
		blockPos.y = by;
		Level_BlockActivity_Create(level, &blockPos, 0);
		AITask_RemoveReinforceReferences(&blockPos);
		Info_Send(Info_WallReinforced, (char*)0, (LegoObject*)0, &blockPos);
	}
}

namespace LegoRR {
// Floats returned by inline accessors are pushed through the FPU, as stock does here.
static __inline real32 Level_Inline_VecX(const Vector3F* v) { return v->x; }
static __inline real32 Level_Inline_VecY(const Vector3F* v) { return v->y; }
static __inline real32 Level_Inline_VecZ(const Vector3F* v) { return v->z; }
}

VC5_SYMPAD_Y(28, 905474);




// <LegoRR.exe @004311d0>
void __cdecl LegoRR::Level_BlockActivity_Create(Lego_Level* level, const Point2I* blockPos, BlockActivity_Type blockActType)
{

	// Stock body: the block direction is read first, pillars return at once, the sparkle
	// container is used for every other type, and an existing activity is reused whatever
	// its type (no remove, no null source check, no flags store).
	Vector3F DIRECTIONS[DIRECTION__COUNT] = {
		{  0.0f,  1.0f,  0.0f },
		{  1.0f,  0.0f,  0.0f },
		{  0.0f, -1.0f,  0.0f },
		{ -1.0f,  0.0f,  0.0f },
	};
	Vector3F wPos;
	Gods98::Container* sourceCont;
	Lego_BlockActivity* blockAct;
	uint32 direction = level->blocks[blockPos->y * level->width + blockPos->x].direction;

	if (blockActType == BlockActivity_ReinforcementPillar) return;
	sourceCont = legoGlobs.contRechargeSparkle;

	blockAct = level->blocks[blockPos->y * level->width + blockPos->x].activity;
	if (blockAct == nullptr) {
		blockAct = (Lego_BlockActivity*)Gods98::Mem_Alloc(sizeof(Lego_BlockActivity));
		std::memset(blockAct, 0, sizeof(Lego_BlockActivity));
		blockAct->type = blockActType;
		blockAct->cont = Gods98::Container_Clone(sourceCont);
		if (blockAct->type == BlockActivity_ReinforcementPillar) {
			Gods98::Container_SetActivity(blockAct->cont, "Activity_Build");
		}
		Gods98::Container_SetAnimationTime(blockAct->cont, 0.0f);
		blockAct->blockPos = *blockPos;
		blockAct->next = nullptr;
		if ((blockAct->previous = level->blockActLast) != nullptr) {
			blockAct->previous->next = blockAct;
		}
		level->blockActLast = blockAct;
		level->blocks[blockPos->y * level->width + blockPos->x].activity = blockAct;
	}

	Map3D_BlockToWorldPos(level->map, blockPos->x, blockPos->y, &wPos.x, &wPos.y);
	wPos.z = Map3D_GetWorldZ(level->map, wPos.x, wPos.y);
	Gods98::Container_SetPosition(blockAct->cont, nullptr, wPos.x, wPos.y, wPos.z);
	Gods98::Container_SetOrientation(blockAct->cont, nullptr, Level_Inline_VecX(&DIRECTIONS[direction]), Level_Inline_VecY(&DIRECTIONS[direction]), Level_Inline_VecZ(&DIRECTIONS[direction]), 0.0f, 0.0f, -1.0f);

}

// <LegoRR.exe @004313b0>

void __cdecl LegoRR::Level_BlockActivity_UpdateAll(Lego_Level* level, real32 elapsedWorld)
{
	Lego_BlockActivity* blockAct = level->blockActLast;
	while (blockAct != nullptr) {
		// Store previous now, in-case the block activity gets removed.
		Lego_BlockActivity* previous = blockAct->previous;

		const real32 overrun = Gods98::Container_MoveAnimation(blockAct->cont, elapsedWorld);

		if (blockAct->type == BlockActivity_ReinforcementPillar) {
			if (!(blockAct->flags & BLOCKACT_FLAG_STANDING) && 0.0f != overrun) {
				// Build animation finished, switch to idle animation.
				blockAct->flags |= BLOCKACT_FLAG_STANDING;
				Gods98::Container_SetActivity(blockAct->cont, "Activity_Stand");
			}
			else if (blockAct->flags & BLOCKACT_FLAG_REMOVING) {
				Level_BlockActivity_Remove(blockAct);
			}
			else if ((blockAct->flags & BLOCKACT_FLAG_DESTROYING) && 0.0f != overrun) {
				// Destroy animation finished, mark for removal.
				blockAct->flags |= BLOCKACT_FLAG_REMOVING;
			}
		}

		blockAct = previous;
	}
}

// <LegoRR.exe @00431450>
void __cdecl LegoRR::Level_BlockActivity_Destroy(Lego_Level* level, const Point2I* blockPos, bool32 wallDestroyed)
{
	uint32 blockIndex = level->width;
	blockIndex *= blockPos->y;
	blockIndex += blockPos->x;
	Lego_BlockActivity* blockAct = level->blocks[blockIndex].activity;
	if (blockAct != nullptr) {
		if (!wallDestroyed && blockAct->type == BlockActivity_ReinforcementPillar) {
			// Only play the destroy animation if the wall hasn't been destroyed.
			// i.e. When a rock monster enters this wall.
			Gods98::Container_SetActivity(blockAct->cont, "Activity_Destroy");
			Gods98::Container_SetAnimationTime(blockAct->cont, 0.0f);

			blockAct->flags |= BLOCKACT_FLAG_DESTROYING;
		}
		else {
			blockAct->flags |= BLOCKACT_FLAG_REMOVING;
		}
	}
}

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(35, 905580);


void __cdecl LegoRR::Level_BlockActivity_Remove(Lego_BlockActivity* blockAct)
{
	Lego_Level* level;
	
	level = legoGlobs.currLevel;
	Gods98::Container_Remove(blockAct->cont);
	level->blocks[(blockAct->blockPos).y * level->width + (blockAct->blockPos).x].activity = (Lego_BlockActivity*)0x0;
	if (blockAct->next != (Lego_BlockActivity*)0x0) {
		blockAct->next->previous = blockAct->previous;
	}
	else {
		level->blockActLast = blockAct->previous;
	}
	if (blockAct->previous != (Lego_BlockActivity*)0x0) {
		blockAct->previous->next = blockAct->next;
	}
	Gods98::Mem_Free(blockAct);
	return;
}

// <LegoRR.exe @00431530>
void __cdecl LegoRR::Level_BlockActivity_RemoveAll(Lego_Level* level)
{
	Lego_BlockActivity* blockAct = level->blockActLast;
	while (blockAct != nullptr) {
		// Store previous before removal, because the memory will be freed up.
		Lego_BlockActivity* previous = blockAct->previous;

		Level_BlockActivity_Remove(blockAct);

		blockAct = previous;
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetLevel.
LegoRR::Lego_Level* __cdecl LegoRR::noinline(Lego_GetLevel)(void)
{
	return Lego_GetLevel();
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetMap.
LegoRR::Map3D* __cdecl LegoRR::noinline(Lego_GetMap)(void)
{

	return noinline(Lego_GetLevel)()->map;

}

// <LegoRR.exe @00431580>
/// Flood-fills and destroys all connected hidden cavern blocks starting from a block.

void __cdecl LegoRR::Level_UncoverHiddenCavern(uint32 bx, uint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	uint32 counts[2] = { 0, 0 };
	Point2F* lists[2];
	uint32 capacity = (level->height + level->width) * 2;
	uint32 current = 0;

	if (lists[0] = (Point2F*)Gods98::Mem_Alloc(capacity * 2 * sizeof(Point2F))) {
		lists[1] = lists[0] + capacity;
		lists[0][0].x = (real32)bx;
		lists[0][0].y = (real32)by;
		counts[0] = 1;

		do {
			for (uint32 i = 0; i < counts[current]; i++) {
				Point2F point = lists[current][i];
				for (sint32 y = (sint32)point.y - 1; y <= (sint32)point.y + 1; y++) {
					for (sint32 x = (sint32)point.x - 1; x <= (sint32)point.x + 1; x++) {
						if (blockValue(level, x, y).flags1 & BLOCK1_HIDDEN) {
							Level_DestroyWall(level, x, y, true);
							blockValue(level, x, y).flags1 &= ~BLOCK1_HIDDEN;

							if (point.x != (real32)x || (real32)y != point.y) {
								lists[!current][counts[!current]].x = (real32)x;
								lists[!current][counts[!current]].y = (real32)y;
								counts[!current]++;
							}
						}
					}
				}
			}
			counts[current] = 0;
			current = !current;
		} while (counts[current]);

		Gods98::Mem_Free(lists[0]);
	}
}

// <LegoRR.exe @00431780>

void __cdecl LegoRR::Lego_PTL_RockFall(uint32 bx, uint32 by, Direction direction, bool32 isBlockVertexPos)
{
	uint32 floorCount = 0;
	Lego_Level* level = Lego_GetLevel();
	Point2F DIRECTIONS[4] = { { 1.0f, 0.0f }, { 0.0f, 1.0f }, { -1.0f, 0.0f }, { 0.0f, -1.0f } };
	uint32 i;
	real32 x, y, z;
	Vector3F sfxPos;
	uint16 rockFallType;

	for (i = 0; i < 4; i++) {
		DIRECTIONS[i].x += (real32)bx;
		DIRECTIONS[i].y += (real32)by;
		if (blockValue(level, (uint32)DIRECTIONS[i].x, (uint32)DIRECTIONS[i].y).flags1 & BLOCK1_FLOOR) {
			floorCount++;
		}
	}

	if (isBlockVertexPos) {
		Map3D_BlockVertexToWorldPos(Lego_GetMap(), bx, by, &x, &y, &z);
	}
	else {
		Map3D_BlockToWorldPos(Lego_GetMap(), bx, by, &x, &y);
	}

	sfxPos.x = x;
	sfxPos.y = y;
	sfxPos.z = Map3D_GetWorldZ(Lego_GetMap(), x, y);
	SFX_Random_PlaySound3DOnContainer(nullptr, SFX_RockBreak, false, false, &sfxPos);

	rockFallType = (floorCount < 2) ? ROCKFALL_3SIDES : ROCKFALL_OUTSIDECORNER;
	{
		Point2F EFFECT_DIRECTIONS[4] = { { 0.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, -1.0f }, { -1.0f, 0.0f } };
		const Point2F* dir = &EFFECT_DIRECTIONS[direction];

		if (Effect_Spawn_RockFall((RockFallType)rockFallType, bx, by, x, y, Map3D_GetWorldZ(Lego_GetMap(), x, y), dir->x, dir->y))
		{
			blockValue(Lego_GetLevel(), bx, by).flags1 |= BLOCK1_ROCKFALLFX;
		}
	}
}
VC5_SYMPAD_Y(14, 905719);


// <LegoRR.exe: no separate copy>
/// Returns the surface type of a block.
LegoRR::Lego_SurfaceType __cdecl LegoRR::Lego_GetBlockTerrain(sint32 bx, sint32 by)
{
	return (Lego_SurfaceType)blockValue(Lego_GetLevel(), bx, by).terrain;
}

// <LegoRR.exe @004319e0>
/// Returns the 16-bit value of a block in a loaded .map file.
uint32 __cdecl LegoRR::MapShared_GetBlock(uint32 memHandle, sint32 bx, sint32 by)
{
	uint32 width, height;
	const uint16* blocks = ((Game_MapFileInfo*)Gods98::Mem_AddressHandle(memHandle))->blocks;
	MapShared_GetDimensions(memHandle, &width, &height);
	return blocks[width * by + bx];
}

// <LegoRR.exe @00431a30>
/// Returns if any selected unit passes the block check for the given block.
bool32 __cdecl LegoRR::Level_AnySelectedUnitCanDrill(uint32 bx, uint32 by, bool32 singleWidthMode)
{
	uint32 numSelected;
	LegoObject** units = Message_GetSelectedUnits2(&numSelected);
	if (units != nullptr) {
		for (uint32 i = 0; i < numSelected; i++) {
			if (LiveObject_CanDrillBlock(units[i], bx, by, singleWidthMode, true)) {
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @00431ab0>
/// Returns if any selected unit can reinforce the given block.
bool32 __cdecl LegoRR::Level_AnySelectedUnitCanReinforce(uint32 bx, uint32 by)
{
	uint32 numSelected;
	LegoObject** units = Message_GetSelectedUnits2(&numSelected);
	if (units != nullptr) {
		for (uint32 i = 0; i < numSelected; i++) {
			if (LiveObject_CanReinforceBlock(units[i], bx, by)) {
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @00431b20>

bool32 __cdecl LegoRR::Level_CanBuildOnBlock(sint32 bx, sint32 by, bool32 isPath, bool32 isWaterEntrance)
{
	Point2I blockPos;
	const Lego_Block* block = &Lego_GetLevel()->blocks[by * Lego_GetLevel()->width + bx];
	blockPos.x = bx;
	blockPos.y = by;

	if (!(block->flags2 & BLOCK2_SLUGHOLE_EXPOSED) &&
		!Construction_Zone_ExistsAtBlock(&blockPos) &&
		!(block->flags1 & BLOCK1_PATH) &&
		(!isPath || !isWaterEntrance || block->terrain == Lego_SurfaceType_Lake) &&
		(!isPath || !(block->flags1 & BLOCK1_BUILDINGPATH)) &&
		(isWaterEntrance || block->terrain != Lego_SurfaceType_Lake) &&
		block->terrain != Lego_SurfaceType_Lava &&
		(block->flags1 & BLOCK1_FLOOR) &&
		(block->flags1 & BLOCK1_CLEARED) &&
		!(block->flags1 & (BLOCK1_BUILDINGSOLID|BLOCK1_BUILDINGPATH|BLOCK1_FOUNDATION)) &&
		!ElectricFence_HasFence(bx, by))
	{
		Point2I DIRECTIONS[4] = {
			{  0, -1 },
			{  1,  0 },
			{  0,  1 },
			{ -1,  0 },
		};
		for (uint32 i = 0; i < 4; i++) {
			const Lego_Block* adjacentBlock = &Lego_GetLevel()->blocks[(DIRECTIONS[i].y + by) * Lego_GetLevel()->width + bx + DIRECTIONS[i].x];
			if (adjacentBlock->terrain == Lego_SurfaceType_RechargeSeam)
				return false;
		}
		return true;
	}
	return false;
	VC5_SYMPAD_Y(13, 10392); // keeps the file's symbol counter where the later functions need it
	VC5_SYMPAD_Y(1, 10393);
}

// <LegoRR.exe: address not established>
/// Finds an adjacent block an object can cross to (cycling the starting direction each call), optionally skipping walls.

namespace LegoRR {
static __inline bool32 Level_Block_IsWall_Inline(uint32 bx, uint32 by)
{
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		const BlockFlags1 flags1 = blockValue(Lego_GetLevel(), bx, by).flags1;
		return ((flags1 & BLOCK1_WALL) && !(flags1 & BLOCK1_FLOOR));
	}
	return false;
}
}
// Stock body: Level_Block_IsWall inlined, block coordinates written out at each use (no bx/by locals).
bool32 __cdecl LegoRR::LiveObject_FindAdjacentCrossableBlock(LegoObject* liveObj, const Point2I* blockPos, OUT Point2I* blockOffPos, bool32 skipWalls)
{
	Point2I DIRECTIONS[4] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	uint32 i;

	gamectrlGlobs.direction_178 = (Direction)(gamectrlGlobs.direction_178 + 1);

	for (i = 0; i < 4; i++) {
		uint32 dir = gamectrlGlobs.direction_178;
		dir = (dir + i) % 4;

		if (skipWalls && Level_Block_IsWall_Inline(blockPos->x + DIRECTIONS[dir].x, blockPos->y + DIRECTIONS[dir].y)) {
			continue;
		}

		if (Lego_GetCrossTerrainType(liveObj, blockPos->x + DIRECTIONS[dir].x, blockPos->y + DIRECTIONS[dir].y,
									 blockPos->x + DIRECTIONS[dir].x, blockPos->y + DIRECTIONS[dir].y, false)) {
			blockOffPos->x = blockPos->x + DIRECTIONS[dir].x;
			blockOffPos->y = blockPos->y + DIRECTIONS[dir].y;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00431da0>
/// Returns how an object can cross onto block 1 from block 2: 0 = can't cross, 1 = can cross, 2 = diagonal, 3 = wall (single-width dig).
sint32 __cdecl LegoRR::Lego_GetCrossTerrainType(LegoObject* liveObj, sint32 bx1, sint32 by1, sint32 bx2, sint32 by2, bool32 strictCheck)
{

	Lego_Level* level = Lego_GetLevel();
	bool32 crossWater = false;
	bool32 crossLand = true;
	bool32 crossLava = false;
	bool32 enterToolStore = false;
	const Lego_Block* block1 = &level->blocks[by1 * level->width + bx1];
	const Lego_Block* block2 = &level->blocks[by2 * level->width + bx2];
	sint32 result = 1;
	const Point2I DIRECTIONS[4] = {
		{  0, -1 },
		{  1,  0 },
		{  0,  1 },
		{ -1,  0 },
	};
	bool32 singleWidthDig; // stock: only cleared on the liveObj == nullptr path

	if (liveObj != nullptr && (StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) && liveObj->driveObject == nullptr) {
		return 0;
	}

	// Direction index from block 2 to block 1 (4 if not adjacent).
	uint32 dirIndex;
	for (dirIndex = 0; dirIndex < 4; dirIndex++) {
		if (bx2 + DIRECTIONS[dirIndex].x == bx1 && by2 + DIRECTIONS[dirIndex].y == by1)
			break;
	}

	if (liveObj != nullptr) {
		if (liveObj->type == LegoObject_ElectricFence) {
			return 0;
		}
		enterToolStore = (StatsObject_GetStatsFlags3(liveObj) & STATS3_ENTERTOOLSTORE);
		singleWidthDig = (StatsObject_GetStatsFlags1(liveObj) & STATS1_SINGLEWIDTHDIG);
		crossWater     = (StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSWATER);
		crossLand      = (StatsObject_GetStatsFlags1(liveObj) & STATS1_CROSSLAND);
		crossLava      = (StatsObject_GetStatsFlags2(liveObj) & STATS2_CROSSLAVA);

		if (!strictCheck) {
			sint32 objBX, objBY;
			if (LegoObject_GetBlockPos(liveObj, &objBX, &objBY) && bx1 == objBX && by1 == objBY) {
				// Always allow moving within the block the object is currently on.
				return 1;
			}
		}
	}
	else {
		singleWidthDig = false;
	}

	if (block1->terrain == Lego_SurfaceType_Lake && !crossWater) {
		return 0;
	}
	if (block1->terrain != Lego_SurfaceType_Lake && !crossLand) {
		return 0;
	}

	if (block1->terrain == Lego_SurfaceType_Lava && (crossLava == 0) && !(block1->flags1 & BLOCK1_NOTHOT)) {
		return 0;
	}

	const BlockFlags1 flags1 = block1->flags1;
	if (flags1 & BLOCK1_BUILDINGSOLID) {
		return 0;
	}
	if (strictCheck && (flags1 & BLOCK1_INCORNER)) {
		return 0;
	}
	if (!enterToolStore && (block1->flags2 & BLOCK2_TOOLSTORE)) {
		return 0;
	}

	if (!(!singleWidthDig)) {
		if (flags1 & BLOCK1_WALL) {
			result = 3;
		}
		if (block1->predug == Lego_PredugType_Wall) {
			return 0;
		}

		if ((blockValue(level, bx1, by1).flags1 & BLOCK1_WALL) &&
			(blockValue(level, bx1 - 1, by1).terrain == Lego_SurfaceType_Lava || blockValue(level, bx1, by1 - 1).terrain == Lego_SurfaceType_Lava))
		{
			return 0;
		}
		if ((blockValue(level, bx1, by1).flags1 & BLOCK1_WALL) &&
			(blockValue(level, bx1 - 1, by1).terrain == Lego_SurfaceType_Water || blockValue(level, bx1, by1 - 1).terrain == Lego_SurfaceType_Water))
		{
			return 0;
		}

		/// NOTE: Vanilla only checks for diagonals when block 1 is directly above block 2 (direction index 0).
		if (dirIndex == 0) {
			if (flags1 & BLOCK1_DIAGONAL) result = 2;
			if (block2->flags1 & BLOCK1_DIAGONAL) result = 2;
		}
	} else {
		if (!(flags1 & BLOCK1_FLOOR)) {
			return 0;
		}
	}

	if (bx2 != bx1 && by2 != by1) {
		// Diagonal movement: both corner-sharing blocks must be floors.
		if ((blockValue(level, bx1, by2).flags1 & BLOCK1_FLOOR) && (blockValue(level, bx2, by1).flags1 & BLOCK1_FLOOR)) {
			return 2;
		}
	}
	return result;

}

VC5_SYMPAD_Y(10, 10776); // keeps the file's symbol counter where the later functions need it

// <LegoRR.exe @00432100>

void __cdecl LegoRR::Level_PowerGrid_AddPoweredBlock(const Point2I* blockPos)
{
	Lego_Level* level = legoGlobs.currLevel;
	level->blocks[level->width * blockPos->y + blockPos->x].flags2 |= BLOCK2_POWERED;

	legoGlobs.poweredBlocks[legoGlobs.poweredBlockCount].x = blockPos->x;
	legoGlobs.poweredBlocks[legoGlobs.poweredBlockCount].y = blockPos->y;
	legoGlobs.poweredBlockCount = legoGlobs.poweredBlockCount + 1;

	Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0);
}

// <LegoRR.exe @004321a0>

void __cdecl LegoRR::Level_PowerGrid_UpdateUnpoweredBlockSurfaces(void)
{
	Lego_Level* level = legoGlobs.currLevel;
	uint i = 0;
	if (legoGlobs.unpoweredBlockCount > 0) {
		Point2I* blockPos = legoGlobs.unpoweredBlocks;
		do {
			if ((level->blocks[level->width * blockPos->y + blockPos->x].flags2 & BLOCK2_POWERED) == BLOCK2_NONE) {
				Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0);
			}
			i = i + 1;
			blockPos = blockPos + 1;
		} while (i < legoGlobs.unpoweredBlockCount);
	}
	legoGlobs.unpoweredBlockCount = 0;
}

// <LegoRR.exe @00432200>

void __cdecl LegoRR::Level_PowerGrid_UnpowerPoweredBlocks(void)
{
	Lego_Level* level = legoGlobs.currLevel;
	for (uint32 i = 0; i < legoGlobs.poweredBlockCount; i++) {
		legoGlobs.unpoweredBlocks[i] = legoGlobs.poweredBlocks[i];
		Point2I* blockPos = &legoGlobs.poweredBlocks[i];
		blockValue(level, blockPos->x, blockPos->y).flags2 &= ~BLOCK2_POWERED;
	}
	legoGlobs.unpoweredBlockCount = legoGlobs.poweredBlockCount;
	legoGlobs.poweredBlockCount = 0;
}

// <LegoRR.exe @00432270>

void __cdecl LegoRR::Level_PowerGrid_AddDrainPowerBlock(const Point2I* blockPos)
{
	Lego_Level* level = legoGlobs.currLevel;
	level->blocks[level->width * blockPos->y + blockPos->x].flags2 |= BLOCK2_DRAINPOWER_TEMP;

	legoGlobs.powerDrainBlocks[legoGlobs.powerDrainCount].x = blockPos->x;
	legoGlobs.powerDrainBlocks[legoGlobs.powerDrainCount].y = blockPos->y;
	legoGlobs.powerDrainCount = legoGlobs.powerDrainCount + 1;

}

VC5_SYMPAD_Y(128, 906032); VC5_SYMPAD_Y(138, 956032);




// <LegoRR.exe @004322d0>
bool32 __cdecl LegoRR::Level_PowerGrid_IsDrainPowerBlock(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	const Lego_Block* block = &blockValue(level, blockPos->x, blockPos->y);
	return (block->flags2 & BLOCK2_DRAINPOWER_TEMP);
}

// <LegoRR.exe @00432300>

void __cdecl LegoRR::Level_PowerGrid_ClearDrainPowerBlocks(void)
{
	Lego_Level* level = Lego_GetLevel();
	for (uint32 i = 0; i < legoGlobs.powerDrainCount; i++) {
		blockValue(level, legoGlobs.powerDrainBlocks[i].x, legoGlobs.powerDrainBlocks[i].y).flags2 &= ~BLOCK2_DRAINPOWER_TEMP;
	}
	legoGlobs.powerDrainCount = 0;
}

VC5_SYMPAD_Y(3, 906056);

// <LegoRR.exe @00432360>
/// Removes all building tile flags (solid, path, foundation, toolstore) from a block.
void __cdecl LegoRR::Level_Block_UnsetBuildingTile(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, blockPos->x, blockPos->y).flags1 &= ~(BLOCK1_PATH|BLOCK1_FOUNDATION|BLOCK1_BUILDINGPATH|BLOCK1_BUILDINGSOLID);
	blockValue(level, blockPos->x, blockPos->y).flags2 &= ~BLOCK2_TOOLSTORE;
	Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0); // 0 = reserved
}

VC5_SYMPAD_Y(127, 10978);
// <LegoRR.exe: no separate copy>
/// Unmarks a block as generating power.
void __cdecl LegoRR::Level_Block_UnsetGeneratePower(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, blockPos->x, blockPos->y).flags2 &= ~BLOCK2_GENERATEPOWER;
}

VC5_SYMPAD_Y(128, 906077); VC5_SYMPAD_Y(128, 956077); VC5_SYMPAD_Y(128, 1006077); VC5_SYMPAD_Y(18, 1056077);




// <LegoRR.exe @004323f0>
/// Marks a block as a toolstore building tile.
void __cdecl LegoRR::Level_Block_SetToolStoreBuilding(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, blockPos->x, blockPos->y).flags1 |= (BLOCK1_FOUNDATION|BLOCK1_BUILDINGPATH);
	blockValue(level, blockPos->x, blockPos->y).flags2 |= BLOCK2_TOOLSTORE;
	Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0); // 0 = reserved
}

// <LegoRR.exe @00432450>
/// Marks a block as a solid building tile.
void __cdecl LegoRR::Level_Block_SetSolidBuilding(sint32 bx, sint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, bx, by).flags1 |= (BLOCK1_FOUNDATION|BLOCK1_BUILDINGSOLID);
	Level_BlockUpdateSurface(level, bx, by, 0); // 0 = reserved
}

// <LegoRR.exe @00432490>
/// Marks a block as a building path tile.
void __cdecl LegoRR::Level_Block_SetPathBuilding(sint32 bx, sint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, bx, by).flags1 |= (BLOCK1_PATH|BLOCK1_FOUNDATION|BLOCK1_BUILDINGPATH);
	Level_BlockUpdateSurface(level, bx, by, 0); // 0 = reserved
}

// <LegoRR.exe @004324d0>
/// Sets or clears the electric fence request flag of a block.
void __cdecl LegoRR::Level_Block_SetFenceRequest(sint32 bx, sint32 by, bool32 state)
{
	Lego_Level* level = Lego_GetLevel();
	if (state) blockValue(level, bx, by).flags2 |= BLOCK2_FENCEREQUEST;
	else       blockValue(level, bx, by).flags2 &= ~BLOCK2_FENCEREQUEST;
}

// <LegoRR.exe @00432520>
/// Returns if a block has an electric fence request.
bool32 __cdecl LegoRR::Level_Block_IsFenceRequest(sint32 bx, sint32 by)
{
	return (blockValue(Lego_GetLevel(), bx, by).flags2 & BLOCK2_FENCEREQUEST);
}

// <LegoRR.exe @00432550>
/// Originally optional path building check, always returns true.
bool32 __cdecl LegoRR::Level_CanBuildPath(const Point2I* blockPos)
{
	return true;
}

// <LegoRR.exe @00432560>
/// Sets or clears the layed path flag of a block and updates its surface.
void __cdecl LegoRR::Level_Block_SetLayedPath(const Point2I* blockPos, bool32 state)
{
	Lego_Level* level = Lego_GetLevel();
	if (state) blockValue(level, blockPos->x, blockPos->y).flags1 |= BLOCK1_LAYEDPATH;
	else       blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_LAYEDPATH;
	Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0); // 0 = reserved
}

VC5_SYMPAD_Y(3, 11051);
// <LegoRR.exe @004325d0>
/// Marks a block as generating power.
void __cdecl LegoRR::Level_Block_SetGeneratePower(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	blockValue(level, blockPos->x, blockPos->y).flags2 |= BLOCK2_GENERATEPOWER;
}

VC5_SYMPAD_Y(29, 906152);

// <LegoRR.exe @00432600>
/// Turns a cleared, non-lava block into a power path, and updates it and its neighbours.
bool32 __cdecl LegoRR::Level_Block_SetPath(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	Lego_Block* block = &blockValue(level, blockPos->x, blockPos->y);

	if ((block->flags1 & BLOCK1_CLEARED) && block->terrain != Lego_SurfaceType_Lava) {
		const Point2I DIRECTIONS[5] = {
			{  0,  0 },
			{  0, -1 },
			{  1,  0 },
			{  0,  1 },
			{ -1,  0 },
		};

		if (block->flags1 & BLOCK1_ERODEACTIVE) {
			/// NOTE: Vanilla does not set the path flag for an eroding block, it only stops the erosion.
			Erosion_AddOrRemoveLavaBlock(blockPos, false);
			blockValue(level, blockPos->x, blockPos->y).erodeStage = 0;
		}
		else {
			block->flags1 |= BLOCK1_PATH;
		}

		blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_LAYEDPATH;

		for (uint32 i = 0; i < 5; i++) {
			Level_BlockUpdateSurface(level, blockPos->x + DIRECTIONS[i].x, blockPos->y + DIRECTIONS[i].y, 0); // 0 = reserved
		}
		LegoObject_RequestPowerGridUpdate();
		return true;
	}
	return false;
}

VC5_SYMPAD_Y(4, 15184);
// <LegoRR.exe @00432710>
/// Sets or clears the busy floor flag of a block.
void __cdecl LegoRR::Level_Block_SetBusyFloor(const Point2I* blockPos, bool32 busyFloor)
{
	Lego_Level* level = Lego_GetLevel();

	if (busyFloor) {
		blockValue(level, blockPos->x, blockPos->y).flags1 |= BLOCK1_BUSY_FLOOR;
	}
	else {
		blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_BUSY_FLOOR;
	}
}

// <LegoRR.exe @00432770>
/// Returns if an object can drill the given wall block (or with singleWidthMode, dig a single-width tunnel at a solid-rock corner).
bool32 __cdecl LegoRR::LiveObject_CanDrillBlock(LegoObject* liveObj, uint32 bx, uint32 by, bool32 singleWidthMode, bool32 failIfCarrying)
{
	Lego_Level* level = Lego_GetLevel();
	const Lego_Block* block = &blockValue(level, bx, by);

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) && liveObj->driveObject == nullptr) {
		return false;
	}
	if (singleWidthMode && !(StatsObject_GetStatsFlags1(liveObj) & STATS1_SINGLEWIDTHDIG)) {
		return false;
	}
	if (failIfCarrying && (liveObj->flags1 & LIVEOBJ1_CARRYING)) {
		return false;
	}
	if (!(liveObj->flags3 & LIVEOBJ3_CANDIG)) {
		return false;
	}
	if (StatsObject_GetDrillTimeType(liveObj, (Lego_SurfaceType)block->terrain) == 0.0f) {
		return false;
	}

	const uint32 width = level->width;
	if (bx >= (width - 2) || by >= (level->height - 2)) {
		return false;
	}

	if (singleWidthMode) {
		if (block->predug != Lego_PredugType_Wall) {
			return false;
		}

		const Point2I DIRECTIONS_CORNER[4] = {
			{ -1, -1 },
			{  0, -1 },
			{  0,  0 },
			{ -1,  0 },
		};

		const Point2I DIRECTIONS_ADJ[4] = {
			{  0, -1 },
			{  1,  0 },
			{  0,  1 },
			{ -1,  0 },
		};
		uint32 i;
		for (i = 0; i < 4; i++) {
			if (level->blocks[(by + DIRECTIONS_ADJ[i].y) * width + (bx + DIRECTIONS_ADJ[i].x)].predug != Lego_PredugType_Wall)
				break;
		}
		if (i >= 4) return false;

		for (i = 0; i < 4; i++) {
			if (level->blocks[(by + DIRECTIONS_CORNER[i].y) * width + (bx + DIRECTIONS_CORNER[i].x)].terrain != Lego_SurfaceType_Immovable &&
				level->blocks[(by + DIRECTIONS_CORNER[i].y) * width + (bx + DIRECTIONS_CORNER[i].x)].terrain != Lego_SurfaceType_Water)
				break;
		}
		if (i < 4) return true;
	}
	else {
		if ((block->flags1 & BLOCK1_WALL) && !(block->flags1 & BLOCK1_INCORNER) &&
			block->terrain != Lego_SurfaceType_Immovable && block->terrain != Lego_SurfaceType_Water &&
			block->terrain != Lego_SurfaceType_RechargeSeam)
		{
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00432950>
/// Returns if an object is able to dynamite the given (non-border) wall block.
bool32 __cdecl LegoRR::LiveObject_CanDynamiteBlockPos(LegoObject* liveObj, uint32 bx, uint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	if ((liveObj->flags3 & LIVEOBJ3_CANDYNAMITE) && bx > 0 && by > 0 &&
		bx < (level->width - 2) && by < (level->height - 2))
	{
		const Lego_Block* block = &blockValue(level, bx, by);
		if ((block->flags1 & BLOCK1_WALL) && !(block->flags1 & BLOCK1_INCORNER) &&
			block->terrain != Lego_SurfaceType_Immovable && block->terrain != Lego_SurfaceType_RechargeSeam &&
			block->terrain != Lego_SurfaceType_Water)
		{
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004329d0>
/// Returns if a block is inside the map and is a floor (used for BirdScarer placement).
bool32 __cdecl LegoRR::Level_Block_IsGround_alt(LegoObject* liveObj, uint32 bx, uint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	if (Map3D_IsInsideDimensions(level->map, bx, by) && (blockValue(level, bx, by).flags1 & BLOCK1_FLOOR)) {
		return true;
	}
	return false;
}

// <LegoRR.exe @00432a20>
/// Returns if an object (or anyone, when null) can reinforce the given (non-border) wall block.
bool32 __cdecl LegoRR::LiveObject_CanReinforceBlock(OPTIONAL LegoObject* liveObj, uint32 bx, uint32 by)
{
	Lego_Level* level = Lego_GetLevel();
	if ((liveObj == nullptr || (liveObj->flags3 & LIVEOBJ3_CANREINFORCE)) && bx > 0 && by > 0 &&
		bx < (level->width - 2) && by < (level->height - 2))
	{
		const Lego_Block* block = &blockValue(level, bx, by);
		if ((block->flags1 & BLOCK1_WALL) && !(block->flags1 & BLOCK1_REINFORCED) &&
			block->terrain != Lego_SurfaceType_RechargeSeam && block->terrain != Lego_SurfaceType_OreSeam &&
			block->terrain != Lego_SurfaceType_CrystalSeam)
		{
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00432aa0>
/// Returns if a block is a solid building tile, optionally also counting toolstore tiles.

bool32 __cdecl LegoRR::Level_Block_IsSolidBuilding(uint32 bx, uint32 by, bool32 includeToolStore)
{
	Lego_Level* level = Lego_GetLevel();
	if (includeToolStore) {
		if (((level->blocks[level->width * by + bx].flags1 & BLOCK1_BUILDINGSOLID) == 0) &&
			((level->blocks[level->width * by + bx].flags2 & BLOCK2_TOOLSTORE) == 0))
		{
			return false;
		}
		return true;
	}
	return (level->blocks[level->width * by + bx].flags1 & BLOCK1_BUILDINGSOLID);
}

// <LegoRR.exe @00432b00>
bool32 __cdecl LegoRR::Level_Block_IsRockFallFX(uint32 bx, uint32 by)
{
	/// TODO: Why is size - 1 being used here?
	// Unsigned comparisons skip needing to check >= 0.
	if ((uint32)bx < (Lego_GetLevel()->width - 1) && (uint32)by < (Lego_GetLevel()->height - 1)) {
		return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_ROCKFALLFX);
	}
	return false;
}

// <LegoRR.exe @00432b50>
/// Returns if a block (excluding the last row/column) is a floor.
bool32 __cdecl LegoRR::Level_Block_IsGround(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_FLOOR);
	}
	return false;
}

// <LegoRR.exe @00432b90>
/// Returns if a block is an ore, crystal, or recharge seam.
bool32 __cdecl LegoRR::Level_Block_IsSeamWall(uint32 bx, uint32 by)
{
	const uint8 terrain = blockValue(Lego_GetLevel(), bx, by).terrain;
	return (terrain == Lego_SurfaceType_OreSeam || terrain == Lego_SurfaceType_CrystalSeam ||
			terrain == Lego_SurfaceType_RechargeSeam);
}

// <LegoRR.exe @00432bd0>
/// Returns if a block (excluding the last row/column) is a wall and not a floor.
bool32 __cdecl LegoRR::Level_Block_IsWall(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		const BlockFlags1 flags1 = blockValue(Lego_GetLevel(), bx, by).flags1;
		if ((flags1 & BLOCK1_WALL) && !(flags1 & BLOCK1_FLOOR)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// Returns if a block has the destroyed connection flag (unused SingleWidthDig feature).
bool32 __cdecl LegoRR::Level_Block_IsDestroyedConnection(uint32 bx, uint32 by)
{
	return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_DESTROYEDCONNECTION);
}

// <LegoRR.exe @00432c50>
/// Returns the number of rubble layers on a block (0 when fully cleared).
uint32 __cdecl LegoRR::Level_Block_GetRubbleLayers(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	const BlockFlags1 flags1 = blockValue(level, blockPos->x, blockPos->y).flags1;
	if (flags1 & BLOCK1_CLEARED) {
		return 0;
	}
	return (flags1 & BLOCK1_RUBBLE_FULL) + 1;
}

// <LegoRR.exe @00432c90>
/// Clears one layer of rubble from a block, returns true if the block is now fully cleared.
bool32 __cdecl LegoRR::Level_Block_ClearRubbleLayer(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	Lego_Block* block = &blockValue(level, blockPos->x, blockPos->y);
	bool32 result = true;

	const BlockFlags1 flags1 = block->flags1;
	const uint32 rubble = (flags1 & BLOCK1_RUBBLE_FULL); // BLOCK1_RUBBLE_FULL doubles as the rubble mask.

	if (!(flags1 & BLOCK1_CLEARED)) {
		if (rubble == 0) {
			block->flags1 = flags1 | BLOCK1_CLEARED;
			Info_RemoveAllAtBlockPos(blockPos);
			Interface_BackToMain_IfSelectedRubble_IsBlockPos(blockPos);
			AITask_DelayOrRemoveClearReferences(blockPos, false);

			Vector3F worldPos, vecRandom;
			Map3D_BlockToWorldPos(level->map, blockPos->x, blockPos->y, &worldPos.x, &worldPos.y);
			worldPos.z = Map3D_GetWorldZ(level->map, worldPos.x, worldPos.y);
			Gods98::Maths_Vector3DRandom(&vecRandom);
			vecRandom.z = 0.0f;
			Effect_Spawn_Particle(MISCOBJECT_PATHDUST, &worldPos, &vecRandom);
		}
		else {
			block->flags1 = (BlockFlags1)((flags1 & ~BLOCK1_RUBBLE_FULL) | ((rubble - 1) & BLOCK1_RUBBLE_FULL));
			result = false;
		}
		Level_BlockUpdateSurface(level, blockPos->x, blockPos->y, 0); // 0 = reserved
	}
	return result;
}

// <LegoRR.exe @00432d90>
/// Returns if a block (excluding the last row/column) is reinforced.
bool32 __cdecl LegoRR::Level_Block_IsReinforced(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_REINFORCED);
	}
	return false;
}

VC5_SYMPAD_Y(8, 15444);
// <LegoRR.exe @00432e00>
/// Sets or clears the busy wall flag of a block.
void __cdecl LegoRR::Level_Block_SetBusy(const Point2I* blockPos, bool32 state)
{
	Lego_Level* level = Lego_GetLevel();
	if (state) (uint32&)blockValue(level, blockPos->x, blockPos->y).flags1 |= BLOCK1_BUSY_WALL;
	else       blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_BUSY_WALL;
}

// <LegoRR.exe @00432e60>
/// Returns if a block is an inner or outer corner wall.
bool32 __cdecl LegoRR::Level_Block_IsCorner(uint32 bx, uint32 by)
{
	if ((blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_INCORNER) || (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_OUTCORNER)) {
		return true;
	}
	return false;
}

VC5_SYMPAD_Y(22, 906471);

// <LegoRR.exe @00432e90>
bool32 __cdecl LegoRR::Level_Block_IsInitiallyExposed(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return (blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_INITIALLYEXPOSED);
}

VC5_SYMPAD_Y(128, 906480); VC5_SYMPAD_Y(129, 956480);

// <LegoRR.exe @00432ec0>
/// Returns if a block is immovable rock.
bool32 __cdecl LegoRR::Level_Block_IsImmovable(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return (blockValue(level, blockPos->x, blockPos->y).terrain == Lego_SurfaceType_Immovable);
}

VC5_SYMPAD_Y(12, 906490);

// <LegoRR.exe @00432f00>
/// Returns if a block is lava.
bool32 __cdecl LegoRR::Level_Block_IsLava(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return (blockValue(level, blockPos->x, blockPos->y).terrain == Lego_SurfaceType_Lava);
}

// <LegoRR.exe @00432f40>
/// Returns if a block is neither a wall nor a floor (out-of-bounds counts as true).
bool32 __cdecl LegoRR::Level_Block_IsNotWallOrGround(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		return !(blockValue(Lego_GetLevel(), bx, by).flags1 & (BLOCK1_WALL|BLOCK1_FLOOR));
	}
	return true;
}

// <LegoRR.exe @00432f90>
/// Returns if a block (excluding the last row/column) has been surveyed.
bool32 __cdecl LegoRR::Level_Block_IsSurveyed(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_SURVEYED);
	}
	return false;
}

// <LegoRR.exe @00432fd0>
/// Returns if a wall has a diagonal connection between two wall tiles and two ground tiles.
bool32 __cdecl LegoRR::Level_Block_IsGap(uint32 bx, uint32 by)
{
	return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_DIAGONAL);
}

// <LegoRR.exe: no separate copy>
/// Returns the outer corner flag of a block (despite the name).
bool32 __cdecl LegoRR::Level_Block_IsCornerInner(uint32 bx, uint32 by)
{
	/// NOTE: Vanilla checks BLOCK1_OUTCORNER (0x80) here, despite the function's name.
	return (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_OUTCORNER);
}

// <LegoRR.exe @00433030>
/// Returns if a block is a building path tile.
bool32 __cdecl LegoRR::Level_Block_IsPathBuilding(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return (blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_BUILDINGPATH);
}

// <LegoRR.exe @00433060>
/// Returns if a block generates power.
bool32 __cdecl LegoRR::Level_Block_IsGeneratePower(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	return (blockValue(level, blockPos->x, blockPos->y).flags2 & BLOCK2_GENERATEPOWER);
}

// <LegoRR.exe @00433090>
/// Returns if an in-bounds block is a power path.
bool32 __cdecl LegoRR::Level_Block_IsPath(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	if (blockPos->x >= 0 && blockPos->y >= 0 && blockPos->x < (sint32)level->width && blockPos->y < (sint32)level->height) {
		return (blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_PATH);
	}
	return false;
}

VC5_SYMPAD_Y(2, 11485);
// <LegoRR.exe @004330e0>
/// Returns if a block is a building foundation or busy floor (used to keep Rock Monsters away).
bool32 __cdecl LegoRR::Level_Block_IsFoundationOrBusyFloor(const Point2I* blockPos)
{
	Lego_Level* level = Lego_GetLevel();
	if ((blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_FOUNDATION) || (blockValue(level, blockPos->x, blockPos->y).flags1 & BLOCK1_BUSY_FLOOR)) {
		return true;
	}
	return false;
}

// <LegoRR.exe @00433120>
/// Sets or clears the dozer clearing flag of a block.
void __cdecl LegoRR::Level_Block_SetDozerClearing(const Point2I* blockPos, bool32 state)
{
	Lego_Level* level = Lego_GetLevel();

	if (state) {
		blockValue(level, blockPos->x, blockPos->y).flags1 |= BLOCK1_DOZERCLEARING;
	}
	else {
		blockValue(level, blockPos->x, blockPos->y).flags1 &= ~BLOCK1_DOZERCLEARING;
	}
}

// <LegoRR.exe @00433180>
/// Returns if an object takes damage from the surface at a block (lava or landslide), and optionally the damage amount.

bool32 __cdecl LegoRR::Level_GetObjectDamageFromSurface(LegoObject* liveObj, sint32 bx, sint32 by, real32 elapsedGame, real32* damage)
{
	Lego_Level* level = Lego_GetLevel();
	LegoObject_Type objType = liveObj->type;

	if (objType == LegoObject_PowerCrystal) return false;
	if (objType == LegoObject_Ore) return false;
	if (objType == LegoObject_Boulder) return false;
	if (objType == LegoObject_Dynamite) return false;
	if (objType == LegoObject_ElectricFence) return false;
	if (objType == LegoObject_OohScary) return false;
	if (objType == LegoObject_ElectricFenceStud) return false;
	if (objType == LegoObject_Path) return false;
	if (objType == LegoObject_Pusher) return false;
	if (objType == LegoObject_Freezer) return false;
	if (objType == LegoObject_IceCube) return false;
	if (objType == LegoObject_LaserShot) return false;

	if ((liveObj->driveObject != 0) && !(StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN)) {
		return false;
	}

	sint32 blockIndex = by * level->width + bx;
	Lego_Block* block = &level->blocks[blockIndex];
	if ((block->terrain == Lego_SurfaceType_Lava) && !(block->flags1 & BLOCK1_NOTHOT) &&
		!(StatsObject_GetStatsFlags2(liveObj) & STATS2_CROSSLAVA))
	{
		if (damage != 0) {
			*damage = elapsedGame;
		}
		return true;
	}

	blockIndex = by * level->width + bx;
	if (level->blocks[blockIndex].flags1 & BLOCK1_LANDSLIDING) {
		if (damage != 0) {
			*damage = (real32)Weapon_GetDamageForObject((uint32)Weapon_GetWeaponIDByName("RockFallIn"), liveObj) * elapsedGame;
		}
		return true;
	}
	return false;
}

// <LegoRR.exe: no separate copy>
/// Returns the direction of a block.
uint32 __cdecl LegoRR::Level_Block_GetDirection(uint32 bx, uint32 by)
{
	return blockValue(Lego_GetLevel(), bx, by).direction;
}

// <LegoRR.exe @004332f0>
/// Marks a block (excluding the last row/column) as surveyed.
void __cdecl LegoRR::Level_Block_SetSurveyed(uint32 bx, uint32 by)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		blockValue(Lego_GetLevel(), bx, by).flags1 |= BLOCK1_SURVEYED;
	}
}

// <LegoRR.exe @00433330>
/// Gets the surface type of a block (excluding the last row/column), returns false if out of bounds.
bool32 __cdecl LegoRR::Level_Block_GetSurfaceType(uint32 bx, uint32 by, OUT Lego_SurfaceType* surfaceType)
{
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (Lego_GetLevel()->width - 1) && by < (Lego_GetLevel()->height - 1)) {
		*surfaceType = (Lego_SurfaceType)blockValue(Lego_GetLevel(), bx, by).terrain;
		return true;
	}
	return false;
}

VC5_SYMPAD_Y(19, 906665);





// <LegoRR.exe @00433380>
/// Sets the roof vertices of a block, lowered by DigDepth+RoofHeight where the ground has been exposed.
void __cdecl LegoRR::Level_Block_LowerRoofVertices(Lego_Level* level, uint32 bx, uint32 by)
{
	Map3D* map = level->map;
	// Unsigned comparisons skip needing to check >= 0.
	if (bx < (level->width - 1) && by < (level->height - 1)) {
		Vector3F vertPoses[4];
		Map3D_GetBlockVertexPositions(map, bx, by, vertPoses);

		const Lego_Block* block = &blockValue(level, bx, by);
		if (block->flags1 & BLOCK1_FLOOR) {
			const real32 lower = level->DigDepth + level->RoofHeight;
			vertPoses[0].z -= lower;
			vertPoses[1].z -= lower;
			vertPoses[2].z -= lower;
			vertPoses[3].z -= lower;
		}
		else if (block->flags1 & BLOCK1_WALL) {
			// Only lower the corners whose block has an exposed cavern.
			if (blockValue(level, bx,     by    ).predug == Lego_PredugType_Cavern_Exposed) vertPoses[0].z -= level->DigDepth + level->RoofHeight;
			if (blockValue(level, bx + 1, by    ).predug == Lego_PredugType_Cavern_Exposed) vertPoses[1].z -= level->DigDepth + level->RoofHeight;
			if (blockValue(level, bx + 1, by + 1).predug == Lego_PredugType_Cavern_Exposed) vertPoses[2].z -= level->DigDepth + level->RoofHeight;
			if (blockValue(level, bx,     by + 1).predug == Lego_PredugType_Cavern_Exposed) vertPoses[3].z -= level->DigDepth + level->RoofHeight;
		}
		else {
			return;
		}
		Roof_SetBlockRoofVertices(bx, by, &vertPoses[0], &vertPoses[1], &vertPoses[2], &vertPoses[3]);
	}
}

// <LegoRR.exe @004334c0>
/// Gets the dimensions of a loaded .map file.
void __cdecl LegoRR::MapShared_GetDimensions(uint32 memHandle, OUT uint32* width, OUT uint32* height)
{
	const uint32* dims = &((const Game_MapFileInfo*)Gods98::Mem_AddressHandle(memHandle))->width;
	*width = dims[0];
	*height = dims[1];
}

// <LegoRR.exe @004334f0>
/// Reads the Main graphics settings (FPClipBlocks, quality, dither, filter, etc.) and sets up 3D rendering.
bool32 __cdecl LegoRR::Lego_LoadGraphicsSettings(void)
{
	const char* str = Gods98::Config_GetTempStringValue(legoGlobs.config, Main_ID("fpclipblocks"));
	if (str != nullptr) {
		str = Gods98::Config_GetTempStringValue(legoGlobs.config, Main_ID("fpclipblocks"));
	}
	else {
		str = "";
	}
	if (0.0f == (legoGlobs.FPClipBlocks = (real32)std::atof(str))) {
		return false;
	}

	const char* qualityName = Gods98::Config_GetTempStringValue(legoGlobs.config, Main_ID("quality"));
	if (qualityName == nullptr) {
		return false;
	}

	Gods98::Graphics_Quality quality;
	if (::_stricmp("gouraud", qualityName) == 0) {
		quality = Gods98::Graphics_Quality::Gouraud;
	}
	else if (::_stricmp("flat", qualityName) == 0) {
		quality = Gods98::Graphics_Quality::Flat;
	}
	else if (::_stricmp("wireframe", qualityName) == 0) {
		quality = Gods98::Graphics_Quality::Wireframe;
	}
	else {
		return false;
	}
	legoGlobs.quality = quality;

	const BoolTri dither       = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("dither"));
	const BoolTri filter       = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("filter"));
	const BoolTri blend        = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("blend"));
	const BoolTri sort         = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("sort"));
	const BoolTri mipmap       = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("mipmap"));
	const BoolTri linearmipmap = Gods98::Config_GetBoolValue(legoGlobs.config, Main_ID("linearmipmap"));

	Gods98::Graphics_Setup3D(quality, (dither == BoolTri::BOOL3_TRUE), (filter == BoolTri::BOOL3_TRUE),
							 (mipmap == BoolTri::BOOL3_TRUE), (linearmipmap == BoolTri::BOOL3_TRUE),
							 (blend == BoolTri::BOOL3_TRUE), (sort == BoolTri::BOOL3_TRUE));
	return true;
}

// <LegoRR.exe @00433770>
/// Creates the game's lights (topdown/track spotlights, ambient, FP lights, call-to-arms and root spotlight).
bool32 __cdecl LegoRR::Lego_LoadLighting(void)
{
	real32 r, g, b;

	if (!Gods98::Config_GetRGBValue(legoGlobs.config, Main_ID("topspotrgb"), &r, &g, &b)) return false;
	legoGlobs.spotlightTop = Gods98::Container_MakeLight(legoGlobs.cameraMain->cont3, Gods98::Container_Light::Spot, r, g, b);
	if (legoGlobs.spotlightTop == nullptr) return false;
	Gods98::Container_Light_SetSpotPenumbra(legoGlobs.spotlightTop, 0.85f);
	Gods98::Container_Light_SetSpotUmbra(legoGlobs.spotlightTop, 0.4f);
	Gods98::Container_SetPosition(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, 200.0f, 140.0f, -130.0f);
	Gods98::Container_SetOrientation(legoGlobs.spotlightTop, legoGlobs.cameraMain->cont3, -1.0f, -0.8f, 0.75f, 0.0f, 1.0f, 0.0f);

	if (!Gods98::Config_GetRGBValue(legoGlobs.config, Main_ID("trackspotrgb"), &r, &g, &b)) return false;
	legoGlobs.spotlightTrack = Gods98::Container_MakeLight(legoGlobs.cameraTrack->cont2, Gods98::Container_Light::Spot, r, g, b);
	if (legoGlobs.spotlightTrack == nullptr) return false;
	Gods98::Container_SetPosition(legoGlobs.spotlightTrack, nullptr, 0.0f, 0.0f, -150.0f);
	Gods98::Container_SetOrientation(legoGlobs.spotlightTrack, nullptr, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);

	if (!Gods98::Config_GetRGBValue(legoGlobs.config, Main_ID("ambientrgb"), &r, &g, &b)) return false;
	legoGlobs.ambientLight = Gods98::Container_MakeLight(legoGlobs.rootCont, Gods98::Container_Light::Ambient, r, g, b);
	if (legoGlobs.ambientLight == nullptr) return false;

	if (!Gods98::Config_GetRGBValue(legoGlobs.config, Main_ID("fplightrgb"), &r, &g, &b)) return false;
	legoGlobs.pointLightFP = Gods98::Container_MakeLight(legoGlobs.cameraFP->contCam, Gods98::Container_Light::Point, r, g, b);
	if (legoGlobs.pointLightFP == nullptr) return false;

	// Optional.
	if (Gods98::Config_GetRGBValue(legoGlobs.config, Main_ID("fprotlightrgb"), &r, &g, &b)) {
		legoGlobs.dirLightFP = Gods98::Container_MakeLight(legoGlobs.cameraFP->contCam, Gods98::Container_Light::Directional, r, g, b);
	}
	else {
		legoGlobs.dirLightFP = nullptr;
	}

	legoGlobs.dirLightCallToArms = Gods98::Container_MakeLight(legoGlobs.cameraFP->contCam, Gods98::Container_Light::Directional, 1.0f, 0.0f, 0.0f);
	if (legoGlobs.dirLightCallToArms == nullptr) return false;

	legoGlobs.rootLight = Gods98::Container_Create(Gods98::Container_GetRoot());
	legoGlobs.rootSpotlight = Gods98::Container_MakeLight(legoGlobs.rootLight, Gods98::Container_Light::Spot, 1.0f, 1.0f, 1.0f);
	if (legoGlobs.rootSpotlight == nullptr) return false;

	LightEffects_Initialise(legoGlobs.rootSpotlight, legoGlobs.rootLight, 0.8f, 0.8f, 0.8f);
	Gods98::Container_SetOrientation(legoGlobs.rootSpotlight, nullptr, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	Gods98::Container_Light_SetSpotPenumbra(legoGlobs.rootSpotlight, 0.85f);
	Gods98::Container_Light_SetSpotUmbra(legoGlobs.rootSpotlight, 0.0f);

	Gods98::Container_Hide(legoGlobs.pointLightFP, true);
	if (legoGlobs.dirLightFP != nullptr) {
		Gods98::Container_Hide(legoGlobs.dirLightFP, true);
	}
	Gods98::Container_Hide(legoGlobs.spotlightTop, true);
	Gods98::Container_Hide(legoGlobs.spotlightTrack, true);
	Gods98::Container_Hide(legoGlobs.ambientLight, true);
	Gods98::Container_Hide(legoGlobs.rootSpotlight, true);
	Gods98::Container_Hide(legoGlobs.dirLightCallToArms, true);

	Gods98::Container_Light_SetSpotRange(legoGlobs.spotlightTop, 2000.0f);
	Gods98::Container_Light_SetSpotRange(legoGlobs.spotlightTrack, 2000.0f);
	Gods98::Container_Light_SetSpotRange(legoGlobs.rootSpotlight, 2000.0f);
	return true;
}

// <LegoRR.exe @00433be0>
/// Converts a 2D world position to a block position in the current level.
bool32 __cdecl LegoRR::Lego_WorldToBlockPos_NoZ(real32 xPos, real32 yPos, OUT sint32* bx, OUT sint32* by)
{
	return Map3D_WorldToBlockPos_NoZ(Lego_GetLevel()->map, xPos, yPos, bx, by);
}

// <LegoRR.exe @00433c10>
/// Randomly makes an object enter a nearby wall (RandomEnterWall), or start a random route (RandomMove).

// Stock body: Level_Block_IsWall inlined (helper returning the logical expression), float chance division
// after the Maths_Rand call.
bool32 __cdecl LegoRR::LiveObject_UpdateRandomMove(LegoObject* liveObj, real32 elapsed, bool32 forceMove)
{
	Point2I DIRECTIONS[4] = {
		{ -1,  0 },
		{  1,  0 },
		{  0, -1 },
		{  0,  1 },
	};
	real32 time;
	sint32 rng;
	sint32 bx, by;
	uint32 i;

	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_RANDOMENTERWALL) && !(liveObj->flags1 & LIVEOBJ1_MOVING) &&
		!LegoObject_IsBusy(liveObj) && elapsed != 0.0f)
	{
		if ((time = elapsed) > 300.0f) time = 300.0f;

		rng = (sint32)Gods98::Maths_Rand();
		if (((uint32)rng % (uint32)(300.0f / time)) == 0) {
			LegoObject_GetBlockPos(liveObj, &bx, &by);
			for (i = 0; i < 4; i++) {
				if (Level_Block_IsWall_Inline(bx + DIRECTIONS[i].x, by + DIRECTIONS[i].y)) {
					liveObj->health = -1.0f;
					LegoObject_TryDepart(liveObj);
					return true;
				}
			}
		}
	}

	if ((forceMove || (StatsObject_GetStatsFlags1(liveObj) & STATS1_RANDOMMOVE)) && !(liveObj->flags1 & LIVEOBJ1_MOVING) &&
		!LegoObject_IsBusy(liveObj))
	{
		real32 randomMoveTime = liveObj->stats->RandomMoveTime;
		if (elapsed != 0.0f) {
			if ((time = elapsed) > randomMoveTime) time = randomMoveTime;

			if (!forceMove) {
				rng = (sint32)Gods98::Maths_Rand();
				if (((uint32)rng % (uint32)(randomMoveTime / time)) != 0) {
					return false;
				}
			}
			LegoObject_TryFindRandomRoute(liveObj);
			return true;
		}
	}
	return false;
}

VC5_SYMPAD_Y(8, 11905); // was 3; the IsWall inline helper is now defined before LiveObject_FindAdjacentCrossableBlock

// <LegoRR.exe @00433e30>
/// Returns if a non-highpoly block's mesh is hidden.

#pragma inline_depth(0)
bool32 __cdecl LegoRR::Level_Block_IsMeshHidden(uint32 bx, uint32 by)
{
	if (!(legoGlobs.currLevel->blocks[legoGlobs.currLevel->width * by + bx].flags1 & BLOCK1_HIGHPOLY)) {

		if (Map3D_IsBlockMeshHidden(noinline(Lego_GetMap)(), bx, by) != 0) {

			return true;
		}
	}
	return false;
}
#pragma inline_depth()

// <LegoRR.exe @00433e80>
/// Determines which nearby blocks are visible in FP view, and which of them use high-poly detail meshes.

void __cdecl LegoRR::Lego_UpdateFPVisibleBlocks(Gods98::Container* contCamera, Gods98::Viewport* view, real32 fpClipBlocksMult, uint32 highPolyBlocks)
{
	struct HighPolyEntry // Sorted by Lego_QsortCompareHighPolyEntry (descending val at 0xc).
	{
		/*0,4*/ real32 x;
		/*4,4*/ real32 y;
		/*8,4*/ real32 dist;
		/*c,4*/ real32 val;
		/*10*/
	};
	/// NOTE: Vanilla uses fixed stack arrays with no bounds checks (300 roof-only blocks, 299 detail candidates).
	Point2U roofBlocks[300];
	HighPolyEntry entries[300];
	uint32 entryCount = 0; // defined before roofCount: stock zeroes entryCount first

	Lego_Level* level = Lego_GetLevel();
	Map3D* map = level->map;

	const real32 blockSize = Map3D_BlockSize(map);
	const sint32 radius = (sint32)(fpClipBlocksMult / blockSize);
	uint32 roofCount = 0;

	Vector3F camPos, camDir;
	sint32 camBX, camBY;
	Gods98::Container_GetPosition(contCamera, nullptr, &camPos);
	Map3D_WorldToBlockPos_NoZ(map, camPos.x, camPos.y, &camBX, &camBY);
	Gods98::Container_GetOrientation(contCamera, nullptr, &camDir, nullptr);

	// The `* 1.0` folds away (no code, no new $T) but changes VC5's schedule after Viewport_GetSize:
	// with the direct conversions below it gives stock's `mov ebx,[camBY]` before `xor eax,eax` and
	// stock's fstp timing (a named float for x gave the fstp timing but kept the xor first).
	const real32 cosFov = (real32)(std::cos(Gods98::Viewport_GetField(legoGlobs.viewMain) * 1.4f) * 1.0);

	uint32 x, y; // stock reuses the view-size outputs as the block coordinates of both loops
	Gods98::Viewport_GetSize(legoGlobs.viewMain, &x, &y);
	const Point2F viewSize = { (real32)x, (real32)y };

	sint32 startX = camBX - radius;
	sint32 startY = camBY - radius;
	sint32 endX   = camBX + radius;
	sint32 endY   = camBY + radius;
	if (startX < 0) startX = 0;
	if (startY < 0) startY = 0;
	if (endX < 0) endX = 0;
	if (endY < 0) endY = 0;
	if (endX >= (sint32)level->width)  endX = level->width - 1;
	if (endY >= (sint32)level->height) endY = level->height - 1;

	for (y = (uint32)startY; y < (uint32)endY; y++) {
		for (x = (uint32)startX; x < (uint32)endX; x++) {
			if (!(blockValue(level, x, y).flags1 & (BLOCK1_WALL|BLOCK1_FLOOR)))
				continue;

			Vector3F wPos;
			Map3D_BlockToWorldPos(map, x, y, &wPos.x, &wPos.y);
			wPos.z = Map3D_GetWorldZ(map, wPos.x, wPos.y);

			// The delta is one Vector3F object (not three scalars): that gives stock's frame slot order
			// for the bounds, counters and distance. The facing dot product goes through the scaled
			// vector (Maths_Vector3DScale + Maths_Vector3DDotProduct), as stock's x87 order shows.
			Vector3F d;
			d.x = wPos.x - camPos.x;
			d.y = wPos.y - camPos.y;
			d.z = wPos.z - camPos.z;
			const real32 dist = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
			if (!(dist < fpClipBlocksMult))
				continue;

			Vector3F n;
			Gods98::Maths_Vector3DScale(&n, &d, 1.0f / dist);
			const real32 dot = Gods98::Maths_Vector3DDotProduct(&n, &camDir);

			// Blocks very close to the camera are always included.
			bool32 isClose;
			real32 facing;
			if (dist < (dot - (-2.0f)) * blockSize) {
				facing = cosFov - (-1.0f);
				isClose = true;
			}
			else {
				facing = dot;
				isClose = false;
			}
			if (!(facing > cosFov))
				continue;

			Vector3F vertPoses[4];
			Map3D_GetBlockVertexPositions(map, x, y, vertPoses);

			entries[entryCount].x = (real32)x;
			entries[entryCount].y = (real32)y;
			entries[entryCount].dist = dist;
			entries[entryCount].val = Detail_GetBlockScreenVisibility(vertPoses, view, &viewSize, isClose);
			if (entries[entryCount].val > 0.0f) {
				entryCount++;
			}
			else {
				roofBlocks[roofCount].x = x;
				roofBlocks[roofCount].y = y;
				roofCount++;
			}
		}
	}

	legacy::qsort(entries, entryCount, sizeof(HighPolyEntry), (int (__cdecl*)(const void*, const void*))Lego_QsortCompareHighPolyEntry);

	fpClipBlocksMult *= 0.6666667f; // stock keeps the high-poly distance in the parameter slot
	uint32 highPolyCount = 0;
	for (uint32 i = 0; i < entryCount; i++) {
		x = (uint32)entries[i].x;
		y = (uint32)entries[i].y;

		if (highPolyCount < highPolyBlocks && entries[i].dist < fpClipBlocksMult) {
			const real32 scaleZ = 1.0f - (entries[i].dist / fpClipBlocksMult);
			const real32 brightness = scaleZ * 0.7f - -0.3f; // stock: fsub of a -0.3 constant, so brightness = 0.7*scaleZ + 0.3
			if ((legoGlobs.flags1 & GAME1_USEDETAIL) && Level_Block_UpdateDetailMesh(level, x, y, scaleZ, brightness)) {
				blockValue(level, x, y).flags1 |= BLOCK1_HIGHPOLY;
				Roof_AddVisibleBlock(x, y);
				highPolyCount++;
				continue;
			}
			Map3D_AddVisibleBlock(map, x, y);
			Roof_AddVisibleBlock(x, y);
			if (blockValue(level, x, y).flags1 & BLOCK1_SMOKE) {
				Smoke_Hide(blockValue(level, x, y).smoke, false);
			}
			blockValue(level, x, y).flags1 &= ~BLOCK1_HIGHPOLY;
		}
		else {
			blockValue(level, x, y).flags1 &= ~BLOCK1_HIGHPOLY;
			Map3D_AddVisibleBlock(map, x, y);
			Roof_AddVisibleBlock(x, y);
			if (blockValue(level, x, y).flags1 & BLOCK1_SMOKE) {
				Smoke_Hide(blockValue(level, x, y).smoke, false);
			}
		}
	}

	for (uint32 i = 0; i < roofCount; i++) {
		Roof_AddVisibleBlock(roofBlocks[i].x, roofBlocks[i].y);
	}
}
VC5_SYMPAD_Y(13, 12082); // keeps the later Game.cpp functions' symbol numbers (10-15 all do)

// <LegoRR.exe @00434450>
/// qsort comparison: sorts entries by descending float value at offset 0xc.
sint32 __cdecl LegoRR::Lego_QsortCompareHighPolyEntry(sint32 entryA, sint32 entryB)
{
	if (*(volatile real32*)(entryA + 0xc) < *(volatile real32*)(entryB + 0xc)) {
		return 1;
	}
	if (*(volatile real32*)(entryA + 0xc) > *(volatile real32*)(entryB + 0xc)) {
		return -1;
	}
	return 0;
}

VC5_SYMPAD_Y(128, 907066); VC5_SYMPAD_Y(34, 957066);




// <LegoRR.exe @00434480>
/// Updates the detail (promesh) of a wall or floor block, returns true if the block's texture has a promesh.
bool32 __cdecl LegoRR::Level_Block_UpdateDetailMesh(Lego_Level* level, uint32 bx, uint32 by, real32 scaleZ, real32 brightness)
{
	const Lego_Block* block = &blockValue(level, bx, by);
	if (block->flags1 & (BLOCK1_WALL|BLOCK1_FLOOR)) {
		const uint32 texture = (uint32)block->texture;
		Detail_Mesh* detailMesh = level->promeshGrid[level->textureSetSize.width * (texture & 0xf) + (texture >> 4)];
		if (detailMesh != nullptr) {
			Vector3F vertPoses[4];
			Map3D_GetBlockVertexPositions(level->map, bx, by, vertPoses);
			Detail_PlaceBlockClones(detailMesh, vertPoses, blockValue(level, bx, by).texture, blockValue(level, bx, by).direction, scaleZ, brightness);
			return true;
		}
	}
	return false;
}

VC5_SYMPAD_Y(46, 907089);






// <LegoRR.exe @00434530>
/// Removes all promeshes of the current level from the scene.
void __cdecl LegoRR::Level_RemoveAll_ProMeshes(void)
{
	Lego_Level* level = Lego_GetLevel();
	for (uint32 i = 0; i < (uint32)(level->textureSetSize.height * level->textureSetSize.width); i++) {
		if (level->promeshGrid[i] != nullptr) {
			Detail_RemoveAllClones(level->promeshGrid[i]);
		}
	}
}

// <LegoRR.exe @00434570>
/// Adds drill/destroy damage to a block, returns true once the damage exceeds 1.0.
bool32 __cdecl LegoRR::Level_Block_Damage(uint32 bx, uint32 by, real32 destroyTime, real32 elapsed)
{
	Lego_Level* level = Lego_GetLevel();
	if (0.0f != destroyTime) { // Divide-by-zero guard.
		blockValue(level, bx, by).damage += (elapsed / destroyTime);
		if (blockValue(level, bx, by).damage > 1.0f) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @004345f0>
/// Loads the panel images and sliding positions for the given screen resolution.
void __cdecl LegoRR::Lego_LoadPanels(const Gods98::Config* config, uint32 screenWidth, uint32 screenHeight)
{
	char buff[256];
	std::sprintf(buff, "Panels%ix%i", screenWidth, screenHeight);

	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, buff));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		Panel_Type panelType;
		if (Panel_GetPanelType(prop->itemName, &panelType)) {
			char* stringParts[10];
			std::strcpy(buff, prop->dataString);
			Gods98::Util_Tokenise(buff, stringParts, ",");
			Panel_LoadImage(stringParts[0], panelType, PANEL_FLAG_CLOSED);

			Panel_SetSlidingPositions(panelType, std::atoi(stringParts[1]), std::atoi(stringParts[2]), std::atoi(stringParts[3]), std::atoi(stringParts[4]));
		}
	}
}

// <LegoRR.exe @00434710>
/// Loads all panel buttons for the given screen resolution and creates them for each panel.

// Stock body: buttonCounts[panelType] re-read at every use (no index local), the
// strdup result assigned straight into buttonStrs, panelType reused as the create loop counter.
void __cdecl LegoRR::Lego_LoadPanelButtons(const Gods98::Config* config, uint32 screenWidth, uint32 screenHeight)
{
	uint32 totalButtonCount = 0;
	uint32 buttonCounts[Panel_Type_Count] = { 0 };
	uint32 panelType;
	PanelButton_Type buttonType;
	ToolTip_Type toolTipType;
	uint32 j;
	char* parts[10];

	PanelButton_Type buttonTypes[Panel_Type_Count][PANEL_MAXBUTTONS];
	Area2F buttonAreas[Panel_Type_Count][PANEL_MAXBUTTONS];
	char* imageStrs[3][Panel_Type_Count][PANEL_MAXBUTTONS];
	ToolTip_Type toolTips[Panel_Type_Count][PANEL_MAXBUTTONS];
	char* buttonStrs[Panel_Type_Count * PANEL_MAXBUTTONS];
	char buff[128];

	std::sprintf(buff, "Buttons%ix%i", screenWidth, screenHeight);

	const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, buff));
	if (prop != nullptr) {
		do {
			if (Panel_GetPanelType(prop->itemName, (Panel_Type*)&panelType)) {
				Gods98::Util_Tokenise(buttonStrs[totalButtonCount] = Gods98::Util_StrCpy(prop->dataString), parts, ",");
				if (Panel_GetButtonType((Panel_Type)panelType, parts[0], &buttonType)) {
					buttonTypes[panelType][buttonCounts[panelType]] = buttonType;
					for (j = 0; j < 3; j++) {
						if (::_stricmp("NULL", parts[1 + j]) == 0) imageStrs[j][panelType][buttonCounts[panelType]] = nullptr;
						else imageStrs[j][panelType][buttonCounts[panelType]] = parts[1 + j];
					}
					buttonAreas[panelType][buttonCounts[panelType]].x      = (real32)std::atoi(parts[4]);
					buttonAreas[panelType][buttonCounts[panelType]].y      = (real32)std::atoi(parts[5]);
					buttonAreas[panelType][buttonCounts[panelType]].width  = (real32)std::atoi(parts[6]);
					buttonAreas[panelType][buttonCounts[panelType]].height = (real32)std::atoi(parts[7]);
					if (ToolTip_GetType(parts[8], &toolTipType)) toolTips[panelType][buttonCounts[panelType]] = toolTipType;
					else toolTips[panelType][buttonCounts[panelType]] = ToolTip_Null;
					buttonCounts[panelType]++;
					totalButtonCount++;
				}
			}
			prop = Gods98::Config_GetNextItem(prop);
		} while (prop != nullptr);

		for (panelType = 0; panelType < Panel_Type_Count; panelType++) {
			Panel_CreateButtons((Panel_Type)panelType, buttonCounts[panelType], buttonTypes[panelType], buttonAreas[panelType],
								imageStrs[0][panelType], imageStrs[1][panelType], imageStrs[2][panelType], toolTips[panelType]);
		}
		for (j = 0; j < totalButtonCount; j++) {
			Gods98::Mem_Free(buttonStrs[j]);
		}
	}
}

// <LegoRR.exe @00434a00>
/// Loads the tutorial icon image (Main::TutorialIcon).
void __cdecl LegoRR::Lego_LoadTutorialIcon(const Gods98::Config* config)
{
	/// NOTE: Vanilla uses the allocating Config_GetStringValue here and never frees the string.
	const char* filename = Gods98::Config_GetStringValue(config, Main_ID("TutorialIcon"));
	if (filename != nullptr) {
		legoGlobs.TutorialIcon = Gods98::Image_LoadBMPScaled(filename, 0, 0);
		if (legoGlobs.TutorialIcon != nullptr) {
			Gods98::Image_SetPenZeroTrans(legoGlobs.TutorialIcon);
		}
	}
}

// <LegoRR.exe @00434a50>
/// Loads all sample SFX properties; names starting with '!' are skipped unless noReduceSamples is set.
void __cdecl LegoRR::Lego_LoadSamples(const Gods98::Config* config, bool32 noReduceSamples)
{
	SFX_ID sfxID;
	const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "Samples"));
	if (prop != nullptr) {
		SFX_SetSamplePopulateMode(true);
		do {
			const char* name = prop->itemName;
			uint32 reduced = 0;
			if (*name == '!') {
				name++;
				if (!noReduceSamples) reduced = 1;
			}
			if (!reduced) {
				if (SFX_GetType(name, &sfxID)) {
					SFX_LoadSampleProperty((char*)prop->dataString, sfxID);
				}
			}
			prop = Gods98::Config_GetNextItem(prop);
		} while (prop != nullptr);
		SFX_SetSamplePopulateMode(false);
	}
}

// <LegoRR.exe @00434af0>
/// Loads text messages, with and without images.
void __cdecl LegoRR::Lego_LoadTextMessages(const Gods98::Config* config)
{
	Text_Type textType;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "TextMessages"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (Text_GetTextType(prop->itemName, &textType)) {
			Text_SetMessage(textType, prop->dataString);
		}
	}

	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "TextMessagesWithImages"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (Text_GetTextType(prop->itemName, &textType)) {
			char buffer[512];
			char* stringParts[10];
			std::strcpy(buffer, prop->dataString);
			Gods98::Util_Tokenise(buffer, stringParts, ":");
			Text_SetMessageWithImage(textType, stringParts[0], stringParts[1], stringParts[2]);
		}
	}
}

// <LegoRR.exe @00434c10>
/// Loads info message types: text, image, SFX, and the SLOW / ALWAYSPLAYSFX options.
void __cdecl LegoRR::Lego_LoadInfoMessages(const Gods98::Config* config)
{
	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "InfoMessages"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		Info_Type infoType;
		if (Info_GetInfoType(prop->itemName, &infoType)) {
			char buffer[1024];
			char* stringParts[10];
			std::strcpy(buffer, prop->dataString);
			const uint32 argc = Gods98::Util_Tokenise(buffer, stringParts, ":");

			Info_SetTypeText(infoType, stringParts[0]);
			Info_SetTypeImageFile(infoType, stringParts[1]);

			SFX_ID sfxID;
			if (SFX_GetType(stringParts[2], &sfxID)) {
				Info_SetTypeSFX(infoType, sfxID);
			}

			if (argc > 3) {
				if (::_stricmp(stringParts[3], "SLOW") == 0) {
					Info_SetTypeChangeGameSpeed(infoType, true);
				} else {
					Info_SetTypeChangeGameSpeed(infoType, false);
				}

				if (::_stricmp(stringParts[3], "ALWAYSPLAYSFX") == 0) {
					Info_SetTypeFlag_20000(infoType, true);
				}
				else if (argc > 4 && ::_stricmp(stringParts[4], "ALWAYSPLAYSFX") == 0) {
					Info_SetTypeFlag_20000(infoType, true);
				}
				else {
					Info_SetTypeFlag_20000(infoType, false);
				}
			}
			else {
				Info_SetTypeChangeGameSpeed(infoType, true);
				Info_SetTypeFlag_20000(infoType, false);
			}
		}
	}
}

// <LegoRR.exe @00434da0>
/// Loads tooltip texts and tooltip SFX.
void __cdecl LegoRR::Lego_LoadToolTips(const Gods98::Config* config)
{
	ToolTip_Type toolTipType;
	SFX_ID sfxID;

	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "ToolTips"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (ToolTip_GetType(prop->itemName, &toolTipType)) {
			// The value is used as a format string (as in vanilla).
			ToolTip_SetContent(toolTipType, prop->dataString);
		}
	}

	for (const Gods98::Config* prop = Gods98::Config_FindArray(config, Config_ID(legoGlobs.gameName, "ToolTipsSFXs"));
		 prop != nullptr; prop = Gods98::Config_GetNextItem(prop))
	{
		if (ToolTip_GetType(prop->itemName, &toolTipType) && SFX_GetType(prop->dataString, &sfxID)) {
			ToolTip_SetSFX(toolTipType, sfxID);
		}
	}
}

// <LegoRR.exe @00434e80>
/// Starts placing a building/fence, or queues a unit to be teleported in by the teleporter type it uses.

bool32 __cdecl LegoRR::Lego_TryTeleportObject(LegoObject_Type objType, LegoObject_ID objID)
{
	legoGlobs.flags3 &= ~GAME3_PLACEBUILDING;
	HelpWindow_IfFlag4_AndParam_Clear1_Set2_Else_Clear3(true);

	if (objType == LegoObject_Building || objType == LegoObject_ElectricFence) {
		legoGlobs.flags3 |= GAME3_PLACEBUILDING;
		legoGlobs.placeObjType = objType;
		legoGlobs.placeObjID = objID;

		// Face the building towards the camera.
		Vector3F dir;
		Gods98::Container_GetOrientation(legoGlobs.cameraMain->contCam, nullptr, &dir, nullptr);
		Direction d;
		if (fabs(dir.x) > fabs(dir.y)) {
			d = (dir.x > 0.0f ? DIRECTION_LEFT : DIRECTION_RIGHT);
		}
		else {
			d = (dir.y > 0.0f ? DIRECTION_DOWN : DIRECTION_UP);
		}
		legoGlobs.placeObjDirection = d;
		return true;
	}

	if (Stats_GetStatsFlags2(objType, objID) & STATS2_USESMALLTELEPORTER) {
		return LegoObject_QueueTeleport(legoGlobs.placeDestSmallTeleporter, objType, objID);
	}
	if (Stats_GetStatsFlags2(objType, objID) & STATS2_USEBIGTELEPORTER) {
		return LegoObject_QueueTeleport(legoGlobs.placeDestBigTeleporter, objType, objID);
	}
	if (Stats_GetStatsFlags2(objType, objID) & STATS2_USEWATERTELEPORTER) {
		return LegoObject_QueueTeleport(legoGlobs.placeDestWaterTeleporter, objType, objID);
	}
	if (Stats_GetStatsFlags2(objType, objID) & STATS2_USELEGOMANTELEPORTER) {
		return LegoObject_QueueTeleport(nullptr, objType, objID);
	}
	return false;
}

VC5_SYMPAD_Y(128, 907383); VC5_SYMPAD_Y(128, 957383); VC5_SYMPAD_Y(128, 1007383); VC5_SYMPAD_Y(22, 1057383);

// <LegoRR.exe @00435010>
/// Marks all in-bounds blocks within a circular radius as surveyed.
void __cdecl LegoRR::Level_Block_SurveyRadius(const Point2I* blockPos, sint32 surveyRadius)
{
	// Stock 0x00435010: radius squared hoisted, bounds tested inline in order.
	Lego_Level* level = Lego_GetLevel();
	sint32 r2 = surveyRadius * surveyRadius;
	for (sint32 y = -surveyRadius; y <= surveyRadius; y++) { const sint32 y2 = y * y; // stock squares y once per row
		for (sint32 x = -surveyRadius; x <= surveyRadius; x++) {
			if ((x * x + y2) <= r2) {
				if (blockPos->x + x >= 0 && blockPos->x + x < (sint32)level->width && blockPos->y + y >= 0 && blockPos->y + y < (sint32)level->height) {
					Level_Block_SetSurveyed(blockPos->x + x, blockPos->y + y);
				}
			}
		}
	}
}

// <LegoRR.exe @004350a0>
/// Loads the description text and SFX for each surface type.
void __cdecl LegoRR::Lego_LoadSurfaceTypeDescriptions_sound(const Gods98::Config* config, const char* gameName)
{
	for (uint32 i = 0; i < Lego_SurfaceType_Count; i++) {
		const char* str = Gods98::Config_GetTempStringValue(config, Config_ID(gameName, "SurfaceTypeDescriptions", legoGlobs.surfaceName[i]));
		if (str != nullptr) {
			char buff[1024];
			char* stringParts[10];
			SFX_ID sfxID;
			std::strcpy(buff, str);
			/// NOTE: Vanilla copies the string into a buffer, but then tokenises the original temp string instead.
			Gods98::Util_Tokenise((char*)str, stringParts, ",");
			legoGlobs.langSurface_name[i] = Gods98::Util_RemoveUnderscores(stringParts[0]);

			if (SFX_GetType(stringParts[1], &sfxID)) {
				legoGlobs.langSurface_sound[i] = sfxID;
			} else {
				legoGlobs.langSurface_sound[i] = (SFX_ID)0;
			}
		}
	}
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetSurfaceTypeDescription.
const char* __cdecl LegoRR::noinline(Lego_GetSurfaceTypeDescription)(Lego_SurfaceType surfaceType)
{
	return Lego_GetSurfaceTypeDescription(surfaceType);
}

// <LegoRR.exe: no separate copy>
/// Non-inline export of Lego_GetSurfaceTypeSFX.
LegoRR::SFX_ID __cdecl LegoRR::noinline(Lego_GetSurfaceTypeSFX)(Lego_SurfaceType surfaceType)
{
	return Lego_GetSurfaceTypeSFX(surfaceType);
}

// <LegoRR.exe @004351a0>
/// Sets the pointer for the hovered wall surface type (if no timed pointer is active).
void __cdecl LegoRR::Level_SetPointer_FromSurfaceType(Lego_SurfaceType surfaceType)
{
	if (surfaceType == Lego_SurfaceType_Immovable) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_Immovable);
		return;
	}
	if (surfaceType == Lego_SurfaceType_Hard) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_Hard);
		return;
	}
	if (surfaceType == Lego_SurfaceType_Medium) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_Medium);
		return;
	}
	if (surfaceType == Lego_SurfaceType_Loose) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_Loose);
		return;
	}
	if (surfaceType == Lego_SurfaceType_Soil) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_Soil);
		return;
	}
	if (surfaceType == Lego_SurfaceType_OreSeam) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_OreSeam);
		return;
	}
	if (surfaceType == Lego_SurfaceType_CrystalSeam) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_CrystalSeam);
		return;
	}
	if (surfaceType == Lego_SurfaceType_RechargeSeam) {
		Pointer_SetCurrent_IfTimerFinished(Pointer_SurfaceType_RechargeSeam);
	}
}

// <LegoRR.exe: address not established>
// 256 pad symbols: Level_GenerateLandSlideNearBlock's code depends on the counter phase (needed after the Lego_HandleRadarInput body)
VC5_SYMPAD_Y(128, 907480); VC5_SYMPAD_Y(128, 957480); VC5_SYMPAD_Y(128, 1007480); VC5_SYMPAD_Y(87, 1057480);



void __cdecl LegoRR::Level_GenerateLandSlideNearBlock(const Point2I* blockPos, sint32 radius, bool32 once)
{

	// Stock body: the try limit is re-evaluated in the loop condition (no maxTries local),
	// X is rolled before Y, and the counter lives on the stack.
	uint32 diameter = radius * 2;
	bool32 blocksTried[10][10];
	uint32 i, rngX, rngY;
	Point2I blockOffPos;

	std::memset(blocksTried, 0, sizeof(blocksTried));
	for (i = 0; i < (once ? diameter * diameter : (diameter * diameter) / 4); i++) {
		rngX = (uint32)Gods98::Maths_Rand() % diameter;
		rngY = (uint32)Gods98::Maths_Rand() % diameter;
		blockOffPos.x = rngX + blockPos->x - radius;
		blockOffPos.y = blockPos->y + rngY - radius;
		if (!blocksTried[rngX][rngY]) {
			if (Fallin_TryGenerateLandSlide(&blockOffPos, true)) {
				if (once) return;
			}
			blocksTried[rngX][rngY] = true;
		}
	}

}

// <LegoRR.exe @00435300>
/// Draws the bobbing tutorial icon over tutorial blocks and flashes their wall highlights.
void __cdecl LegoRR::Level_UpdateTutorialBlockFlashing(Lego_Level* level, Gods98::Viewport* viewMain, real32 elapsedGame, real32 elapsedAbs)
{

	// The sine stays double until after the timer update: narrowing it there gives stock's late bobbing store.
	const real64 sinVal = std::sin(gamectrlGlobs.timerTutorialBlockFlash);
	gamectrlGlobs.timerTutorialBlockFlash -= ((elapsedAbs * 25.0f) * -0.013333334f); // inner parens stop VC5 folding the two constants
	const real32 bobbing = sinVal; // implicit narrowing: an explicit (real32) cast renumbers later $T literals

	if (NERPFunc__GetTutorialFlags(nullptr) == TUTORIAL_FLAG_NONE) {
		return;
	}

	for (uint32 by = 0; by < level->map->blockHeight; by++) {
		for (uint32 bx = 0; bx < level->map->blockWidth; bx++) {
			if (Level_Block_IsMeshHidden(bx, by))
				continue;

			Lego_Block* block = &blockValue(level, bx, by);
			if (block->blockpointer != 0) {
				Vector3F wPos;
				Point2F screenPos;
				Map3D_BlockToWorldPos(level->map, bx, by, &wPos.x, &wPos.y);
				wPos.z = Map3D_GetWorldZ(level->map, wPos.x, wPos.y);
				Gods98::Viewport_WorldToScreen(viewMain, &screenPos, &wPos);

				screenPos.x -= (real32)(Gods98::Image_GetWidth(legoGlobs.TutorialIcon) / 2);
				screenPos.y -= ((real32)(bobbing * 20.0f) + Gods98::Image_GetHeight(legoGlobs.TutorialIcon) * 2); // cast gives stock's fld/fmul/fiadd order
				Gods98::Image_DisplayScaled(legoGlobs.TutorialIcon, nullptr, &screenPos, nullptr);

				if (interfaceGlobs.flashingState) {
					Map3D_SetBlockHighlight(Lego_GetLevel()->map, bx, by, WALLHIGHLIGHT_TUTORIAL);
					blockValue(level, bx, by).tutoHighlightState = true;
				}
				else {
					Map3D_ClearBlockHighlight(Lego_GetLevel()->map, bx, by);
					blockValue(level, bx, by).tutoHighlightState = true; // stock stores in each branch
				}
			}
			else if (block->tutoHighlightState == true) {
				block->tutoHighlightState = false;
				if (!(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOBLOCKACTION) &&
					blockValue(level, bx, by).clickCount != 0 && interfaceGlobs.currMenuType == Interface_Menu_Main)
				{
					Map3D_SetBlockHighlight(Lego_GetLevel()->map, bx, by, WALLHIGHLIGHT_SELECTED);
				}
				else {
					Map3D_ClearBlockHighlight(Lego_GetLevel()->map, bx, by);
				}
			}
			else if (block->tutoHighlightState == false) {
				if (Map3D_GetBlockHighlight(Lego_GetLevel()->map, bx, by) == WALLHIGHLIGHT_TUTORIAL) {
					Map3D_ClearBlockHighlight(Lego_GetLevel()->map, bx, by);
				}
			}
		}
	}

}

// <LegoRR.exe @00435550>
/// Returns true when the left mouse button was just released, and records the current state.
bool32 __cdecl LegoRR::Lego_UpdateGameCtrlLeftButtonLast(void)
{
	bool32 result;
	if (!Gods98::mslb() && gamectrlGlobs.mslb_Last_1) {
		result = true;
	}
	else {
		result = false;
	}
	gamectrlGlobs.mslb_Last_1 = Gods98::mslb();
	return result;
}

// <LegoRR.exe @00435580>
/// Draws the dialog contrast overlay fullscreen, if one is loaded.
bool32 __cdecl LegoRR::Lego_DrawDialogContrastOverlay(void)
{
	const Point2F destPos = { 0.0f, 0.0f };
	if (legoGlobs.DialogContrastOverlay == nullptr) {
		return false;
	}
	Gods98::Image_DisplayScaled(legoGlobs.DialogContrastOverlay, nullptr, &destPos, nullptr);
	return true;
}

namespace LegoRR {
static __inline real32 Lego_Confirm_WindowX(Gods98::TextWindow* window) { return window->windowSize.x; }
static __inline real32 Lego_Confirm_WindowY(Gods98::TextWindow* window) { return window->windowSize.y; }
}

// <LegoRR.exe @004355c0>
/// Draws a confirmation dialog, returns 1 when OK is clicked, 0 when Cancel is clicked, otherwise -1.
sint32 __cdecl LegoRR::Lego_DrawConfirmDialog(const char* titleText, const char* message, const char* okText, const char* cancelText)
{

	// Stock body: OK and Cancel are two written-out blocks (no button arrays or loop), each
	// building its text rectangle and testing the mouse against it.
	sint32 result = -1;
	Point2F dialogPos;
	uint32 textWidth, textHeight;

	if (legoGlobs.DialogImage == nullptr || legoGlobs.DialogTextWndTitle == nullptr || legoGlobs.DialogTextWndMessage == nullptr) {
		return -1;
	}

	Lego_DrawDialogContrastOverlay();

	dialogPos.x = (real32)(Gods98::appWidth() / 2) - (real32)(legoGlobs.DialogImage->width >> 1);
	dialogPos.y = (real32)(Gods98::appHeight() / 2) - (real32)(legoGlobs.DialogImage->height >> 1);
	Gods98::Image_DisplayScaled(legoGlobs.DialogImage, nullptr, &dialogPos, nullptr);

	Gods98::TextWindow_Clear(legoGlobs.DialogTextWndTitle);
	Gods98::TextWindow_Clear(legoGlobs.DialogTextWndMessage);
	Gods98::TextWindow_Clear(legoGlobs.DialogTextWndOK);
	Gods98::TextWindow_Clear(legoGlobs.DialogTextWndCancel);

	if (okText != nullptr) {
		Area2F rect = { 0.0f };
		textWidth = Gods98::noinline(Font_GetStringWidth)(legoGlobs.fontBriefingLo, okText);
		textHeight = Gods98::Font_GetHeight(legoGlobs.fontBriefingLo);
		rect.x = Lego_Confirm_WindowX(legoGlobs.DialogTextWndOK);
		rect.x -= legoGlobs.DialogTextWndOK->windowSize.width * -0.5f;
		rect.x -= (real32)(textWidth >> 1);
		rect.y = Lego_Confirm_WindowY(legoGlobs.DialogTextWndOK);
		rect.width = (real32)textWidth;
		rect.height = (real32)textHeight;
		if ((real32)Gods98::msx() > rect.x && (real32)Gods98::msx() < rect.x + rect.width &&
			(real32)Gods98::msy() > rect.y && (real32)Gods98::msy() < rect.y + rect.height)
		{
			legoGlobs.DialogTextWndOK->font = legoGlobs.fontBriefingHi;
			Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndOK, okText);
			if (Lego_UpdateGameCtrlLeftButtonLast()) result = 1;
		}
		else {
			legoGlobs.DialogTextWndOK->font = legoGlobs.fontBriefingLo;
			Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndOK, okText);
		}
	}
	if (cancelText != nullptr) {
		Area2F rect = { 0.0f };
		textWidth = Gods98::noinline(Font_GetStringWidth)(legoGlobs.fontBriefingLo, cancelText);
		textHeight = Gods98::Font_GetHeight(legoGlobs.fontBriefingLo);
		rect.x = Lego_Confirm_WindowX(legoGlobs.DialogTextWndCancel);
		rect.x -= legoGlobs.DialogTextWndCancel->windowSize.width * -0.5f;
		rect.x -= (real32)(textWidth >> 1);
		rect.y = Lego_Confirm_WindowY(legoGlobs.DialogTextWndCancel);
		rect.width = (real32)textWidth;
		rect.height = (real32)textHeight;
		if ((real32)Gods98::msx() > rect.x && (real32)Gods98::msx() < rect.x + rect.width &&
			(real32)Gods98::msy() > rect.y && (real32)Gods98::msy() < rect.y + rect.height)
		{
			legoGlobs.DialogTextWndCancel->font = legoGlobs.fontBriefingHi;
			Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndCancel, cancelText);
			if (Lego_UpdateGameCtrlLeftButtonLast()) result = 0;
		}
		else {
			legoGlobs.DialogTextWndCancel->font = legoGlobs.fontBriefingLo;
			Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndCancel, cancelText);
		}
	}

	Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndTitle, titleText);
	Gods98::TextWindow_PrintF(legoGlobs.DialogTextWndMessage, message);
	Gods98::TextWindow_Update(legoGlobs.DialogTextWndTitle,   0, 1.0f, nullptr);
	Gods98::TextWindow_Update(legoGlobs.DialogTextWndMessage, 0, 1.0f, nullptr);
	Gods98::TextWindow_Update(legoGlobs.DialogTextWndOK,      0, 1.0f, nullptr);
	Gods98::TextWindow_Update(legoGlobs.DialogTextWndCancel,  0, 1.0f, nullptr);
	return result;

}

// <LegoRR.exe @00435940>

bool32 __cdecl LegoRR::Lego_EndLevel(void)
{
	noinline(Lego_GetLevel)();
	const bool32 isMissionLevelSel = Front_IsMissionSelected();
	const bool32 isTutorialLevelSel = Front_IsTutorialSelected();

	Gods98::Sound3D_StopAllSounds();

	if (Front_IsFrontEndEnabled()) {
		Reward_CreateLevel();
		Reward_Prepare();
		Reward_Show();
		Reward_FreeLevel();
	}
	Lego_SetViewMode(ViewMode_Top, nullptr, 0);

	Gods98::TextWindow_Clear(legoGlobs.textOnlyWindow);

	const char* nextLevelID = Level_Free();

	if (Front_IsFrontEndEnabled()) {
		if (isMissionLevelSel) {
			Front_RunScreenMenuType(Menu_Screen_Missions);
			if (Front_IsTriggerAppQuit()) {
				return false;
			}
			nextLevelID = Front_GetSelectedLevel();
		}
		else if (isTutorialLevelSel) {
			Front_RunScreenMenuType(Menu_Screen_Training);
			if (Front_IsTriggerAppQuit()) {
				return false;
			}
			nextLevelID = Front_GetSelectedLevel();
		}
	}

	Front_LoadOptionParameters(true, false);
	if (nextLevelID == nullptr) {
		return false;
	}

	if (!Lego_LoadLevel((char*)nextLevelID)) {
		return false;
	}

	Gods98::Mem_Free((void*)nextLevelID);

	return true;
}

// <LegoRR.exe @00435a20>
/// Cancels the current user action and hides the building placement grid.
void __cdecl LegoRR::Lego_StopUserAction(void)
{
	legoGlobs.flags3 &= ~GAME3_LEGOMANGOTO;
	legoGlobs.flags3 &= ~GAME3_VEHICLEGOTO;
	legoGlobs.flags3 &= ~GAME3_PICKUPOBJECT;
	legoGlobs.flags3 &= ~GAME3_LOADVEHICLE;
	legoGlobs.flags3 &= ~GAME3_LEGOMANDIG;
	legoGlobs.flags3 &= ~GAME3_VEHICLEDIG;
	legoGlobs.flags3 &= ~GAME3_PLACEBUILDING;
	legoGlobs.flags3 &= ~GAME3_ENCYCLOPEDIA;
	SelectPlace_Hide(legoGlobs.selectPlace, true);
}

// <LegoRR.exe @00435a50>
/// While the level is ending, flags the level as exiting once all units have teleported up.
void __cdecl LegoRR::Lego_CheckAllUnitsTeleportedUp(void)
{
	if (legoGlobs.flags1 & GAME1_LEVELENDING) {
		if (Teleporter_ServiceAll(OBJECT_TYPE_FLAGS_TELEPORTED)) {
			legoGlobs.flags2 |= GAME2_LEVELEXITING;
		}
	}
}

// <LegoRR.exe @00435a80>
/// Sets the attack defer flag.
void __cdecl LegoRR::Lego_SetAttackDefer(bool32 defer)
{
	if (defer) legoGlobs.flags2 |= GAME2_ATTACKDEFER;
	else       legoGlobs.flags2 &= ~GAME2_ATTACKDEFER;
}

// <LegoRR.exe @00435aa0>
/// Turns call to arms on or off, playing the siren when turned on (limited by a 250 tick cooldown).
void __cdecl LegoRR::Lego_SetCallToArmsOn(bool32 callToArms)
{
	if (callToArms) {
		legoGlobs.flags2 |= GAME2_CALLTOARMS;
		if (legoGlobs.timerGame_e3c <= 0.0f) {
			SFX_Random_PlaySoundNormal(SFX_Siren, false);
			legoGlobs.timerGame_e3c = 250.0f;
		}
		Panel_Button_SetToggled(Panel_TopPanel, PanelButton_TopPanel_CallToArms, true);
	}
	else {
		legoGlobs.flags2 &= ~GAME2_CALLTOARMS;
		legoGlobs.timerGame_e3c = 0.0f;
		Panel_Button_SetToggled(Panel_TopPanel, PanelButton_TopPanel_CallToArms, false);
	}
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004de210>
__declspec(selectany) char unused_004de210[512] = { 0 };
// <LegoRR.exe @004de590>
__declspec(selectany) char unused_004de590[512] = { 0 };
}
