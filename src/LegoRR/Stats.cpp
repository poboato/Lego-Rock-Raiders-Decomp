// Stats.cpp : 
//

#include "../Gods98/Errors.h"
#include "../Gods98/ListSet.hpp"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"

#include "Lego.h"
#include "SFX.h"
#include "Construction.h"
#include "LegoObject.h"
#include "Stats.h"

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct ObjectStats_Modified : public LegoRR::ObjectStats
{
	sint32 refCount;
	LegoRR::ObjectStats* origStats;
	ObjectStats_Modified* nextFree;
};

typedef ListSet::Collection<ObjectStats_Modified, 32> ObjectStats_ModifiedListSet;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// All identical, with field_0x0 being assigned to 0x30, and all other fields zero.
// Used by: UpgradePart
// <LegoRR.exe @004a97a0>
ObjectStats c_ObjectStats_Upgrade = { "0" };
// Used by: Dynamite
// <LegoRR.exe @004a98f0>
ObjectStats c_ObjectStats_Dynamite = { "0" };
// Used by: Barrier
// <LegoRR.exe @004a9a40>
ObjectStats c_ObjectStats_Barrier = { "0" };
// Used by: SpiderWeb, OohScary, ElectricFenceStud, Pusher, Freezer, IceCube, LaserShot
// <LegoRR.exe @004a9b90>
ObjectStats c_ObjectStats_Other = { "0" };
// <LegoRR.exe @00502bd8>
__declspec(selectany) Stats_Globs statsGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

using namespace Gods98;

#define Stats_ID(name) Config_ID(gameName, "Stats", Gods98::Config_GetItemName(prop), name)


