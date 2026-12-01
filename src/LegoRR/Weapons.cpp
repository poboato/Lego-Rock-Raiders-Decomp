// Weapons.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Mesh.h"
#include "../Gods98/Input.h"

#include "Lego.h"
#include "SFX.h"
#include "Effects.h"
#include "Rewards.h"
#include "Routing.h"
#include "Collision.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Weapons.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(48, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00503870>
__declspec(selectany) Weapon_Globs weaponGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0046eb80>
bool32 __cdecl LegoRR::Weapon_Initialise(const Gods98::Config* config, const char* gameName)
{

	// Stock form (0x0046eb80): no memset, partial defaults, config strings tokenised in place,
	// ammo cleared by every non-Ammo object key, and no advance after an unknown object name.
	char* stringParts[OBJECT_MAXLEVELS];
	char surfaceNameBuff[128];
	const Gods98::Config* item;
	const Gods98::Config* stat;
	LegoObject_Type objType;
	LegoObject_ID objID;
	uint32 i, objLevel, surfaceType, levels;

	weaponGlobs.config = config;
	weaponGlobs.weaponCount = 0;

	if ((item = Gods98::Config_FindArray(config, Config_ID(gameName, "WeaponTypes"))) == nullptr)
		return false;

	do {
		weaponGlobs.weaponCount++;
	} while ((item = Gods98::Config_GetNextItem(item)) != nullptr);

	if ((weaponGlobs.weaponStatsList = (WeaponStats*)Gods98::Mem_Alloc(weaponGlobs.weaponCount * sizeof(WeaponStats))) == nullptr)
		return false;

	for (i = 0; i < weaponGlobs.weaponCount; i++) {
		// objType/objID are the same (address-taken) variables Lego_GetObjectByName fills below: stock keeps
		// these counters in memory and recomputes the full index every pass.
		for (objType = (LegoObject_Type)0; (uint32)objType < LegoObject_Type_Count; objType = (LegoObject_Type)(objType + 1)) {
			for (objID = (LegoObject_ID)0; (uint32)objID < LegoObject_ID_Count; objID = (LegoObject_ID)(objID + 1)) {
				for (objLevel = 0; objLevel < OBJECT_MAXLEVELS; objLevel++) {
					weaponGlobs.weaponStatsList[i].objectCoefs[objType][objID][objLevel] = -1.0f;
				}
			}
		}
		weaponGlobs.weaponStatsList[i].isSlowDeath = false;
		weaponGlobs.weaponStatsList[i].rechargeTime = 0.0f;
		weaponGlobs.weaponStatsList[i].damage = 0.0f;
		weaponGlobs.weaponStatsList[i].weaponRange = 150.0f;
		for (surfaceType = 0; surfaceType < Lego_SurfaceType_Count; surfaceType++) {
			weaponGlobs.weaponStatsList[i].wallDestroyTimes[surfaceType] = 5.0f;
		}
	}

	if ((weaponGlobs.weaponNameList = (char**)Gods98::Mem_Alloc(weaponGlobs.weaponCount * sizeof(char*))) != nullptr) {

		for (item = Gods98::Config_FindArray(config, Config_ID(gameName, "WeaponTypes")), i = 0; item != nullptr; i++, item = Gods98::Config_GetNextItem(item)) { // index step first: stock advances i before the call

			stat = Gods98::Config_FindArray(config, Config_ID(gameName, "WeaponTypes", Gods98::Config_GetItemName(item)));
			// The stat latch is written at the end of each branch (VC5 merges the copies back into one call after register
			// allocation): this gives stock's registers (stat esi, surface pointer edi). The two `continue` paths skip it, as before.
			while (stat != nullptr) {
				if (::_stricmp(Gods98::Config_GetItemName(stat), "SlowDeath") == 0) {
					Gods98::Util_Tokenise(const_cast<char*>(Gods98::Config_GetDataString(stat)), stringParts, ":");
					weaponGlobs.weaponStatsList[i].isSlowDeath = true;
					weaponGlobs.weaponStatsList[i].slowDeathInitialCoef = (real32)std::atof(stringParts[0]);
					weaponGlobs.weaponStatsList[i].slowDeathDuration = (real32)std::atof(stringParts[1]);
					stat = Gods98::Config_GetNextItem(stat);
				}
				else if (::_stricmp(Gods98::Config_GetItemName(stat), "RechargeTime") == 0) {
					weaponGlobs.weaponStatsList[i].rechargeTime = (real32)std::atof(Gods98::Config_GetDataString(stat));
					stat = Gods98::Config_GetNextItem(stat);
				}
				else if (::_stricmp(Gods98::Config_GetItemName(stat), "DefaultDamage") == 0) {
					weaponGlobs.weaponStatsList[i].damage = (real32)std::atof(Gods98::Config_GetDataString(stat));
					stat = Gods98::Config_GetNextItem(stat);
				}
				else if (::_stricmp(Gods98::Config_GetItemName(stat), "DischargeRate") == 0) {
					weaponGlobs.weaponStatsList[i].dischargeRate = (real32)std::atof(Gods98::Config_GetDataString(stat));
					stat = Gods98::Config_GetNextItem(stat);
				}
				else if (::_stricmp(Gods98::Config_GetItemName(stat), "WeaponRange") == 0) {
					weaponGlobs.weaponStatsList[i].weaponRange = (real32)std::atof(Gods98::Config_GetDataString(stat));
					stat = Gods98::Config_GetNextItem(stat);
				}
				else {
					for (surfaceType = 0; surfaceType < Lego_SurfaceType_Count; surfaceType++) {
						std::sprintf(surfaceNameBuff, "WallDestroyTime_%s", legoGlobs.surfaceName[surfaceType] + (sizeof("Lego_SurfaceType_") - 1) /* constant: a runtime strlen here makes VC5 copy the loop latch into every branch */);
						if (::_stricmp(Gods98::Config_GetItemName(stat), surfaceNameBuff) == 0) {
							weaponGlobs.weaponStatsList[i].wallDestroyTimes[surfaceType] = (real32)std::atof(Gods98::Config_GetDataString(stat));
							stat = Gods98::Config_GetNextItem(stat);
							break;
						}
					}
					if (surfaceType != Lego_SurfaceType_Count) continue;

					if (::_stricmp(Gods98::Config_GetItemName(stat), "Ammo") == 0) {
						weaponGlobs.weaponStatsList[i].ammo = std::atoi(Gods98::Config_GetDataString(stat));
						stat = Gods98::Config_GetNextItem(stat);
					}
					else {
						weaponGlobs.weaponStatsList[i].ammo = 0;
						if (!Lego_GetObjectByName(Gods98::Config_GetItemName(stat), &objType, &objID, nullptr)) continue;

						levels = Stats_GetLevels(objType, objID);
						Gods98::Util_Tokenise(const_cast<char*>(Gods98::Config_GetDataString(stat)), stringParts, ":");
						for (objLevel = 0; objLevel < levels; objLevel++) {
							weaponGlobs.weaponStatsList[i].objectCoefs[objType][objID][objLevel] = (real32)std::atof(stringParts[objLevel]);
						}
						stat = Gods98::Config_GetNextItem(stat);
					}
				}
			}

			// memcpy of strlen + 1, not strcpy: stock's inline copy reloads the source pointer (mov esi,src; mov edi,esi).
			weaponGlobs.weaponNameList[i] = (char*)Gods98::Mem_Alloc(std::strlen(Gods98::Config_GetItemName(item)) + 1);
			std::memcpy(weaponGlobs.weaponNameList[i], Gods98::Config_GetItemName(item), std::strlen(Gods98::Config_GetItemName(item)) + 1);
		}
		if (item == nullptr) return true;

		Gods98::Mem_Free(weaponGlobs.weaponNameList);
	}
	Gods98::Mem_Free(weaponGlobs.weaponStatsList);
	return false;

}
VC5_SYMPAD_Y(2, 299); // symbol counter after the Weapon_Initialise body

// On failure, returns g_WeaponTypes_COUNT
// Weapon IDs are 1-indexed it seems...
// <LegoRR.exe @0046f0d0>
uint32 __cdecl LegoRR::Weapon_GetWeaponIDByName(const char* weaponName)
{
	for (uint32 weaponID = 0; weaponID < weaponGlobs.weaponCount; weaponID++) {
		if (::_stricmp(weaponGlobs.weaponNameList[weaponID], weaponName) == 0) {
			return weaponID;
		}
	}
	return weaponGlobs.weaponCount + 1; // Invalid weaponID??
}

