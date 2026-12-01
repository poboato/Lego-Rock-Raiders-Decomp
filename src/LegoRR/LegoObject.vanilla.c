/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* Object globals, shared by every function in this file (objectGlobs is a file-scope extern in the original). */
struct Object_Globs { char _pad0[0x67c]; real32 radarSurveyCycleTimer; char _pad1[0xc018 - 0x680]; real32 dischargeBuildup; };
extern struct Object_Globs objectGlobs;

/* vcmatch-c @004375c0 */
// <LegoRR.exe @00437300>
void __cdecl LegoObject_AddCrystalDischarge(void* liveObj, sint32 weaponID, real32 coef)
{
	/* Used for consuming and producing unpowered crystals after weapon discharge. */
	struct WD_Point2I { sint32 x; sint32 y; };
	struct WD_Obj { char _pad0[0x3e8]; uint32 flags3; };
	extern real32 __cdecl Weapon_GetDischargeRate(sint32 weaponID);
	extern void __cdecl LegoObject_GetBlockPos(void* liveObj, sint32* bx, sint32* by);
	extern struct WD_Obj* __cdecl LegoObject_FindStoreForObject(struct WD_Point2I* blockPos, sint32 type, sint32 id, uint32 unused);
	extern struct WD_Obj* __cdecl LegoObject_SpawnCarryableObject(struct WD_Obj* obj, sint32 type, sint32 id, uint32 unused);
	extern void __cdecl LegoObject_SetCrystalPoweredColour(struct WD_Obj* obj, bool32 powered);
	struct WD_Point2I blockPos;
	struct WD_Obj* crystalObj;
	real32 rate;

	if (weaponID == -1) rate = coef;
	else rate = Weapon_GetDischargeRate(weaponID) * coef;
	objectGlobs.dischargeBuildup += rate;

	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

	while (objectGlobs.dischargeBuildup >= 1.0f) {
		crystalObj = LegoObject_FindStoreForObject(&blockPos, 6, 0, 0);
		if (crystalObj == NULL) break;
		crystalObj = LegoObject_SpawnCarryableObject(crystalObj, 6, 0, 0);
		if (crystalObj == NULL) break;
		crystalObj->flags3 |= 0x80000000;
		LegoObject_SetCrystalPoweredColour(crystalObj, FALSE);
		objectGlobs.dischargeBuildup -= 1.0f;
	}
}
/* end @004375c0 */


/* vcmatch-c @00438b70 */
// <LegoRR.exe @004388b0>
bool32 __cdecl LegoObject_HasEnoughOreToUpgrade(void* pLiveObj, uint32 objLevel)
{
	/* Can this vehicle be upgraded to objLevel right now? Costs ore, or studs at a 5:1 rate. */
	struct HE_Obj { sint32 type; sint32 id; char _pad0[0xc - 8]; void* vehicle; };
	extern bool32 __cdecl Vehicle_CanUpgradeType(void* vehicle, uint32 objLevel, bool32 checkLevel);
	extern sint32 __cdecl Stats_GetUpgradeCostOre(sint32 objType, sint32 objID, uint32 objLevel);
	extern uint32 __cdecl Level_GetOreCount(bool32 isProcessed);
	struct HE_Obj* liveObj = (struct HE_Obj*)pLiveObj;
	uint32 studs, ore;

	if (liveObj->type != 1 || !Vehicle_CanUpgradeType(liveObj->vehicle, objLevel, TRUE)) {
		return FALSE;
	}
	studs = ((uint32)Stats_GetUpgradeCostOre(liveObj->type, liveObj->id, objLevel) % 5 != 0);
	studs += (uint32)Stats_GetUpgradeCostOre(liveObj->type, liveObj->id, objLevel) / 5;
	ore = (uint32)Stats_GetUpgradeCostOre(liveObj->type, liveObj->id, objLevel);
	if (Level_GetOreCount(FALSE) < ore && Level_GetOreCount(TRUE) < studs) {
		return FALSE;
	}
	return TRUE;
}
/* end @00438b70 */


/* vcmatch-c @0043c570 */
// <LegoRR.exe @0043c2b0>
void __cdecl LegoObject_UpdateAllRadarSurvey(real32 elapsedGame, bool32 inRadarMapView)
{
	extern bool32 __cdecl LegoObject_RunThroughListsSkipUpgradeParts(void* callback, void* data);
	extern bool32 __cdecl LegoObject_Callback_UpdateRadarSurvey(void* liveObj, void* pInRadarMapView);
	objectGlobs.radarSurveyCycleTimer += elapsedGame;
	if (objectGlobs.radarSurveyCycleTimer > 25.0f) { /* STANDARD_FRAMERATE * 1.0f */
		objectGlobs.radarSurveyCycleTimer = 0.0f;
	}
	LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_Callback_UpdateRadarSurvey, &inRadarMapView);
}
/* end @0043c570 */