// <LegoRR.exe @004667e0>
bool32 __cdecl LegoRR::Stats_Initialise(const Gods98::Config* config, const char* gameName)
{
	const Gods98::Config* prop;
	char* drillTimeStrings[Lego_SurfaceType_Count] = { 0 };
	const char* arrayID;
	const char* tempStr;
	char* str;
	char* argv[32];
	LegoObject_Type type;
	LegoObject_ID id;
	uint32 levels;
	uint32 lvl;
	uint32 i;
	StatsFlags1 flags1;
	StatsFlags2 flags2;
	StatsFlags3 flags3;
	sint32 buildingBase;
	sint32 costCrystal;
	sint32 costOre;
	sint32 costRefinedOre;
	real32 trackDist;
	real32 alertRadius;
	real32 collHeight;
	real32 healthDecayRate;
	real32 energyDecayRate;
	real32 pickSphere;
	SFX_ID drillSound;
	SFX_ID drillFadeSound;
	SFX_ID engineSound;
	real32 restPercent;
	real32 carryMinHealth;
	real32 stampRadius;
	real32 attackRadius;
	sint32 waterEntrances;
	real32 rubbleCoef;
	real32 pathCoef;
	real32 oxygenCoef;
	sint32 capacity;
	real32 collRadius;
	Size2F collBox;
	real32 flocks_Turn;
	real32 flocks_Speed;
	real32 flocks_Tightness;
	real32 flocks_GoalUpdate;
	real32 flocks_Height;
	real32 flocks_Randomness;
	uint32 flocks_Size;
	real32 flocks_AttackTime;
	real32 awarenessRange;
	real32 painThreshold;
	real32 freezerTime;
	real32 freezerDamage;
	real32 pusherDist;
	real32 pusherDamage;
	real32 laserDamage;
	real32 wakeRadius;
	real32 randomMoveTime;

	arrayID = Gods98::Config_BuildStringID(gameName, "Stats", 0);
	for (prop = Gods98::Config_FindArray(config, arrayID); prop != 0; prop = Gods98::Config_GetNextItem(prop)) {

		flags3 = StatsFlags3::STATS3_NONE;
		flags2 = StatsFlags2::STATS2_NONE;
		flags1 = StatsFlags1::STATS1_NONE;
		levels = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Levels", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Levels", 0)) : "");

		if (!Lego_GetObjectByName(Gods98::Config_GetItemName(prop), &type, &id, 0))
			continue;

		if (statsGlobs.objectStats[type] == 0) {
			uint32 count = Lego_GetObjectTypeIDCount(type);
			statsGlobs.objectStats[type] = (ObjectStats**)Gods98::Mem_Alloc(count * sizeof(ObjectStats*));
			std::memset(statsGlobs.objectStats[type], 0, count * sizeof(ObjectStats*));
		}

		statsGlobs.objectLevels[type][id] = levels;
		statsGlobs.objectStats[type][id] = (ObjectStats*)Gods98::Mem_Alloc(levels * sizeof(ObjectStats));
		std::memset(statsGlobs.objectStats[type][id], 0, levels * sizeof(ObjectStats));

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RouteSpeed", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].RouteSpeed = (real32)std::atof(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		drillTimeStrings[Lego_SurfaceType_Soil] = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SoilDrillTime", 0));
		drillTimeStrings[Lego_SurfaceType_Loose] = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "LooseDrillTime", 0));
		drillTimeStrings[Lego_SurfaceType_Medium] = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "MedDrillTime", 0));
		drillTimeStrings[Lego_SurfaceType_Hard] = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "HardDrillTime", 0));
		drillTimeStrings[Lego_SurfaceType_OreSeam] = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SeamDrillTime", 0));
		// SeamDrillTime applies to both OreSeam and CrystalSeam.
		if (drillTimeStrings[Lego_SurfaceType_OreSeam])
			drillTimeStrings[Lego_SurfaceType_CrystalSeam] = Gods98::Util_StrCpy(drillTimeStrings[Lego_SurfaceType_OreSeam]);
		else
			drillTimeStrings[Lego_SurfaceType_CrystalSeam] = 0;

		for (i = 0; i < Lego_SurfaceType_Count; i++) {
			if (drillTimeStrings[i]) {
				Gods98::Util_Tokenise(drillTimeStrings[i], argv, ":");
				for (lvl = 0; lvl < levels; lvl++) {
					statsGlobs.objectStats[type][id][lvl].DrillTimes[i] = (real32)std::atof(argv[lvl]) * STANDARD_FRAMERATE;
				}
				Gods98::Mem_Free(drillTimeStrings[i]);
			}
		}

		if ((tempStr = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "BuildingBase", 0))))
			buildingBase = Construction_GetBuildingBase(tempStr);
		else
			buildingBase = -1;

		costCrystal = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostCrystal", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostCrystal", 0)) : "");
		costOre = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostOre", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostOre", 0)) : "");
		costRefinedOre = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostRefinedOre", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CostRefinedOre", 0)) : "");
		trackDist = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrackDist", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrackDist", 0)) : "");
		alertRadius = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AlertRadius", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AlertRadius", 0)) : "");
		collHeight = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CollHeight", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CollHeight", 0)) : "");
		healthDecayRate = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "HealthDecayRate", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "HealthDecayRate", 0)) : "");
		energyDecayRate = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "EnergyDecayRate", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "EnergyDecayRate", 0)) : "");
		pickSphere = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PickSphere", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PickSphere", 0)) : "");

		if (!SFX_GetType(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DrillSound", 0)), &drillSound))
			drillSound = SFX_ID::SFX_Drill;
		if (!SFX_GetType(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DrillFadeSound", 0)), &drillFadeSound))
			drillFadeSound = SFX_ID::SFX_DrillFade;
		if (!SFX_GetType(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "EngineSound", 0)), &engineSound))
			engineSound = SFX_ID::SFX_NULL;

		restPercent = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RestPercent", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RestPercent", 0)) : "");
		carryMinHealth = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CarryMinHealth", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CarryMinHealth", 0)) : "");
		stampRadius = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "StampRadius", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "StampRadius", 0)) : "");
		attackRadius = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AttackRadius", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AttackRadius", 0)) : "");
		waterEntrances = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "WaterEntrances", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "WaterEntrances", 0)) : "");
		rubbleCoef = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RubbleCoef", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RubbleCoef", 0)) : "");
		pathCoef = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PathCoef", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PathCoef", 0)) : "");
		oxygenCoef = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "OxygenCoef", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "OxygenCoef", 0)) : "");
		capacity = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Capacity", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Capacity", 0)) : "");

		if (0.0f == rubbleCoef) rubbleCoef = 1.0f;
		if (0.0f == pathCoef) pathCoef   = 1.0f;

		if (0.0f == (collRadius = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CollRadius", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CollRadius", 0)) : ""))) {
			if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CollBox", 0))) {
				Gods98::Util_Tokenise(str, argv, ",");
				collBox.width  = (real32)std::atof(argv[0]);
				collBox.height = (real32)std::atof(argv[1]);
				collRadius = ((collBox.width > collBox.height) ? collBox.width : collBox.height) * 0.5f;
				flags1 |= StatsFlags1::STATS1_COLLBOX;
				// No Mem_Free(str) in the original (leak).
			}
		}
		else {
			flags1 |= StatsFlags1::STATS1_COLLRADIUS;
		}

		for (lvl = 0; lvl < levels; lvl++) {
			statsGlobs.objectStats[type][id][lvl].CollRadius = collRadius;
			statsGlobs.objectStats[type][id][lvl].AlertRadius = alertRadius;
			statsGlobs.objectStats[type][id][lvl].CollBox = collBox;

			statsGlobs.objectStats[type][id][lvl].PickSphere = pickSphere;
			statsGlobs.objectStats[type][id][lvl].TrackDist = trackDist;
			statsGlobs.objectStats[type][id][lvl].CollHeight = collHeight;

			statsGlobs.objectStats[type][id][lvl].HealthDecayRate = healthDecayRate;
			statsGlobs.objectStats[type][id][lvl].EnergyDecayRate = energyDecayRate;

			statsGlobs.objectStats[type][id][lvl].BuildingBase = buildingBase;

			statsGlobs.objectStats[type][id][lvl].DrillSound = drillSound;
			statsGlobs.objectStats[type][id][lvl].DrillFadeSound = drillFadeSound;
			statsGlobs.objectStats[type][id][lvl].EngineSound = engineSound;

			statsGlobs.objectStats[type][id][lvl].RestPercent = restPercent;
			statsGlobs.objectStats[type][id][lvl].CarryMinHealth = carryMinHealth;
			statsGlobs.objectStats[type][id][lvl].StampRadius = stampRadius;
			statsGlobs.objectStats[type][id][lvl].AttackRadius = attackRadius;

			statsGlobs.objectStats[type][id][lvl].WaterEntrances = waterEntrances;
			statsGlobs.objectStats[type][id][lvl].RubbleCoef = rubbleCoef;
			statsGlobs.objectStats[type][id][lvl].PathCoef = pathCoef;
			statsGlobs.objectStats[type][id][lvl].OxygenCoef = oxygenCoef;

			statsGlobs.objectStats[type][id][lvl].Capacity = capacity;
			statsGlobs.objectStats[type][id][lvl].CostCrystal = costCrystal;
			statsGlobs.objectStats[type][id][lvl].CostOre = costOre;
			statsGlobs.objectStats[type][id][lvl].CostRefinedOre = costRefinedOre;
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SingleWidthDig", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags1 |= StatsFlags1::STATS1_SINGLEWIDTHDIG;
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RepairValue", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].RepairValue = (real32)std::atof(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SurveyRadius", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].SurveyRadius = std::atoi(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "MaxCarry", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].MaxCarry = std::atoi(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CarryStart", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].CarryStart = std::atoi(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CrystalDrain", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].CrystalDrain = std::atoi(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "NumOfToolsCanCarry", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].NumOfToolsCanCarry = std::atoi(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UpgradeTime", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].UpgradeTime = (real32)std::atof(argv[lvl]) * STANDARD_FRAMERATE;
			}
			Gods98::Mem_Free(str);
		}

		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "FunctionCoef", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				statsGlobs.objectStats[type][id][lvl].FunctionCoef = (real32)std::atof(argv[lvl]);
			}
			Gods98::Mem_Free(str);
		}

		// [Carry][Scan][Speed][Drill], levels are fed into objectStats from RIGHT to LEFT
		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UpgradeCostOre", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < 4; lvl++) {
				statsGlobs.objectStats[type][id][lvl].UpgradeCostOre = std::atoi(argv[3 - lvl]);
			}
			Gods98::Mem_Free(str);
		}

		// [Carry][Scan][Speed][Drill], levels are fed into objectStats from RIGHT to LEFT
		if (char* str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UpgradeCostStuds", 0))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < 4; lvl++) {
				statsGlobs.objectStats[type][id][lvl].UpgradeCostStuds = std::atoi(argv[3 - lvl]);
			}
			Gods98::Mem_Free(str);
		}

		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ProcessOre", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_PROCESSORE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ProcessCrystal", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_PROCESSCRYSTAL;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "StoreObjects", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_STOREOBJECTS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ManTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_MANTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SmallTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_SMALLTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "BigTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_BIGTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "WaterTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_WATERTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SnaxULike", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_SNAXULIKE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ToolStore", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_TOOLSTORE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CauseSlip", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CAUSESLIP;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RandomMove", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_RANDOMMOVE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanScare", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CANSCARE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanScareScorpion", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CANSCARESCORPION;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RandomEnterWall", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_RANDOMENTERWALL;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ScaredByPlayer", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_SCAREDBYPLAYER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "GrabMinifigure", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_GRABMINIFIGURE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanBeDriven", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CANBEDRIVEN;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanSteal", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CANSTEAL;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanClearRubble", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CANCLEARRUBBLE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RouteAvoidance", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_ROUTEAVOIDANCE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "BumpDamage", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_BUMPDAMAGE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Debug", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS_DEBUG;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Smooth", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS_SMOOTH;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CrossWater", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CROSSWATER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CrossLand", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_CROSSLAND;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_OnGround", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS_ONGROUND;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_QuickDestroy", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS_QUICKDESTROY;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_AnimateByPitch", 0)) == BoolTri::BOOL3_TRUE)
			flags1 |= StatsFlags1::STATS1_FLOCKS_ANIMATEBYPITCH;

		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ScaredByBigBangs", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_SCAREDBYBIGBANGS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UpgradeBuilding", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_UPGRADEBUILDING;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanBeShotAt", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANBESHOTAT;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UseBigTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_USEBIGTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UseSmallTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_USESMALLTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UseWaterTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_USEWATERTELEPORTER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UseLegoManTeleporter", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_USELEGOMANTELEPORTER;

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainPilot", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINPILOT;
			}
			Gods98::Mem_Free(str);
		}

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainSailor", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINSAILOR;
			}
			Gods98::Mem_Free(str);
		}

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainDriver", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINDRIVER;
			}
			Gods98::Mem_Free(str);
		}

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainDynamite", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINDYNAMITE;
			}
			Gods98::Mem_Free(str);
		}

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainRepair", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINREPAIR;
			}
			Gods98::Mem_Free(str);
		}

		if ((str = Gods98::Config_GetStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TrainScanner", 0)))) {
			Gods98::Util_Tokenise(str, argv, ":");
			for (lvl = 0; lvl < levels; lvl++) {
				if (Gods98::Util_GetBoolFromString(argv[lvl]) == BoolTri::BOOL3_TRUE)
					statsGlobs.objectStats[type][id][lvl].flags2 |= StatsFlags2::STATS2_TRAINSCANNER;
			}
			Gods98::Mem_Free(str);
		}

		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Tracker", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_TRACKER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PowerBuilding", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_POWERBUILDING;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SelfPowered", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_SELFPOWERED;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AttackPaths", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_ATTACKPATHS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "SplitOnZeroHealth", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_SPLITONZEROHEALTH;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanBeHitByFence", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANBEHITBYFENCE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanDoubleSelect", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANDOUBLESELECT;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DrainPower", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_DRAINPOWER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "UseHoles", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_USEHOLES;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CrossLava", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CROSSLAVA;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DamageCausesCallToArms", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_DAMAGECAUSESCALLTOARMS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanFreeze", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANFREEZE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanLaser", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANLASER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanPush", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_CANPUSH;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DontShowDamage", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_DONTSHOWDAMAGE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RemoveReinforcement", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_REMOVEREINFORCEMENT;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "DontShowOnRadar", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_DONTSHOWONRADAR;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "InvisibleDriver", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_INVISIBLEDRIVER;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Unselectable", 0)) == BoolTri::BOOL3_TRUE)
			flags2 |= StatsFlags2::STATS2_UNSELECTABLE;

		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CarryVehicles", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_CARRYVEHICLES;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "VehicleCanBeCarried", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_VEHICLECANBECARRIED;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "CanStrafe", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_CANSTRAFE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ClassAsLarge", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_CLASSASLARGE;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "GetOutAtLand", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_GETOUTATLAND;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "GetInAtLand", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_GETINATLAND;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "TakeCarryingDrivers", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_TAKECARRYINGDRIVERS;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "ShowHealthBar", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_SHOWHEALTHBAR;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "NeedsPilot", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_NEEDSPILOT;
		if (Gods98::Config_GetBoolValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "EnterToolStore", 0)) == BoolTri::BOOL3_TRUE)
			flags3 |= StatsFlags3::STATS3_ENTERTOOLSTORE;

		flocks_Turn = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Turn", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Turn", 0)) : "");
		if (flocks_Turn == 0.0f) flocks_Turn = 0.06f;

		flocks_Speed = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Speed", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Speed", 0)) : "");
		if (flocks_Speed == 0.0f) flocks_Speed = 2.0f;

		flocks_Tightness = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Tightness", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Tightness", 0)) : "");
		if (flocks_Tightness == 0.0f) flocks_Tightness = 2.0f;

		flocks_GoalUpdate = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_GoalUpdate", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_GoalUpdate", 0)) : "");
		if (flocks_GoalUpdate == 0.0f) flocks_GoalUpdate = 2.0f;

		flocks_Height = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Height", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Height", 0)) : "");
		if (flocks_Height == 0.0f) flocks_Height = 30.0f;

		flocks_Randomness = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Randomness", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Randomness", 0)) : "");
		if (flocks_Randomness == 0.0f) flocks_Randomness = 2.0f;

		flocks_Size = std::atoi(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Size", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_Size", 0)) : "");
		if (flocks_Size == 0.0f) flocks_Size = 5; // unsigned compared as float in the original (fild qword)

		flocks_AttackTime = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_AttackTime", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "Flocks_AttackTime", 0)) : "");
		if (flocks_AttackTime == 0.0f) flocks_AttackTime = 300.0f;

		awarenessRange = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AwarenessRange", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "AwarenessRange", 0)) : "");
		if (awarenessRange == 0.0f) awarenessRange = 0.0f;

		painThreshold = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PainThreshold", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PainThreshold", 0)) : "");
		if (painThreshold == 0.0f) painThreshold = 0.0f;

		freezerTime = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "FreezerTime", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "FreezerTime", 0)) : "");
		if (freezerTime == 0.0f) freezerTime = 0.0f;

		freezerDamage = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "FreezerDamage", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "FreezerDamage", 0)) : "");
		if (freezerDamage == 0.0f) freezerDamage = 0.0f;

		pusherDist = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PusherDist", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PusherDist", 0)) : "");
		if (pusherDist == 0.0f) pusherDist = 0.0f;

		pusherDamage = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PusherDamage", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "PusherDamage", 0)) : "");
		if (pusherDamage == 0.0f) pusherDamage = 0.0f;

		laserDamage = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "LaserDamage", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "LaserDamage", 0)) : "");
		if (laserDamage == 0.0f) laserDamage = 0.0f;

		wakeRadius = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "WakeRadius", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "WakeRadius", 0)) : "");
		if (wakeRadius == 0.0f) wakeRadius = 20.0f;

		if ((randomMoveTime = (real32)std::atof(Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RandomMoveTime", 0)) ? Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Stats", Gods98::Config_GetItemName(prop), "RandomMoveTime", 0)) : "")) == 0.0f) randomMoveTime = 200.0f;

		for (lvl = 0; lvl < levels; lvl++) {
			statsGlobs.objectStats[type][id][lvl].flags1 |= flags1;
			statsGlobs.objectStats[type][id][lvl].flags2 |= flags2;
			statsGlobs.objectStats[type][id][lvl].flags3 |= flags3;

			statsGlobs.objectStats[type][id][lvl].RandomMoveTime = randomMoveTime;
			statsGlobs.objectStats[type][id][lvl].Flocks_Turn = flocks_Turn;
			statsGlobs.objectStats[type][id][lvl].Flocks_Speed = flocks_Speed;
			statsGlobs.objectStats[type][id][lvl].Flocks_Tightness = flocks_Tightness;
			statsGlobs.objectStats[type][id][lvl].Flocks_GoalUpdate = flocks_GoalUpdate;
			statsGlobs.objectStats[type][id][lvl].Flocks_Height = flocks_Height;
			statsGlobs.objectStats[type][id][lvl].Flocks_Randomness = flocks_Randomness;
			statsGlobs.objectStats[type][id][lvl].Flocks_Size = flocks_Size;
			statsGlobs.objectStats[type][id][lvl].Flocks_AttackTime = flocks_AttackTime;
			statsGlobs.objectStats[type][id][lvl].AwarenessRange = awarenessRange;

			statsGlobs.objectStats[type][id][lvl].PainThreshold = painThreshold;
			statsGlobs.objectStats[type][id][lvl].PusherDamage = pusherDamage;
			statsGlobs.objectStats[type][id][lvl].PusherDist = pusherDist;
			statsGlobs.objectStats[type][id][lvl].LaserDamage = laserDamage;
			statsGlobs.objectStats[type][id][lvl].FreezerDamage = freezerDamage;
			statsGlobs.objectStats[type][id][lvl].FreezerTime = freezerTime;
			statsGlobs.objectStats[type][id][lvl].WakeRadius = wakeRadius;
		}
	}

	Stats_AddToolTaskType(LegoObject_ToolType_Drill, AITask_Type_Dig);
	Stats_AddToolTaskType(LegoObject_ToolType_Spade, AITask_Type_Clear);
	Stats_AddToolTaskType(LegoObject_ToolType_Hammer, AITask_Type_Reinforce);
	Stats_AddToolTaskType(LegoObject_ToolType_Spanner, AITask_Type_Repair);

	return true;
}