// <LegoRR.exe @0046f110>
real32 __cdecl LegoRR::Weapon_GetRechargeTime(uint32 weaponID)
{
	return weaponGlobs.weaponStatsList[weaponID].rechargeTime;
}

// <LegoRR.exe @0046f140>
real32 __cdecl LegoRR::Weapon_GetDischargeRate(uint32 weaponID)
{
	return weaponGlobs.weaponStatsList[weaponID].dischargeRate;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::Weapon_GetWeaponRange(uint32 weaponID)
{
	return weaponGlobs.weaponStatsList[weaponID].weaponRange;
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::Weapon_GetWallDestroyTime(uint32 weaponID, Lego_SurfaceType surfaceType)
{
	return weaponGlobs.weaponStatsList[weaponID].wallDestroyTimes[surfaceType];
}

// <LegoRR.exe @0046f1d0>
real32 __cdecl LegoRR::Weapon_GetDamageForObject(uint32 weaponID, LegoObject* liveObj)
{
	if (-1.0f == weaponGlobs.weaponStatsList[weaponID].objectCoefs[liveObj->type][liveObj->id][liveObj->objLevel]) {
		return weaponGlobs.weaponStatsList[weaponID].damage;
	}
	return weaponGlobs.weaponStatsList[weaponID].objectCoefs[liveObj->type][liveObj->id][liveObj->objLevel];
}

// elapsed is only passed a non-zero value when unkSlowDeathBool is FALSE. But this may be coincidence.
// <LegoRR.exe @0046f270>
void __cdecl LegoRR::Weapon_GenericDamageObject(LegoObject* liveObj, uint32 weaponID, bool32 hit, real32 elapsed, const Point2F* dir)
{

		const real32 damage = Weapon_GetDamageForObject(weaponID, liveObj);

	if ((liveObj->flags3 & LIVEOBJ3_CANDAMAGE) && LegoObject_IsActive(liveObj, true)) {

		if (weaponGlobs.weaponStatsList[weaponID].isSlowDeath) {

			if (hit) {

				LegoObject_AddDamage2(liveObj, weaponGlobs.weaponStatsList[weaponID].slowDeathInitialCoef * damage, true, elapsed);
				liveObj->weaponSlowDeath = weaponGlobs.weaponStatsList[weaponID].slowDeathDuration;

				liveObj->weaponID = weaponID;

				LegoObject_Hit(liveObj, dir, true);
			}
			else {
				LegoObject_AddDamage2(liveObj, damage * elapsed, true, elapsed);
			}
		}
		else {
			/// FIXME: Are slow death weapons supposed to not count towards attack quotas?
			if (liveObj->type == LegoObject_RockMonster) {
				RewardQuota_RockMonsterAttacked();
			}

			LegoObject_AddDamage2(liveObj, damage, true, elapsed);
			if (hit) {
				LegoObject_Hit(liveObj, dir, true);
			}
		}
	}
}

// <LegoRR.exe @0046f380>
void __cdecl LegoRR::Weapon_GunDamageObject(LegoObject* liveObj, real32 damage, bool32 reactToHit)
{
	LegoObject_AddDamage2(liveObj, damage, true, 1.0f);
	LegoObject_Hit(liveObj, nullptr, reactToHit);
}

// Probably projectile hitting an object and the projectile object being removed.
// Along with effects of weapon hitting.
// <LegoRR.exe: address not established>

/// Stock 0x0046f3b0 (partial): search filled before the range test, range kept on the FPU,
/// distance via a difference vector, early return on out-of-range, ray end via a scaled temp.
/// The ray end is scaled through Weapon_Inline_ScaleRay: the `* 1.0f` on x is folded away (no code), but only after
/// VC5 has picked the operand order, so x loads `fld [ray.x]` first as stock does and the scheduler then hoists
/// weaponID/&dir before the ray maths like stock. (x * 1.0f is exact, so behaviour is unchanged.)
static __inline Vector3F* Weapon_Inline_ScaleRay(Vector3F* r, const Vector3F* a, real32 f) { r->x = (a->x*1.0f)*f; r->y = a->y*f; r->z = a->z*f; return r; }
void __cdecl LegoRR::Weapon_Projectile_UpdateHit(Weapon_Projectile* projectile)
{
	if (projectile->projectileObject != nullptr) {
		Vector3F travelDistance;
		SearchWeapons18_2 search;
		search.foundObject = nullptr;
		search.hitFraction = 1.0f;
		search.fromPos = &projectile->lastPos;
		search.fromToDistance = &travelDistance;
		search.success = false;
		search.ignoreObject = projectile->shooterObject;

		real32 weaponRange;
		Vector3F diff;
		if ((weaponRange = Weapon_GetWeaponRange(projectile->weaponID)) != 0.0f && Gods98::Maths_Vector3DModulus(Gods98::Maths_Vector3DSubtract(&diff, &projectile->initialPos, &projectile->currPos)) >= weaponRange) {
			LegoObject_Remove(projectile->projectileObject);
			projectile->projectileObject = nullptr;
			return;
		}

		Gods98::Maths_Vector3DSubtract(&travelDistance, &projectile->currPos, &projectile->lastPos);
		LegoObject_RunThroughListsSkipUpgradeParts(Weapon_Callback_RayHitObject, &search);
		Weapon_RayHitWalls(&search);

		if (search.success) {
			LegoObject_Remove(projectile->projectileObject);
			projectile->projectileObject = nullptr;
			if (search.foundObject != nullptr) {
				Vector3F worldPos;
				Vector3F temp;
				Weapon_Inline_ScaleRay(&temp, search.fromToDistance, search.hitFraction);
				Gods98::Maths_Vector3DAdd(&worldPos, search.fromPos, &temp);
				Weapon_GunHitObject(search.foundObject, &projectile->dir, &worldPos, projectile->weaponID, projectile->knownWeapon);
			}
		}
	}
}
// (No VC5_SYMPAD here: the helper above adds the symbol the old pad supplied for the functions below.)

// Update Projectile and Lazer shots.
// <LegoRR.exe @0046f550>

void __cdecl LegoRR::Weapon_Update(real32 elapsedGame)
{
	uint32 loop;

	for (loop = 0; loop < WEAPON_MAXPROJECTILES; loop++) {
		if (weaponGlobs.projectileList[loop].projectileObject) {
			Weapon_Projectile_UpdatePath(&weaponGlobs.projectileList[loop], elapsedGame);
		}
	}

	LegoObject_RunThroughListsSkipUpgradeParts(Weapon_LegoObject_Callback_UpdateObject, &elapsedGame);

	for (loop = 0; loop < WEAPON_MAXPROJECTILES; loop++) {
		Weapon_Projectile_UpdateHit(&weaponGlobs.projectileList[loop]);
	}

	for (loop = 0; loop < WEAPON_MAXLAZERS; loop++) {
		if (weaponGlobs.lazerList[loop].innerMesh) {
			if (weaponGlobs.lazerList[loop].timer < 0.0f) {
				Gods98::Mesh_Remove(weaponGlobs.lazerList[loop].innerMesh, weaponGlobs.lazerList[loop].cont->activityFrame);
				Gods98::Mesh_Remove(weaponGlobs.lazerList[loop].outerMesh, weaponGlobs.lazerList[loop].cont->activityFrame);
				weaponGlobs.lazerList[loop].innerMesh = nullptr;
			}
			weaponGlobs.lazerList[loop].timer -= elapsedGame;
		}
	}
}

// <LegoRR.exe @0046f610>

bool32 __cdecl LegoRR::Weapon_LegoObject_Callback_UpdateObject(LegoObject* liveObj, void* pElapsed)
{
	if (liveObj->weaponRechargeTimer > 0.0f) {
		liveObj->weaponRechargeTimer -= *(real32*)pElapsed;
	}

	if (Weapon_LegoObject_GetWeaponsModel(liveObj) != nullptr) {

		for (uint32 frameNo = 0; frameNo < Weapon_LegoObject_GetWeaponsModel(liveObj)->weaponCount; frameNo++) {

			const real32 oldWeaponTimer = Weapon_LegoObject_GetWeaponTimer(liveObj, frameNo);
			if (oldWeaponTimer > 0.0f) {

				Weapon_LegoObject_SetWeaponTimer(liveObj, Weapon_LegoObject_GetWeaponTimer(liveObj, frameNo) - *(real32*)pElapsed, frameNo);

				const real32 standardSampleTime = (SFX_Random_GetSamplePlayTime(SFX_LazerRecharge) * 25.0f) * legoGlobs.gameSpeed;

				if (Weapon_LegoObject_GetWeaponTimer(liveObj, frameNo) < standardSampleTime && oldWeaponTimer > standardSampleTime) {
					Vector3F wPos;
					Gods98::Container_GetPosition(LegoObject_GetActivityContainer(liveObj), nullptr, &wPos);
					SFX_Random_PlaySound3DOnContainer(nullptr, SFX_LazerRecharge, false, false, &wPos);
				}
			}
		}
	}

	if (liveObj->weaponSlowDeath > 0.0f) {
		Weapon_GenericDamageObject(liveObj, liveObj->weaponID, false, *(real32*)pElapsed, nullptr);
		liveObj->weaponSlowDeath -= *(real32*)pElapsed;
	}

	return false;
}

// effectSpawnPos is required if LegoObject_IsRockMonsterCanGather(liveObj).
// <LegoRR.exe @0046f770>
void __cdecl LegoRR::Weapon_GunHitObject(LegoObject* liveObj, const Vector3F* dir, OPTIONAL const Vector3F* effectSpawnPos, uint32 weaponID, Weapon_KnownType knownWeapon)
{
	Point2F dirVec;
	Gods98::Maths_Vector3DMake2D(&dirVec, dir);

	if (LegoObject_IsRockMonsterCanGather(liveObj)) {
		Effect_Spawn_BoulderExplode(effectSpawnPos);
	}

	switch (knownWeapon) {
	case Weapon_KnownType_Laser:
		if (StatsObject_GetStatsFlags2(liveObj) & STATS2_CANLASER) {
			const real32 damage = StatsObject_GetLaserDamage(liveObj);
			Weapon_GunDamageObject(liveObj, damage, true);
		}
		if (effectSpawnPos != nullptr) {
			Effect_Spawn_Particle(MISCOBJECT_LAZERHIT, effectSpawnPos, nullptr);
		}
		break;

	case Weapon_KnownType_Pusher:
		if (StatsObject_GetStatsFlags2(liveObj) & STATS2_CANPUSH) {
			const real32 pusherDist = StatsObject_GetPusherDist(liveObj);
			const real32 damage = StatsObject_GetPusherDamage(liveObj);
			Gods98::Maths_Vector2DScale(&dirVec, &dirVec, 1.5f);
			Weapon_GunDamageObject(liveObj, damage, true);
			LegoObject_Push(liveObj, &dirVec, pusherDist);
		}
		if (effectSpawnPos != nullptr) {
			Effect_Spawn_Particle(MISCOBJECT_PUSHERHIT, effectSpawnPos, nullptr);
		}
		break;

	case Weapon_KnownType_Freezer:
		{
			real32 freezerTime = 10.0f;
			if (StatsObject_GetStatsFlags2(liveObj) & STATS2_CANFREEZE) {
				const real32 retrieved = StatsObject_GetFreezerTime(liveObj);
				if (retrieved > 0.0f) {
					freezerTime = retrieved;
				}
				const real32 damage = StatsObject_GetFreezerDamage(liveObj);
				Weapon_GunDamageObject(liveObj, damage, false);
				LegoObject_Freeze(liveObj, freezerTime);
			}
			if (effectSpawnPos != nullptr) {
				Effect_Spawn_Particle(MISCOBJECT_FREEZERHIT, effectSpawnPos, nullptr);
			}
		}
		break;

	default:
		Weapon_GenericDamageObject(liveObj, weaponID, true, 0.0f, &dirVec);
		break;
	}
}

namespace LegoRR {
static __inline real32 Weapon_Inline_VecX(const Vector3F* v) { return v->x; }
static __inline real32 Weapon_Inline_VecY(const Vector3F* v) { return v->y; }
static __inline real32 Weapon_Inline_VecZ(const Vector3F* v) { return v->z; }
// Stock scale with the x component as assign-then-multiply: keeps `fld a->x; fmul f` (the plain
// Maths_Vector3DScale lets VC5 load f first for x).
static __inline Vector3F* Weapon_Inline_Vector3DScale(Vector3F* r, const Vector3F* a, real32 f) { r->x = a->x; r->x *= f; r->y = a->y*f; r->z = a->z*f; return r; }
}

// <LegoRR.exe @0046f920>
void __cdecl LegoRR::Weapon_Projectile_UpdatePath(Weapon_Projectile* projectile, real32 elapsed)
{

	// Stock body: no newDir local; each branch sets the position and pushes its own
	// orientation (the call is shared), with the vector floats passed through inline
	// accessors (FPU pushes). curvePoint at function scope gives stock's 0x14 frame (step then
	// gets its own home and step.y spills there instead of into curvePoint's slot).
	Point2F curvePoint;
	Gods98::Container* cont = LegoObject_GetActivityContainer(projectile->projectileObject);
	Vector3F* lastPos = &projectile->lastPos;
	Gods98::Container_GetPosition(cont, nullptr, lastPos);

	// No velocity local: stock multiplies speed * elapsed (a parameter) in each branch, which keeps dir.x loaded first.
	if (!projectile->isCurvedPath) {
		Vector3F step;
		Gods98::Maths_Vector3DScale(&step, &projectile->dir, projectile->speed * elapsed);
		Gods98::Maths_Vector3DAdd(&projectile->currPos, &projectile->currPos, &step);
		Gods98::Container_SetPosition(cont, nullptr, Weapon_Inline_VecX(&projectile->currPos), Weapon_Inline_VecY(&projectile->currPos), Weapon_Inline_VecZ(&projectile->currPos));
		Gods98::Container_SetOrientation(cont, nullptr, Weapon_Inline_VecX(&projectile->dir), Weapon_Inline_VecY(&projectile->dir), Weapon_Inline_VecZ(&projectile->dir), 0.0f, 0.0f, -1.0f);
	}
	else {
		projectile->currDistance += projectile->speed * elapsed;
		LegoRR::BezierCurve_Interpolate(&projectile->curve, projectile->currDistance, &curvePoint);
		// Stock: dir scaled by curvePoint.x into a temporary whose z is curvePoint.y, then added to initialPos.
		Vector3F offset;
		Weapon_Inline_Vector3DScale(&offset, &projectile->dir, curvePoint.x);
		offset.z = curvePoint.y;
		Gods98::Maths_Vector3DAdd(&projectile->currPos, &projectile->initialPos, &offset);
		Gods98::Container_SetPosition(cont, nullptr, Weapon_Inline_VecX(&projectile->currPos), Weapon_Inline_VecY(&projectile->currPos), Weapon_Inline_VecZ(&projectile->currPos));
		// Direction through a subtracted local read as plain fields: VC5 then cross-jumps the
		// orientation pushes with the straight branch from the y push on, as stock does.
		Vector3F newDir;
		Gods98::Maths_Vector3DSubtract(&newDir, &projectile->currPos, lastPos);
		newDir.z *= 0.25f;
		Gods98::Container_SetOrientation(cont, nullptr, newDir.x, newDir.y, newDir.z, 0.0f, 0.0f, -1.0f);
	}

}

VC5_SYMPAD_Y(2, 791); // symbol counter after the Weapon_Projectile_UpdatePath vanilla body

// <LegoRR.exe @0046faf0>
bool32 __cdecl LegoRR::Weapon_Projectile_AddStraightPath(LegoObject* liveObj, const Vector3F* fromPos, const Vector3F* fromToDistance, sint32 weaponID, Weapon_KnownType knownWeapon)
{
	VC5_SYMPAD_Y(1, 796);
	if (knownWeapon == Weapon_KnownType_Laser) {
		// Drain crystals for pusher beam
		LegoObject_AddCrystalDischarge(liveObj, weaponID, 1.0f);
	}

	LegoObject_Type objType;
	LegoObject_ID objID;
	Weapon_GetObjectTypeAndID_ByKnownWeaponType(knownWeapon, (LegoObject_Type*)&objType, &objID);

	ObjectModel* objModel;
	if (Lego_GetObjectTypeModel(objType, objID, &objModel)) {

		const sint32 handle = Weapon_Projectile_GetNextAvailable();
		if (handle != -1) {
			Weapon_Projectile* projectile;
			weaponGlobs.projectileList[handle].isCurvedPath = false;
			projectile = &weaponGlobs.projectileList[handle];

			projectile->weaponID = weaponID;
			projectile->knownWeapon = knownWeapon;

			projectile->currPos = *fromPos;
			projectile->initialPos = *fromPos;
			projectile->speed = 5.0f;
			projectile->dir = *fromToDistance;
			Gods98::Maths_Vector3DNormalize(&projectile->dir);

			projectile->shooterObject = liveObj;
			projectile->unused_29c = 0;
			projectile->projectileObject = LegoObject_CreateInWorld(objModel, objType, objID, 0, fromPos->x, fromPos->y, 0.0f);

			// UpdatePath will assign projectile->lastPos
			Weapon_Projectile_UpdatePath(projectile, 0.0f);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0046fc70>
bool32 __cdecl LegoRR::Weapon_Projectile_AddCurvedPath(LegoObject* liveObj, const Vector3F* fromPos, const Vector3F* toPos, sint32 weaponID, Weapon_KnownType knownWeapon)
{

	LegoObject_Type objType;
	LegoObject_ID objID;
	ObjectModel* objModel;
	Point2F p0 = { 0.0f, 0.0f };
	Point2F p1 = { 1.0f, -1.3f };
	Point2F p3 = { 0.3f, 1.0f };
	Point2F p2;
	sint32 handle;
	Weapon_Projectile* projectile;
	real32 dist;

	Weapon_GetObjectTypeAndID_ByKnownWeaponType(knownWeapon, &objType, &objID);
	if (Lego_GetObjectTypeModel(objType, objID, &objModel)) {
		handle = Weapon_Projectile_GetNextAvailable();
		if (handle != -1) {
			projectile = &weaponGlobs.projectileList[handle];
			projectile->knownWeapon = knownWeapon;
			projectile->weaponID = weaponID;
			weaponGlobs.projectileList[handle].isCurvedPath = true;
			projectile->initialPos = *fromPos;
			projectile->currPos = *fromPos;
			Gods98::Maths_Vector3DSubtract(&projectile->dir, toPos, fromPos);
			Gods98::Maths_Vector3DNormalize(&projectile->dir);
			projectile->speed = 4.0f;

			dist = Gods98::Maths_Vector3DDistance(fromPos, toPos);
			p2.x = dist;
			p2.y = toPos->z - fromPos->z;
			BezierCurve_Vector2DChangeLength(&p1, dist * 0.2f);
			BezierCurve_Vector2DChangeLength(&p3, dist * 0.33333334f);
			BezierCurve_BuildPoints(&projectile->curve, &p0, &p1, &p2, &p3, BEZIERCURVE_MAXPOINTS);
			projectile->totalDistance = BezierCurve_UpdateDistances(&projectile->curve);
			projectile->currDistance = 0.0f;
			projectile->shooterObject = liveObj;
			projectile->unused_29c = 0;
			projectile->projectileObject = LegoObject_CreateInWorld(objModel, objType, objID, 0, fromPos->x, fromPos->y, 0.0f);
			Weapon_Projectile_UpdatePath(projectile, 0.0f);
			return true;
		}
	}
	return false;

}

VC5_SYMPAD_Y(1, 933);
// <LegoRR.exe @0046fef0>

void __cdecl LegoRR::Weapon_GetObjectTypeAndID_ByKnownWeaponType(Weapon_KnownType knownWeapon, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID)
{
	switch (knownWeapon) {
	case Weapon_KnownType_Laser:
		*objType = LegoObject_LaserShot;
		*objID = (LegoObject_ID)0;
		return;
	case Weapon_KnownType_Pusher:
		*objType = LegoObject_Pusher;
		*objID = (LegoObject_ID)0;
		return;
	case Weapon_KnownType_Freezer:
		*objType = LegoObject_Freezer;
		*objID = (LegoObject_ID)0;
		return;
	case Weapon_KnownType_Boulder:
		*objType = LegoObject_Boulder;
		*objID = (LegoObject_ID)0;
	}
}

// <LegoRR.exe @0046ff70>
sint32 __cdecl LegoRR::Weapon_Projectile_GetNextAvailable(void)
{
	for (uint32 i = 0; i < WEAPON_MAXPROJECTILES; i++) {
		if (weaponGlobs.projectileList[i].projectileObject == nullptr)
			return i;
	}
	return -1;
}

// <LegoRR.exe @0046ff90>
sint32 __cdecl LegoRR::Weapon_Lazer_GetNextAvailable(void)
{
	for (uint32 i = 0; i < WEAPON_MAXLAZERS; i++) {
		if (weaponGlobs.lazerList[i].innerMesh == nullptr)
			return i;
	}
	return -1;
}

// <LegoRR.exe @0046ffb0>

/// Stock 0x0046ffb0: block branch first (only when nothing was hit), foundObj tested three times,
/// ray end point inlined as dist*dir, terrain byte read inline. Declaration order sets the
/// dist*dir operand order. VC5_SYMPAD(3) restores the symbol-counter phase for later functions.
LegoRR::LegoObject* __cdecl LegoRR::Weapon_FireLazer(const Vector3F* fromPos, const Vector3F* dir, LegoObject* liveObj, real32 elapsed, real32 weaponRange, sint32 weaponID, real32 coef)
{
	LegoObject* foundObj = nullptr;
	Vector3F weaponDir;
	real32 weaponDist = 1.0f;
	Vector3F toPos;

	SFX_Random_PlaySound3DOnContainer(nullptr, SFX_Laser, false, false, fromPos);
	Gods98::Maths_Vector3DScale(&weaponDir, dir, weaponRange);
	Weapon_RayCast(fromPos, &weaponDir, &foundObj, &weaponDist, liveObj);

	Gods98::Maths_Vector3DAdd(&toPos, fromPos, Gods98::Maths_Vector3DScale(&weaponDir, &weaponDir, weaponDist));

	Weapon_Lazer_Add(LegoObject_GetActivityContainer(liveObj), fromPos, &toPos);

	if (foundObj == nullptr && weaponDist < 1.0f) {
		Effect_Spawn_BoulderExplode(&toPos);
		SFX_Random_PlaySound3DOnContainer(nullptr, SFX_LaserHit, false, false, &toPos);

		Point2I blockPos;
		Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), toPos.x, toPos.y, &blockPos.x, &blockPos.y);

		if (Level_Block_IsWall(blockPos.x, blockPos.y) && !Level_Block_IsImmovable(&blockPos) &&
			blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).terrain != Lego_SurfaceType_RechargeSeam)
		{
			real32 destroyTime = Weapon_GetWallDestroyTime(weaponID, (Lego_SurfaceType)blockValue(Lego_GetLevel(), blockPos.x, blockPos.y).terrain);
			if (Level_Block_Damage(blockPos.x, blockPos.y, destroyTime, elapsed)) {
				Level_DestroyWall(noinline(Lego_GetLevel)(), blockPos.x, blockPos.y, false);
			}
		}
		else if (Level_Block_IsPath(&blockPos)) {
			AITask_DoClearTypeAction(&blockPos, Message_ClearRemovePathComplete);
			Level_BlockUpdateSurface(Lego_GetLevel(), blockPos.x, blockPos.y, 0);
		}
	}
	else if (foundObj != nullptr) {
		Effect_Spawn_Particle(MISCOBJECT_LAZERHIT, &toPos, nullptr);
		SFX_Random_PlaySound3DOnContainer(nullptr, SFX_LaserHit, false, false, &toPos);
		if (foundObj != nullptr) {
			if (liveObj != nullptr && liveObj->type == LegoObject_MiniFigure) {
				Point2F hitDir;
				Gods98::Maths_Vector3DMake2D(&hitDir, dir);
				LegoObject_Hit(foundObj, &hitDir, true);
			}
			else {
				LegoObject_Hit(foundObj, nullptr, true);
			}
		}
	}

	LegoObject_AddCrystalDischarge(liveObj, weaponID, coef);
	return foundObj;
}
VC5_SYMPAD_Y(3, 1065);

// <LegoRR.exe @00470260>
bool32 __cdecl LegoRR::Weapon_LegoObject_TestCollision(LegoObject* liveObj, const Point2F* fromPos, const Point2F* faceDir, bool32 doTestCollision)
{
	if (StatsObject_GetStatsFlags1(liveObj) & STATS1_COLLBOX) {
		return Weapon_LegoObject_CollisionBox(liveObj, fromPos, faceDir, nullptr, doTestCollision);
	}
	else {
		return Weapon_LegoObject_CollisionRadius(liveObj, fromPos, faceDir, doTestCollision);
	}
}

// <LegoRR.exe @004702b0>

/// Stock 0x004702b0: container fetched first, fromPos/faceDir copied before the test, collision
/// box looked up for every corner value, corners transformed in place, edge abs recomputed.
bool32 __cdecl LegoRR::Weapon_LegoObject_CollisionBox(LegoObject* liveObj, const Point2F* fromPos, const Point2F* faceDir, OPTIONAL OUT Point2F* intersection, bool32 doTestCollision)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Point2F from = *fromPos;
	Point2F dir = *faceDir;
	if (doTestCollision && Weapon_LegoObject_IsBehind(liveObj, &from, &dir)) {
		return false;
	}

	Vector3F boxTransforms[4];
	boxTransforms[0].x = StatsObject_GetCollBox(liveObj)->width * -0.5f;
	boxTransforms[0].z = StatsObject_GetCollBox(liveObj)->height * 0.5f;
	boxTransforms[1].x = StatsObject_GetCollBox(liveObj)->width * 0.5f;
	boxTransforms[1].z = StatsObject_GetCollBox(liveObj)->height * 0.5f;
	boxTransforms[2].x = StatsObject_GetCollBox(liveObj)->width * 0.5f;
	boxTransforms[2].z = StatsObject_GetCollBox(liveObj)->height * -0.5f;
	boxTransforms[3].x = StatsObject_GetCollBox(liveObj)->width * -0.5f;
	boxTransforms[3].z = StatsObject_GetCollBox(liveObj)->height * -0.5f;
	boxTransforms[3].y = 0.0f;
	boxTransforms[2].y = 0.0f;
	boxTransforms[1].y = 0.0f;
	boxTransforms[0].y = 0.0f;

	Point2F boxPoints[5];
	uint32 i;
	for (i = 0; i < 4; i++) {
		Gods98::Container_Transform(cont, &boxTransforms[i], &boxTransforms[i]);
		Gods98::Maths_Vector3DMake2D(&boxPoints[i], &boxTransforms[i]);
	}
	boxPoints[4] = boxPoints[0];

	for (i = 0; i < 4; i++) {
		Point2F pointDiff;
		Gods98::Maths_Vector2DSubtract(&pointDiff, &boxPoints[i], &boxPoints[i + 1]);

		Point2F intersect;
		if (Gods98::Maths_Vector2DIntersection(&intersect, &from, &dir, &boxPoints[i], &pointDiff) != nullptr) {
			if (std::fabs(boxPoints[i].x - boxPoints[i + 1].x) > std::fabs(boxPoints[i].y - boxPoints[i + 1].y)) {
				if ((intersect.x > boxPoints[i].x && intersect.x < boxPoints[i + 1].x) ||
					(intersect.x < boxPoints[i].x && intersect.x > boxPoints[i + 1].x))
				{
					if (intersection) *intersection = intersect;
					return true;
				}
			}
			else {
				if ((intersect.y > boxPoints[i].y && intersect.y < boxPoints[i + 1].y) ||
					(intersect.y < boxPoints[i].y && intersect.y > boxPoints[i + 1].y))
				{
					if (intersection) *intersection = intersect;
					return true;
				}
			}
		}
	}
	return false;
}
VC5_SYMPAD_Y(1, 1208);

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(257, 1272);
bool32 __cdecl LegoRR::Weapon_LegoObject_CollisionRadius(LegoObject* liveObj, const Point2F* fromPos, const Point2F* faceDir, bool32 doTestCollision)
{
	Point2F testFromPos;
	Point2F testFaceDir;
	Point2F thisPos;
	Point2F testFromFacePos;
	Point2F collPos;
	real32 dist;

	testFromPos.x = fromPos->x;
	testFromPos.y = fromPos->y;
	testFaceDir.x = faceDir->x;
	testFaceDir.y = faceDir->y;

	if ((doTestCollision == 0) ||
	    (Weapon_LegoObject_IsBehind(liveObj, &testFromPos, &testFaceDir) == 0)) {
		testFromFacePos.x = testFaceDir.x + testFromPos.x;
		testFromFacePos.y = testFaceDir.y + testFromPos.y;

		LegoObject_GetPosition(liveObj, &thisPos.x, &thisPos.y);
		Collision_PointOnLine(&testFromPos, &testFromFacePos, &thisPos, &collPos);

		dist = (real32)sqrt((collPos.x - thisPos.x) * (collPos.x - thisPos.x) +
		                    (collPos.y - thisPos.y) * (collPos.y - thisPos.y));

		if (dist < StatsObject_GetCollRadius(liveObj)) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00470630>
bool32 __cdecl LegoRR::Weapon_LegoObject_IsBehind(LegoObject* liveObj, const Point2F* fromPos, const Point2F* faceDir)
{
	Point2F toPos;
	LegoObject_GetPosition(liveObj, &toPos.x, &toPos.y);

	Gods98::Maths_Vector2DSubtract(&toPos, &toPos, fromPos);
	return (Gods98::Maths_Vector2DDotProduct(&toPos, faceDir) < 0.0f);
}

// <LegoRR.exe @00470690>
void __cdecl LegoRR::Weapon_Lazer_Add(Gods98::Container* cont, const Vector3F* fromPos, const Vector3F* toPos)
{
	uint32 handle;

	handle = Weapon_Lazer_GetNextAvailable();
	if (handle != (uint32)-1) {
		weaponGlobs.lazerList[handle].innerMesh = Gods98::Mesh_CreateOnFrame(cont->activityFrame, nullptr, 0x4400, nullptr, Gods98::Mesh_Type::Norm);
		weaponGlobs.lazerList[handle].outerMesh = Gods98::Mesh_CreateOnFrame(cont->activityFrame, nullptr, 0x4400, nullptr, Gods98::Mesh_Type::Norm);

		Weapon_Lazer_InitMesh(weaponGlobs.lazerList[handle].innerMesh, 0.3f, fromPos, toPos, 0.6f, 0.6f, 0.6f, 1.0f);
		Weapon_Lazer_InitMesh(weaponGlobs.lazerList[handle].outerMesh, 1.0f, fromPos, toPos, 0.1f, 0.2f, 0.5f, 1.0f);

		weaponGlobs.lazerList[handle].cont = cont;
		weaponGlobs.lazerList[handle].timer = 5.0f;
	}
}

// <LegoRR.exe @00470760>

// No VC5_SYMPAD before this body: the `while (0) {}` below (3 parse-time symbols, 2 code-generation symbols)
// keeps the TU symbol counter and the $T/$L numbering of this and the later functions exactly as before
// (Weapon_RayHitWalls depends on it).
// Stock body: 64 texture coordinates, inline vector maths, octagon factor from sqrt(2.0).
// up is a plain Vector3F scaled by thickness after `up.x = 0.0f` (stock's immediate zero store with plain reads).
// The octagon vertices are up/side combinations with the k products written inline: VC5 turns the products and
// the negated up products into spill temporaries, as stock does. The volatile reads (same values) make VC5 load
// the left add operand first and add the spilled product from memory (stock's `fld left; fadd [product]`).
void __cdecl LegoRR::Weapon_Lazer_InitMesh(Gods98::Mesh* mesh, real32 thickness, const Vector3F* fromPos, const Vector3F* toPos, real32 red, real32 green, real32 blue, real32 alpha)
{
	real32 textCoords[64][2] = {
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
		{ 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }
	};
	uint32 faceData[48] = {
		 0,  1,  9,   9,  8,  0,   1,  2, 10,  10,  9,  1,
		 2,  3, 11,  11, 10,  2,   3,  4, 12,  12, 11,  3,
		 4,  5, 13,  13, 12,  4,   5,  6, 14,  14, 13,  5,
		 6,  7, 15,  15, 14,  6,   7,  0,  8,   8, 15,  7,
	};
	Vector3F dir, side;
	Vector3F up;
	Vector3F vertPoses[16], normals[8];
	real32 root2, k;
	sint32 groupID;
	uint32 i;

	Gods98::Maths_Vector3DSubtract(&dir, toPos, fromPos);
	Gods98::Maths_Vector3DNormalize(&dir);

	if (dir.y == 0.0f && dir.z == 0.0f) {
		up.z = 1.0f;
		up.y = 0.0f;
	} else if (dir.y == 0.0f) {
		up.y = 1.0f;
		up.z = 0.0f;
	} else {
		up.z = (real32)std::sqrt(1.0f / (((dir.z * dir.z) / (dir.y * dir.y)) + 1.0f));
		up.y = -((dir.z / dir.y) * up.z);
	}
	up.x = 0.0f;

	root2 = (real32)std::sqrt(2.0);
	side.x = (up.z * dir.y) - (up.y * dir.z);
	side.y = -(up.z * dir.x);
	side.z = up.y * dir.x;
	k = root2 / ((1.0f - (root2 * -0.5f)) * 2.0f);

	Gods98::Maths_Vector3DScale(&up, &up, thickness);
	Gods98::Maths_Vector3DScale(&side, &side, thickness);
	vertPoses[0].x = *(volatile real32*)&up.x + (side.x * k);
	vertPoses[0].y = *(volatile real32*)&up.y + (side.y * k);
	vertPoses[0].z = *(volatile real32*)&up.z + (side.z * k);
	vertPoses[1].x = *(volatile real32*)&side.x + (up.x * k);
	vertPoses[1].y = *(volatile real32*)&side.y + (up.y * k);
	vertPoses[1].z = *(volatile real32*)&side.z + (up.z * k);
	vertPoses[2].x = *(volatile real32*)&side.x + (up.x * -k);
	vertPoses[2].y = *(volatile real32*)&side.y + (up.y * -k);
	vertPoses[2].z = *(volatile real32*)&side.z + (up.z * -k);
	vertPoses[3].x = (side.x * k) - up.x;
	vertPoses[3].y = (side.y * k) - up.y;
	vertPoses[3].z = (side.z * k) - up.z;
	vertPoses[4].x = -up.x - (side.x * k);
	vertPoses[4].y = -up.y - (side.y * k);
	vertPoses[4].z = -up.z - (side.z * k);
	vertPoses[5].x = (up.x * -k) - side.x;
	vertPoses[5].y = (up.y * -k) - side.y;
	vertPoses[5].z = (up.z * -k) - side.z;
	vertPoses[6].x = (up.x * k) - side.x;
	while (0) {}
	vertPoses[6].y = (up.y * k) - side.y;
	vertPoses[6].z = (up.z * k) - side.z;
	vertPoses[7].x = up.x - (side.x * k);
	vertPoses[7].y = up.y - (side.y * k);
	vertPoses[7].z = up.z - (side.z * k);

	for (i = 0; i < 8; i++) {
		normals[i] = vertPoses[i];
		Gods98::Maths_Vector3DNormalize(&normals[i]);
		vertPoses[i + 8].x = *(volatile real32*)&toPos->x + vertPoses[i].x;
		vertPoses[i + 8].y = toPos->y + vertPoses[i].y;
		vertPoses[i + 8].z = toPos->z + vertPoses[i].z;
		vertPoses[i].x = *(volatile real32*)&fromPos->x + vertPoses[i].x;
		vertPoses[i].y = vertPoses[i].y + fromPos->y;
		vertPoses[i].z = vertPoses[i].z + fromPos->z;
	}

	groupID = Gods98::Mesh_AddGroup(mesh, 16, 16, 3, faceData);
	Gods98::Mesh_SetGroupColour(mesh, groupID, red, green, blue, Gods98::Mesh_Colour::Emissive);
	Gods98::Mesh_SetGroupMaterialValues(mesh, groupID, alpha, Gods98::Mesh_Colour::Alpha);
	Gods98::Mesh_SetVertices_SameNormal(mesh, groupID, 0, 16, vertPoses, normals, textCoords);
}

// <LegoRR.exe @004712c0>
LegoRR::WeaponsModel* __cdecl LegoRR::Weapon_LegoObject_GetWeaponsModel(LegoObject* liveObj)
{
	switch (liveObj->type) {
	case LegoObject_Vehicle:
		return &liveObj->vehicle->weapons;

	case LegoObject_Building:
		return &liveObj->building->weapons;

	default:
		return nullptr;
	}
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::Weapon_LegoObject_GetWeaponTimer(LegoObject* liveObj, uint32 frameNo)
{
	const WeaponsModel* weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
	return weapons->timers[frameNo];
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Weapon_LegoObject_SetWeaponTimer(LegoObject* liveObj, real32 timer, uint32 frameNo)
{
	WeaponsModel* weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
	weapons->timers[frameNo] = timer;
}

// Only Z value of the two vector parameters is used.
// <LegoRR.exe @00471330>
bool32 __cdecl LegoRR::Weapon_RayZInHeightRange(const Vector3F* vectorPos, const Vector3F* vectorScaled, real32 minZ, real32 maxZ, real32 scalar)
{
	const real32 scaledZ = vectorPos->z + vectorScaled->z * scalar;
	return (scaledZ <= maxZ && scaledZ >= maxZ - minZ);
}

// DATA: SearchWeapons18_2*
// <LegoRR.exe @00471370>

bool32 __cdecl LegoRR::Weapon_Callback_RayHitObject(LegoObject* liveObj, void* pSearch)
{
	SearchWeapons18_2* search = (SearchWeapons18_2*)pSearch;

	Point2F searchFromPos;
	Point2F searchDistance;
	Gods98::Maths_Vector3DMake2D(&searchFromPos, search->fromPos);
	Gods98::Maths_Vector3DMake2D(&searchDistance, search->fromToDistance);

	const real32 length1 = Gods98::Maths_Vector2DModulus(&searchDistance);

	const real32 EPSILON = 0.00001f; // 1e-05f

	if (liveObj != search->ignoreObject && (length1 <= -EPSILON || length1 >= EPSILON)) { // ~!= 0

		Point2F thisPos;
		LegoObject_GetPosition(liveObj, &thisPos.x, &thisPos.y);

		const real32 worldZ = Map3D_GetWorldZ(noinline(Lego_GetMap)(), thisPos.x, thisPos.y);

		Point2F collPos;
		Collision_PointOnLineRay(&searchFromPos, &searchDistance, &thisPos, &collPos);

		// Stock: the offset goes through Maths_Vector2DSubtract and its length through Maths_Vector2DModulus
		// (explicit dx/dy schedule the post-call `add esp` one fmulp early; Maths_Vector2DDistance is worse).
		Point2F delta;
		Gods98::Maths_Vector2DSubtract(&delta, &collPos, &thisPos);
		const real32 dist = Gods98::Maths_Vector2DModulus(&delta);
		if (dist <= StatsObject_GetCollRadius(liveObj)) {

			Point2F collOffset;
			Gods98::Maths_Vector2DSubtract(&collOffset, &collPos, &searchFromPos);
			const real32 length2 = Gods98::Maths_Vector2DModulus(&collOffset);
			if (length2 > -EPSILON && length2 < EPSILON) { // ~== 0
				if (Weapon_RayZInHeightRange(search->fromPos, search->fromToDistance, StatsObject_GetCollHeight(liveObj), worldZ, 0.0f)) {
					search->foundObject = liveObj;
					search->hitFraction = 0.0f;
					search->success = true;
					return false;
				}
			}

			real32 fScalar = length2 / length1; // unparenthesised: the parenthesised form stores fScalar before fnstsw
			if ((searchDistance.x <= -EPSILON || searchDistance.x >= EPSILON) || (collOffset.x <= -EPSILON || collOffset.x >= EPSILON)) {
				if (searchDistance.x / collOffset.x < 0.0f) fScalar *= -1.0f;
			}
			else if ((searchDistance.y <= -EPSILON || searchDistance.y >= EPSILON) || (collOffset.y <= -EPSILON || collOffset.y >= EPSILON)) {
				if (searchDistance.y / collOffset.y < 0.0f) fScalar *= -1.0f;
			}
			else {
				return false;
			}

			if (fScalar > 0.0f && fScalar < search->hitFraction) {
				if (Weapon_RayZInHeightRange(search->fromPos, search->fromToDistance, StatsObject_GetCollHeight(liveObj), worldZ, fScalar)) {
					search->foundObject = liveObj;
					search->hitFraction = fScalar;
					search->success = true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00471630>

void __cdecl LegoRR::Weapon_RayHitWalls(SearchWeapons18_2* search)
{
	Vector3F rayEnd;
	uint32 bx1, by1, bx2, by2;
	uint32 bx, by;

	noinline(Lego_GetMap)();
	noinline(Lego_GetMap)();

	Gods98::Maths_Vector3DAdd(&rayEnd, search->fromToDistance, search->fromPos);

	if (!Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), search->fromPos->x, search->fromPos->y, (sint32*)&bx1, (sint32*)&by1)) {
		if (bx1 >= noinline(Lego_GetMap)()->blockWidth) bx1 = noinline(Lego_GetMap)()->blockWidth - 1;
		if (by1 >= noinline(Lego_GetMap)()->blockHeight) by1 = noinline(Lego_GetMap)()->blockHeight - 1;
	}

	if (!Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), rayEnd.x, rayEnd.y, (sint32*)&bx2, (sint32*)&by2)) {
		if (bx2 >= noinline(Lego_GetMap)()->blockWidth) bx2 = noinline(Lego_GetMap)()->blockWidth - 1;
		if (by2 >= noinline(Lego_GetMap)()->blockHeight) by2 = noinline(Lego_GetMap)()->blockHeight - 1;
	}

	if (bx1 > bx2) {
		uint32 t = bx2;
		bx2 = bx1;
		bx1 = t;
	}
	if (by1 > by2) {
		uint32 t = by2;
		by2 = by1;
		by1 = t;
	}

	for (bx = bx1; bx <= bx2; bx++) {
		for (by = by1; by <= by2; by++) {
			if (Map3D_RayBlockIntersection(noinline(Lego_GetMap)(), bx, by, search->fromPos, search->fromToDistance, &rayEnd)) {
				Vector3F diff;
				Gods98::Maths_Vector3DSubtract(&diff, &rayEnd, search->fromPos);
				real32 fScalar = Gods98::Maths_Vector3DModulus(&diff) / Gods98::Maths_Vector3DModulus(search->fromToDistance);
				if (fScalar < search->hitFraction) {
					search->hitFraction = fScalar;
					search->success = true;
					search->foundObject = nullptr;
				}
			}
		}
	}
}

// <LegoRR.exe: no separate copy>

bool32 __cdecl LegoRR::Weapon_RayCast(const Vector3F* vecCector, const Vector3F* vecDistance, OUT LegoObject** liveObj, IN OUT real32* float_4, OPTIONAL LegoObject* ignoreObj)
{
	SearchWeapons18_2 search;

	search.foundObject = nullptr;
	search.hitFraction = *float_4;
	search.fromPos = vecCector;
	search.fromToDistance = vecDistance;
	search.success = false;
	search.ignoreObject = ignoreObj;

	LegoObject_RunThroughListsSkipUpgradeParts(Weapon_Callback_RayHitObject, &search);

	Weapon_RayHitWalls(&search);

	*float_4 = search.hitFraction;
	*liveObj = search.foundObject;
	return search.success;
}

// <LegoRR.exe @004718d0>
bool32 __cdecl LegoRR::Weapon_LegoObject_IsLineOfSightBlocked(LegoObject* liveObj, LegoObject* otherObj)
{
	real32 scalar = 1.0f;
	Vector3F collCenter1;
	Vector3F collCenter2;
	Weapon_LegoObject_GetCollCenterPosition(liveObj, &collCenter1);
	Weapon_LegoObject_GetCollCenterPosition(otherObj, &collCenter2);

	Vector3F collDiff;
	Gods98::Maths_Vector3DSubtract(&collDiff, &collCenter2, &collCenter1);

	LegoObject* foundObj;
	bool32 success = Weapon_RayCast(&collCenter1, &collDiff, &foundObj, &scalar, liveObj);
	return (success && foundObj != otherObj);
}

// <LegoRR.exe @00471960>
bool32 __cdecl LegoRR::Weapon_LegoObject_IsWallBetween(LegoObject* liveObj, LegoObject* otherObj)
{
	Vector3F collCenter1;
	Vector3F collCenter2;
	Vector3F collDiff;
	SearchWeapons18_2 search;

	search.foundObject = nullptr;
	search.hitFraction = 1.0f;
	search.fromPos = &collCenter1;
	search.fromToDistance = &collDiff;
	search.success = false;
	search.ignoreObject = nullptr;

	if (Gods98::Config_GetBoolValue(weaponGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, noinline(Lego_GetLevel)()->name, "SeeThroughWalls", 0)) != BOOL3_FALSE) {
		return false;
	}

	Weapon_LegoObject_GetCollCenterPosition(liveObj, &collCenter1);
	Weapon_LegoObject_GetCollCenterPosition(otherObj, &collCenter2);

	Gods98::Maths_Vector3DSubtract(&collDiff, &collCenter2, &collCenter1);

	Weapon_RayHitWalls(&search);
	return search.success;
}

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Weapon_GetFireNull(const WeaponsModel* weapons, uint32 frameNo, uint32 pairNo)
{
	return weapons->fireNullPairs[frameNo][pairNo];
}

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Weapon_GetXPivotNull(const WeaponsModel* weapons, uint32 frameNo)
{
	return weapons->xPivotNulls[frameNo];
}

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Weapon_GetYPivotNull(const WeaponsModel* weapons, uint32 frameNo)
{
	return weapons->yPivotNulls[frameNo];
}

// 400 pad symbols: the symbol-counter phase decides whether VC5 emits the inline Maths_Vector3DNormalize below in
// stock's "memory form" (fst/fdivr/fst/fld) or the register form; 376-431 is the clean window.
VC5_SYMPAD_Y(128, 901160); VC5_SYMPAD_Y(128, 951160); VC5_SYMPAD_Y(128, 1001160); VC5_SYMPAD_Y(16, 1051160);


// targetWorldPos is required if assignTarget is true.
// <LegoRR.exe @00471a60>
void __cdecl LegoRR::Weapon_PivotTracker(WeaponsModel* weapons, OPTIONAL const Vector3F* targetWorldPos, real32 elapsed, bool32 assignTarget, uint32 frameNo)
{

	// Stock body: the time scalar is computed before the target subtraction, the new fire
	// direction's z is clamped to pivotMaxZ, and the orientation floats are passed through
	// inline accessors (FPU pushes).
	// targetDirection's length is written out with parenthesised products (as in Maths_Vector3DModulus) into
	// a real32 local, and the time scalar is kept in a real64 local and narrowed at the Scale call: together
	// these give stock's x87 schedule for both normalises (fd.x*timeScalar after the divide, no kept copy of
	// the length, two spilled copies in the fire-direction normalise).
	if (assignTarget) {
		weapons->targetWorldPos[frameNo] = *targetWorldPos;
	}

	Gods98::Container* xPivotNull = Weapon_GetXPivotNull(weapons, frameNo);

	if (xPivotNull != nullptr && elapsed > 0.00001f) {
		Vector3F pivotPos;
		Vector3F targetDirection;
		Gods98::Container_GetPosition(xPivotNull, nullptr, &pivotPos);

		const real64 timeScalar = 5.0f / elapsed;
		Gods98::Maths_Vector3DSubtract(&targetDirection, &weapons->targetWorldPos[frameNo], &pivotPos);
		const real32 len = std::sqrt((targetDirection.x*targetDirection.x) + (targetDirection.y*targetDirection.y) + (targetDirection.z*targetDirection.z));
		Gods98::Maths_Vector3DScale(&targetDirection, &targetDirection, 1.0f / len);

		Gods98::Maths_Vector3DScale(&weapons->fireDirections[frameNo], &weapons->fireDirections[frameNo], timeScalar);
		Gods98::Maths_Vector3DAdd(&weapons->fireDirections[frameNo], &weapons->fireDirections[frameNo], &targetDirection);
		Gods98::Maths_Vector3DNormalize(&weapons->fireDirections[frameNo]);

		if (weapons->fireDirections[frameNo].z > weapons->pivotMaxZ) {
			weapons->fireDirections[frameNo].z = weapons->pivotMaxZ;
		}

		Gods98::Container* yPivotNull = Weapon_GetYPivotNull(weapons, frameNo);
		if (yPivotNull != nullptr) {
			Gods98::Container_SetOrientation(yPivotNull, nullptr,
											 Weapon_Inline_VecX(&weapons->fireDirections[frameNo]), Weapon_Inline_VecY(&weapons->fireDirections[frameNo]), 0.0f,
											 0.0f, 0.0f, -1.0f);
		}
		Gods98::Container_SetOrientation(xPivotNull, nullptr,
										 Weapon_Inline_VecX(&weapons->fireDirections[frameNo]), Weapon_Inline_VecY(&weapons->fireDirections[frameNo]), Weapon_Inline_VecZ(&weapons->fireDirections[frameNo]),
										 0.0f, 0.0f, -1.0f);
	}

}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Weapon_GetFireDirection(const WeaponsModel* weapons, OUT Vector3F* dir, uint32 frameNo)
{
	*dir = weapons->fireDirections[frameNo];
}

// <LegoRR.exe @00471ca0>
bool32 __cdecl LegoRR::Weapon_LegoObject_GetCollCenterPosition(LegoObject* liveObj, OUT Vector3F* vector)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	Gods98::Container_GetPosition(cont, nullptr, vector);

	vector->z -= StatsObject_GetCollHeight(liveObj) / 2.0f; // Raise Z to center of collision box.
	return true;
}

// <LegoRR.exe @00471ce0>
bool32 __cdecl LegoRR::Weapon_LegoObject_IsActiveWithTracker(LegoObject* liveObj)
{
	StatsFlags2 sflags2;
	BOOL isActive;

	sflags2 = StatsObject_GetStatsFlags2(liveObj);
	if ((sflags2 & STATS2_TRACKER) != STATS2_NONE) {
		isActive = LegoObject_IsActive(liveObj, (uint)(liveObj->type != LegoObject_Building));
		if (isActive != 0) {
			return TRUE;
		}
	}
	return FALSE;
}

// <LegoRR.exe @00471d20>

/// Stock 0x00471d20: weapons model re-fetched at every use, crystal check wraps the pair body
/// (no break), fire direction read only for the first pair, coef assigned inside its test.
bool32 __cdecl LegoRR::Weapon_LegoObject_UpdateSelectedTracker(LegoObject* liveObj, real32 elapsed, uint32 frameNo)
{
	Vector3F mouseWorldPos;
	noinline(Lego_GetMouseWorldPosition)(&mouseWorldPos);
	Weapon_PivotTracker(Weapon_LegoObject_GetWeaponsModel(liveObj), &mouseWorldPos, elapsed, true, frameNo);

	if (Gods98::noinline(mslb)() && (legoGlobs.flags2 & GAME2_MOUSE_INSIDEGAMEVIEW) &&
		Weapon_LegoObject_GetWeaponTimer(liveObj, frameNo) <= 0.0f)
	{
		LegoObject* selectedObj;
		if (!LegoObject_DoPickSphereSelection(Gods98::noinline(msx)(), Gods98::noinline(msy)(), &selectedObj) || selectedObj != liveObj) {
			for (uint32 pairNo = 0; pairNo < WEAPON_MAXFIRES; pairNo++) {
				if (Level_GetCrystalCount(true) != 0) {
					Gods98::Container* fireNull = Weapon_GetFireNull(Weapon_LegoObject_GetWeaponsModel(liveObj), frameNo, pairNo);
					if (fireNull == nullptr)
						return true;

					uint32 weaponID = Weapon_GetWeaponIDByName(Weapon_LegoObject_GetWeaponsModel(liveObj)->weaponParts[frameNo]->weaponName);
					real32 weaponRange = Weapon_GetWeaponRange(weaponID);
					real32 coef;
					if ((coef = StatsObject_GetFunctionCoef(liveObj)) == 0.0f) coef = 1.0f;

					Vector3F fireDir;
					if (pairNo == 0) {
						Weapon_LegoObject_SetWeaponTimer(liveObj, Weapon_GetRechargeTime(weaponID), frameNo);
						Weapon_GetFireDirection(Weapon_LegoObject_GetWeaponsModel(liveObj), &fireDir, frameNo);
						Lego_SetPointerSFX(PointerSFX_Okay);
					}

					Vector3F firePos;
					Gods98::Container_GetPosition(fireNull, nullptr, &firePos);

					LegoObject* projectileObj = Weapon_FireLazer(&firePos, &fireDir, liveObj, elapsed, weaponRange, weaponID, coef);
					if (projectileObj != nullptr) {
						Point2F fireDir2D;
						Gods98::Maths_Vector3DMake2D(&fireDir2D, &fireDir);
						Weapon_GenericDamageObject(projectileObj, weaponID, true, 0.0f, &fireDir2D);
						liveObj->projectileObject = projectileObj;
					}
				}
			}
		}
	}
	return true;
}

// <LegoRR.exe @00471f00>

bool32 __cdecl LegoRR::Weapon_LegoObject_UpdateUnselectedTracker(LegoObject* liveObj, real32 elapsed, uint32 frameNo)
{
	Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
	if (cont != nullptr) {
		Vector3F wPos, up, dir;
		Vector3F newVector68;
		Gods98::Container_GetOrientation(cont, nullptr, &dir, &up);
		Gods98::Container_GetPosition(cont, nullptr, &wPos);
		
		dir.x = dir.x * 10000.0f;
		dir.y = dir.y * 10000.0f;
		dir.z = dir.z * 10000.0f;
		
		newVector68.x = dir.x + wPos.x;
		newVector68.y = dir.y + wPos.y;
		newVector68.z = dir.z + wPos.z;
		
		Weapon_PivotTracker(Weapon_LegoObject_GetWeaponsModel(liveObj), &newVector68, elapsed, true, frameNo);
	}
	return true;
}

// <LegoRR.exe @00471fc0>
bool32 __cdecl LegoRR::Weapon_LegoObject_UpdateTracker(LegoObject* liveObj, real32 elapsed)
{
	uint32 frameNo;
	WeaponsModel* weapons;

	if ((liveObj->flags4 & LIVEOBJ4_LASERTRACKERMODE) != LIVEOBJ4_NONE) {
		frameNo = 0;
		weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
		if (weapons->weaponCount > 0) {
			do {
				Weapon_LegoObject_UpdateSelectedTracker(liveObj, elapsed, frameNo);
				frameNo = frameNo + 1;
				weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
			} while (frameNo < weapons->weaponCount);
		}
	}
	else {
		frameNo = 0;
		weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
		if (weapons->weaponCount > 0) {
			do {
				Weapon_LegoObject_UpdateUnselectedTracker(liveObj, elapsed, frameNo);
				frameNo = frameNo + 1;
				weapons = Weapon_LegoObject_GetWeaponsModel(liveObj);
			} while (frameNo < weapons->weaponCount);
		}
	}
	return true;
}

// <LegoRR.exe @00472060>
bool32 __cdecl LegoRR::Weapon_Callback_RemoveProjectileReference(LegoObject* liveObj, LegoObject* projectileObj)
{
	if (liveObj->projectileObject == projectileObj) {
		liveObj->projectileObject = nullptr;
	}
	return false;
}

// <LegoRR.exe @00472080>

bool32 __cdecl LegoRR::Weapon_LegoObject_WithinWeaponRange(LegoObject* liveObj, LegoObject* otherObj)
{
	Weapon_KnownType knownWeaponType = LegoObject_GetEquippedBeam(liveObj);

	if (liveObj != nullptr && otherObj != nullptr && knownWeaponType != Weapon_KnownType_None) {
		real32 weaponRange = Weapon_GetWeaponRange(knownWeaponType);
		Vector3F thisPos, otherPos;
		Weapon_LegoObject_GetCollCenterPosition(liveObj, &thisPos);
		Weapon_LegoObject_GetCollCenterPosition(otherObj, &otherPos);

		Gods98::Maths_Vector3DSubtract(&otherPos, &otherPos, &thisPos);
		if (Gods98::Maths_Vector3DModulus(&otherPos) < weaponRange) {
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00472130>

bool32 __cdecl LegoRR::Weapon_LegoObject_WithinAwarenessRange(LegoObject* liveObj, LegoObject* otherObj)
{
	Weapon_KnownType weaponType;
	real32 awarenessRange;
	Vector3F thisPos, otherPos;

	weaponType = LegoObject_GetEquippedBeam(liveObj);
	if (liveObj != nullptr && otherObj != nullptr && weaponType != Weapon_KnownType_None) {
		awarenessRange = StatsObject_GetAwarenessRange(liveObj);
		Weapon_LegoObject_GetCollCenterPosition(liveObj, &thisPos);
		Weapon_LegoObject_GetCollCenterPosition(otherObj, &otherPos);

		Gods98::Maths_Vector3DSubtract(&otherPos, &otherPos, &thisPos);
		if (Gods98::Maths_Vector3DModulus(&otherPos) < awarenessRange) {
			return TRUE;
		}
	}
	return FALSE;
}

#pragma endregion