// <LegoRR.exe @00469a90>
void __cdecl LegoRR::Stats_AddToolTaskType(LegoRR::LegoObject_ToolType toolType, LegoRR::AITask_Type taskType)
{
	uint32* taskCountPtr = &statsGlobs.toolStats[toolType].taskCount;
	statsGlobs.toolStats[toolType].taskTypes[statsGlobs.toolStats[toolType].taskCount] = taskType;
	*taskCountPtr = *taskCountPtr + 1;
}

// <LegoRR.exe @00469ac0>
sint32 __cdecl LegoRR::Stats_GetCostOre(LegoRR::LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{

	return statsGlobs.objectStats[objType][objID][objLevel].CostOre;

}

// <LegoRR.exe @00469af0>
sint32 __cdecl LegoRR::Stats_GetCostCrystal(LegoRR::LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{

	return statsGlobs.objectStats[objType][objID][objLevel].CostCrystal;

}

// <LegoRR.exe @00469b20>
sint32 __cdecl LegoRR::Stats_GetCostRefinedOre(LegoRR::LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{

	return statsGlobs.objectStats[objType][objID][objLevel].CostRefinedOre;

}

// <LegoRR.exe @00469b50>
sint32 __cdecl LegoRR::StatsObject_GetCrystalDrain(LegoRR::LegoObject* liveObj)
{

	return statsGlobs.objectStats[liveObj->type][liveObj->id][liveObj->objLevel].CrystalDrain;
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl LegoRR::StatsObject_GetCapacity(LegoRR::LegoObject* liveObj)
{
	return statsGlobs.objectStats[liveObj->type][liveObj->id][liveObj->objLevel].Capacity;
}

// <LegoRR.exe @00469bb0>
sint32 __cdecl LegoRR::StatsObject_GetMaxCarry(LegoRR::LegoObject* liveObj)
{
	return statsGlobs.objectStats[liveObj->type][liveObj->id][liveObj->objLevel].MaxCarry;
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl LegoRR::StatsObject_GetCarryStart(LegoRR::LegoObject* liveObj)
{
	return statsGlobs.objectStats[liveObj->type][liveObj->id][liveObj->objLevel].CarryStart;
}

// <LegoRR.exe @00469c10>

bool32 __cdecl LegoRR::StatsObject_SetObjectLevel(LegoRR::LegoObject* liveObj, uint32 newLevel)
{
	if (newLevel < statsGlobs.objectLevels[liveObj->type][liveObj->id]) {
		uint32 oldLevel = liveObj->objLevel;
		if (newLevel != oldLevel) {
			objectGlobs.objectPrevLevels[liveObj->type][liveObj->id][oldLevel] =
				objectGlobs.objectPrevLevels[liveObj->type][liveObj->id][oldLevel] + 1;
			objectGlobs.objectTotalLevels[liveObj->type][liveObj->id][newLevel] =
				objectGlobs.objectTotalLevels[liveObj->type][liveObj->id][newLevel] + 1;
		}
		liveObj->objLevel = newLevel;

		liveObj->stats = &statsGlobs.objectStats[liveObj->type][liveObj->id][newLevel];

		return true;
	}
	return false;
}

// <LegoRR.exe @00469cb0>

real32 __cdecl LegoRR::StatsObject_GetRouteSpeed(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->RouteSpeed;
}

// <LegoRR.exe @00469cc0>
real32 __cdecl LegoRR::StatsObject_GetDrillTimeType(LegoRR::LegoObject* liveObj, LegoRR::Lego_SurfaceType surfaceType)
{
	return liveObj->stats->DrillTimes[surfaceType];
}

// <LegoRR.exe @00469ce0>
real32 __cdecl LegoRR::StatsObject_GetRubbleCoef(LegoRR::LegoObject* liveObj)
{

	return liveObj->stats->RubbleCoef;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetWakeRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->WakeRadius;
}

// <LegoRR.exe @00469d20>
real32 __cdecl LegoRR::StatsObject_GetPathCoef(LegoRR::LegoObject* liveObj)
{

	return liveObj->stats->PathCoef;
}

// <LegoRR.exe @00469d40>
real32 __cdecl LegoRR::StatsObject_GetCollRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->CollRadius;
}

// <LegoRR.exe @00469d50>
real32 __cdecl LegoRR::StatsObject_GetCollHeight(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->CollHeight;
}

// <LegoRR.exe @00469d60>
real32 __cdecl LegoRR::StatsObject_GetPickSphere(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->PickSphere;
}

// <LegoRR.exe @00469d70>
real32 __cdecl LegoRR::StatsObject_GetPainThreshold(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->PainThreshold;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetAlertRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->AlertRadius;
}

// <LegoRR.exe @00469da0>
const Size2F* __cdecl LegoRR::StatsObject_GetCollBox(LegoRR::LegoObject* liveObj)
{
	return &liveObj->stats->CollBox;
}

// <LegoRR.exe @00469db0>
real32 __cdecl LegoRR::StatsObject_GetTrackDist(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->TrackDist;
}

// <LegoRR.exe @00469dc0>
real32 __cdecl LegoRR::StatsObject_GetHealthDecayRate(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->HealthDecayRate;
}

// <LegoRR.exe @00469de0>
real32 __cdecl LegoRR::StatsObject_GetEnergyDecayRate(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->EnergyDecayRate;
}

// <LegoRR.exe @00469e00>
real32 __cdecl LegoRR::Stats_GetOxygenCoef(LegoRR::LegoObject_Type objType, LegoObject_ID objID)
{
	const real32 oxygenCoef = statsGlobs.objectStats[objType][objID]->OxygenCoef;
 // Still allow objects to produce Oxygen.

	return oxygenCoef;
}

// <LegoRR.exe @00469e20>
real32 __cdecl LegoRR::StatsObject_GetOxygenCoef(LegoRR::LegoObject* liveObj)
{
	const real32 oxygenCoef = liveObj->stats->OxygenCoef;
 // Still allow objects to produce Oxygen.

	return oxygenCoef;
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl LegoRR::StatsObject_GetSurveyRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->SurveyRadius;
}

// <LegoRR.exe @00469e60>
LegoRR::StatsFlags1 __cdecl LegoRR::StatsObject_GetStatsFlags1(LegoRR::LegoObject* liveObj)
{
	StatsFlags1 extraFlags = STATS1_NONE;

	return liveObj->stats->flags1 | extraFlags;
}

// <LegoRR.exe @00469e80>
LegoRR::StatsFlags2 __cdecl LegoRR::StatsObject_GetStatsFlags2(LegoRR::LegoObject* liveObj)
{
	StatsFlags2 extraFlags = STATS2_NONE;

	return liveObj->stats->flags2 | extraFlags;
}

// <LegoRR.exe @00469ea0>
LegoRR::StatsFlags3 __cdecl LegoRR::StatsObject_GetStatsFlags3(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->flags3;
}

// <LegoRR.exe: no separate copy>
LegoRR::StatsFlags1 __cdecl LegoRR::Stats_GetStatsFlags1(LegoRR::LegoObject_Type objType, LegoObject_ID objID)
{
	return statsGlobs.objectStats[objType][objID]->flags1;
}

// <LegoRR.exe @00469ee0>
LegoRR::StatsFlags2 __cdecl LegoRR::Stats_GetStatsFlags2(LegoRR::LegoObject_Type objType, LegoObject_ID objID)
{
	return statsGlobs.objectStats[objType][objID]->flags2;
}

// <LegoRR.exe @00469f00>
LegoRR::StatsFlags3 __cdecl LegoRR::Stats_GetStatsFlags3(LegoRR::LegoObject_Type objType, LegoObject_ID objID)
{
	return statsGlobs.objectStats[objType][objID]->flags3;
}

// <LegoRR.exe @00469f20>
real32 __cdecl LegoRR::StatsObject_GetRepairValue(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->RepairValue;
}

// <LegoRR.exe @00469f40>
uint32 __cdecl LegoRR::Stats_GetLevels(LegoRR::LegoObject_Type objType, LegoObject_ID objID)
{
	return statsGlobs.objectLevels[objType][objID];
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl LegoRR::Stats_GetWaterEntrances(LegoRR::LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel)
{
	return statsGlobs.objectStats[objType][objID][objLevel].WaterEntrances;
}

// <LegoRR.exe @00469f90>
LegoRR::SFX_ID __cdecl LegoRR::StatsObject_GetDrillSoundType(LegoRR::LegoObject* liveObj, bool32 fade)
{
	return (fade ? liveObj->stats->DrillFadeSound : liveObj->stats->DrillSound);
}

// <LegoRR.exe @00469fc0>
LegoRR::SFX_ID __cdecl LegoRR::StatsObject_GetEngineSound(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->EngineSound;
}

// <LegoRR.exe @00469fe0>
real32 __cdecl LegoRR::StatsObject_GetRestPercent(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->RestPercent;
}

// <LegoRR.exe @0046a000>
real32 __cdecl LegoRR::StatsObject_GetCarryMinHealth(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->CarryMinHealth;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetAttackRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->AttackRadius;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetStampRadius(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->StampRadius;
}

// <LegoRR.exe @0046a060>
uint32 __cdecl LegoRR::StatsObject_GetNumOfToolsCanCarry(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->NumOfToolsCanCarry;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetUpgradeTime(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->UpgradeTime;
}

// <LegoRR.exe @0046a0a0>
real32 __cdecl LegoRR::StatsObject_GetFunctionCoef(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->FunctionCoef;
}

// <LegoRR.exe @0046a0c0>
sint32 __cdecl LegoRR::Stats_GetUpgradeCostOre(LegoRR::LegoObject_Type objType, LegoObject_ID objID, LegoObject_UpgradeType upgradeType)
{
	/// TODO: There could be side-effects if toggling-off the cheat while a vehicle is going to upgrade.
	///       Research potential issues before enabling.
	//if (Cheat_IsNoBuildCosts())
	//	return 0;

	// One of the only two leveled fields that have no relation to the object's actual level.
	return statsGlobs.objectStats[objType][objID][upgradeType].UpgradeCostOre;
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl LegoRR::Stats_GetUpgradeCostStuds(LegoRR::LegoObject_Type objType, LegoObject_ID objID, LegoObject_UpgradeType upgradeType)
{
	/// TODO: There could be side-effects if toggling-off the cheat while a vehicle is going to upgrade.
	///       Research potential issues before enabling.
	//if (Cheat_IsNoBuildCosts())
	//	return 0;

	// One of the only two leveled fields that have no relation to the object's actual level.
	return statsGlobs.objectStats[objType][objID][upgradeType].UpgradeCostStuds;
}

// <LegoRR.exe @0046a120>
bool32 __cdecl LegoRR::Stats_FindToolFromTaskType(LegoRR::AITask_Type taskType, OUT LegoRR::LegoObject_ToolType* toolType)
{
	for (uint32 i = 0; i < LegoObject_ToolType_Count; i++) {
		const ToolStats* toolStats = &statsGlobs.toolStats[i];
		for (uint32 j = 0; j < toolStats->taskCount; j++) {
			if (taskType == toolStats->taskTypes[j]) {
				*toolType = (LegoObject_ToolType)i;
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @0046a170>
real32 __cdecl LegoRR::StatsObject_GetFlocks_Height(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Height;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetFlocks_Randomness(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Randomness;
}

// <LegoRR.exe @0046a1b0>
real32 __cdecl LegoRR::StatsObject_GetFlocks_Turn(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Turn;
}

// <LegoRR.exe @0046a1d0>
real32 __cdecl LegoRR::StatsObject_GetFlocks_Tightness(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Tightness;
}

// <LegoRR.exe @0046a1f0>
real32 __cdecl LegoRR::StatsObject_GetFlocks_Speed(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Speed;
}

// <LegoRR.exe @0046a210>
sint32 __cdecl LegoRR::StatsObject_GetFlocks_Size(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_Size;
}

// <LegoRR.exe @0046a230>
real32 __cdecl LegoRR::StatsObject_GetFlocks_GoalUpdate(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_GoalUpdate;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetFlocks_AttackTime(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->Flocks_AttackTime;
}

// <LegoRR.exe @0046a270>
real32 __cdecl LegoRR::StatsObject_GetAwarenessRange(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->AwarenessRange;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetPusherDist(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->PusherDist;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetPusherDamage(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->PusherDamage;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetLaserDamage(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->LaserDamage;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetFreezerDamage(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->FreezerDamage;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::StatsObject_GetFreezerTime(LegoRR::LegoObject* liveObj)
{
	return liveObj->stats->FreezerTime;
}

// <LegoRR.exe @0046a330>

void __cdecl LegoRR::StatsObject_Debug_ToggleSelfPowered(LegoRR::LegoObject* liveObj)
{

	ObjectStats* stats = liveObj->stats;
	if (stats->flags2 & STATS2_SELFPOWERED)
		stats->flags2 &= ~STATS2_SELFPOWERED;
	else
		stats->flags2 |= STATS2_SELFPOWERED;

	LegoObject_UpdatePowerConsumption(liveObj);
}

#pragma endregion
