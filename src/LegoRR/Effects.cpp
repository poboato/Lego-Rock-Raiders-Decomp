// Effects.cpp : 
//

#include "../Gods98/Utils.h"

#include "LegoObject.h"
#include "ElectricFence.h"
#include "Lego.h"
#include "Effects.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// The completed-rock-fall arrays are two globals of their own, right before effectGlobs: the disc exe
// addresses them separately. As struct members VC5 merges the two stores in Effect_UpdateAll into one
// walking pointer; as separate globals it indexes each by the counter, as the disc exe does.
// <LegoRR.exe @004c7180>
__declspec(selectany) RockFallType effect_rockFallCompletedTypes[(uint32)ROCKFALL_TYPE_COUNT * EFFECT_ROCKFALL_MAXCONTAINERS] = { 0 };
// <LegoRR.exe @004c71b0>
__declspec(selectany) uint32 effect_rockFallCompletedIndexes[(uint32)ROCKFALL_TYPE_COUNT * EFFECT_ROCKFALL_MAXCONTAINERS] = { 0 };
// <LegoRR.exe @004c71e0>
Effect_Globs effectGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define MiscObjects_ID(...) Config_ID(gameName, "MiscObjects", __VA_ARGS__ )

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040bdc0>
void __cdecl LegoRR::Effect_StopAll(void)
{
	uint32* dummy; // one local for both outputs, as in the original

	Effect_UpdateAll(10000.0, (RockFallType**)&dummy, &dummy);
}

// <LegoRR.exe @0040bde0>
void __cdecl LegoRR::Effect_Spawn_BoulderExplode_AtSimpleObject(LegoObject* simpleObj)
{
	Vector3F wPos;

	Gods98::Container_GetPosition(simpleObj->other, nullptr, &wPos);
	Effect_Spawn_BoulderExplode(&wPos);

}

namespace LegoRR {
static __inline real32 Effect_Inline_Y(const Vector3F* v) { return v->y; }
static __inline real32 Effect_Inline_Z(const Vector3F* v) { return v->z; }
}

// <LegoRR.exe @0040be10>
void __cdecl LegoRR::Effect_Spawn_BoulderExplode(const Vector3F* wPos)
{
	for (uint32 i = 0; i < EFFECT_BOULDEREXPLODE_MAXCONTAINERS; i++) {
		if (effectGlobs.boulderExplodeContTable[i] == nullptr) {

			// Stock clones inside each branch (the pushes differ, the call and the store are shared).
			Gods98::Container* cont;
			if (noinline(Lego_GetLevel)()->BoulderAnimation == TEXTURES_ICE) {
				cont = Gods98::Container_Clone(legoGlobs.contBoulderExplodeIce);
			}
			else {
				cont = Gods98::Container_Clone(legoGlobs.contBoulderExplode);
			}
			effectGlobs.boulderExplodeContTable[i] = cont;

			Gods98::Container_SetAnimationTime(effectGlobs.boulderExplodeContTable[i], 0.0f);

			Gods98::Container_SetPosition(effectGlobs.boulderExplodeContTable[i], nullptr, wPos->x, Effect_Inline_Y(wPos), Effect_Inline_Z(wPos));

			Gods98::Container_SetOrientation(effectGlobs.boulderExplodeContTable[i], nullptr, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
			break;
		}
	}
}

// <LegoRR.exe @0040beb0>

void __cdecl LegoRR::Effect_Spawn_SmashPath(OPTIONAL LegoObject* liveObj, OPTIONAL const Vector3F* wPos)
{
	Vector3F effectPos;
	if (!(liveObj == nullptr)) {
		Gods98::Container* cont = LegoObject_GetActivityContainer(liveObj);
		Gods98::Container_GetPosition(cont, nullptr, &effectPos);
	} else {
		effectPos = *wPos;
	}

	for (Gods98::Container** ptr = effectGlobs.smashPathContTable; ptr < &effectGlobs.smashPathContTable[EFFECT_SMASHPATH_MAXCONTAINERS]; ptr++) {
		if (*ptr == nullptr) {
			*ptr = Gods98::Container_Clone(legoGlobs.contSmashPath);
			Gods98::Container_SetAnimationTime(*ptr, 0.0f);
			Gods98::Container_SetPosition(*ptr, nullptr, effectPos.x, effectPos.y, effectPos.z);
			Gods98::Container_SetOrientation(*ptr, nullptr, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
		}
	}
}

// <LegoRR.exe @0040bf70>
bool32 __cdecl LegoRR::Effect_FindRockFallStyle(const char* name, OUT uint32* index)
{
	for (uint32 i = 0; i < effectGlobs.rockFallStyleCount; i++) {
		if (::_stricmp(effectGlobs.rockFallStyleName[i], name) == 0) {
			*index = i;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0040bfc0>
void __cdecl LegoRR::Effect_SetRockFallStyle(uint32 rockFallStyleIndex)
{
	effectGlobs.rockFallStyleIndex = rockFallStyleIndex;
}

// <LegoRR.exe @0040bfd0>

void __cdecl LegoRR::Effect_Load_RockFallStylesAll(const Gods98::Config* config, const char* gameName, Gods98::Container* contRoot)
{
	const Gods98::Config* item = Gods98::Config_FindArray(config, Config_ID(gameName, "RockFallStyles"));

	while (item != nullptr) {
		char* stringParts[10];
		char buff[1024];

		effectGlobs.rockFallStyleName[effectGlobs.rockFallStyleCount] = Gods98::Util_StrCpy(Gods98::Config_GetItemName(item));

		std::strcpy(buff, Gods98::Config_GetDataString(item));

		uint32 argc = Gods98::Util_Tokenise(buff, stringParts, ",");
		uint32 i = 1;
		if (i < argc) {
			uint32 typeIdx = 1;
			do {
				Effect_Load_RockFallStyle(contRoot, stringParts[typeIdx], effectGlobs.rockFallStyleCount, (RockFallType)(typeIdx - 1), stringParts[0]);
				i++;
				typeIdx = i & 0xffff;
			} while (typeIdx < argc);
		}
		effectGlobs.rockFallStyleCount++;
		item = Gods98::Config_GetNextItem(item);
	}
}

// <LegoRR.exe @0040c0d0>

bool32 __cdecl LegoRR::Effect_Load_RockFallStyle(Gods98::Container* contRoot, const char* filename, uint32 rockFallStyle, RockFallType rockFallType, const char* tumbleNullName)
{
	EffectRockFall* rockFall = &effectGlobs.rockFallEffects[rockFallStyle][rockFallType];

	rockFall->cont = Gods98::Container_Load(contRoot, filename, CONTAINER_LWSSTRING, true);
	if (rockFall->cont == nullptr) {
		rockFall->cont = Gods98::Container_Load(contRoot, filename, CONTAINER_ANIMSTRING, true);
	}

	if (rockFall->cont != nullptr) {
		Gods98::Container_Hide(rockFall->cont, true);

		for (uint32 i = 0; i < EFFECT_ROCKFALL_MAXCONTAINERS; i++) {
			rockFall->contTable[i] = Gods98::Container_Clone(rockFall->cont);
			rockFall->finishedTable[i] = true;
			rockFall->tumbleNullUsedTable[i] = 0x0;
			Gods98::Container_Hide(rockFall->contTable[i], true);
		}

		const char* partName = Gods98::Container_FormatPartName(rockFall->cont, tumbleNullName, nullptr);
		Gods98::Container_SearchTree(rockFall->cont, partName, Gods98::Container_SearchMode::MatchCount, &rockFallStyle);
		rockFall->tumbleNullFrames = rockFallStyle;

		rockFall->tumbleNullName = (char*)tumbleNullName;

		return true;
	}
	return false;
}

// <LegoRR.exe @0040c1b0>
bool32 __cdecl LegoRR::Effect_Load_ElectricFenceBeam(Gods98::Container* contRoot, const char* filename, bool32 longBeam)
{
	EffectElectricFenceBeam* efenceBeam = &effectGlobs.efenceEffects[longBeam];

	efenceBeam->cont = Gods98::Container_Load(contRoot, filename, CONTAINER_LWSSTRING, true);
	if (efenceBeam->cont != nullptr) {
		Gods98::Container_Hide(efenceBeam->cont, true);

		for (uint32 i = 0; i < EFFECT_ELECTRICFENCE_MAXCONTAINERS; i++) {
			efenceBeam->contTable[i] = Gods98::Container_Clone(efenceBeam->cont);
			efenceBeam->finishedTable[i] = true;
			Gods98::Container_Hide(efenceBeam->contTable[i], true);
		}
		return true;
	}
	return false;
}

// <LegoRR.exe @0040c230>
bool32 __cdecl LegoRR::Effect_Spawn_RockFall(RockFallType rockFallType, sint32 bx, sint32 by, real32 xPos, real32 yPos, real32 zPos, real32 xDir, real32 yDir)
{
	uint32 i;
	EffectRockFall* rockFall;

	rockFall = &effectGlobs.rockFallEffects[effectGlobs.rockFallStyleIndex][rockFallType];

	i = 0;
	while (i < 4 && rockFall->finishedTable[i] == 0) {
		i = i + 1;
	}

	if (i < 4) {
		Gods98::Container_Hide(rockFall->contTable[i], false);
		Gods98::Container_SetAnimationTime(rockFall->contTable[i], 0.0f);
		Gods98::Container_SetPosition(rockFall->contTable[i], nullptr, xPos, yPos, zPos);
		Gods98::Container_SetOrientation(rockFall->contTable[i], nullptr, xDir, yDir, 0.0f, 0.0f, 0.0f, -1.0f);
		rockFall->xBlockPosTable[i] = bx;
		rockFall->yBlockPosTable[i] = by;
		rockFall->finishedTable[i] = 0;
		return true;
	}
	return false;
}

// <LegoRR.exe @0040c2f0>
bool32 __cdecl LegoRR::Effect_Spawn_ElectricFenceBeam(bool32 longBeam, real32 xPos, real32 yPos, real32 zPos, real32 xDir, real32 yDir, real32 zDir)
{
	uint32 i;
	EffectElectricFenceBeam* efenceBeam;
	
	efenceBeam = &effectGlobs.efenceEffects[longBeam];
	
	i = 0;
	while (i < 30 && efenceBeam->finishedTable[i] == 0) {
		i = i + 1;
	}
	
	if (i < 30) {
		Gods98::Container_Hide(efenceBeam->contTable[i], FALSE);
		Gods98::Container_SetAnimationTime(efenceBeam->contTable[i], 0.0f);
		Gods98::Container_SetPosition(efenceBeam->contTable[i], nullptr, xPos, yPos, zPos);
		Gods98::Container_SetOrientation(efenceBeam->contTable[i], nullptr, xDir, yDir, zDir, 0.0f, 0.0f, -1.0f);
		efenceBeam->finishedTable[i] = 0;
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @0040c3a0>

// Stock body: counter zeroed before the update calls, containers re-read from the tables
// (no cont locals), and no cont null check on the electric fence types.
uint32 __cdecl LegoRR::Effect_UpdateAll(real32 elapsedWorld, OUT RockFallType** rockFallTypes, OUT uint32** rockFallIndexes)
{
	sint32 rockFallsFinished = 0;
	uint32 type, i;

	Effect_Update_Explosion(elapsedWorld);
	Effect_Update_BoulderExplode(elapsedWorld);
	Effect_Update_SmashPath(elapsedWorld);
	Effect_Update_MiscEffectsAll(elapsedWorld);

	for (type = 0; type < (uint32)ROCKFALL_TYPE_COUNT; type++) {
		EffectRockFall* rockFall = &effectGlobs.rockFallEffects[effectGlobs.rockFallStyleIndex][type];
		if (rockFall->cont != nullptr) {
			for (i = 0; i < EFFECT_ROCKFALL_MAXCONTAINERS; i++) {
				if (!rockFall->finishedTable[i]) {
					if (Gods98::Container_MoveAnimation(rockFall->contTable[i], elapsedWorld) > 0.0f) {
						Gods98::Container_Hide(rockFall->contTable[i], true);
						rockFall->finishedTable[i] = true;
						rockFall->tumbleNullUsedTable[i] = 0x0;
						effect_rockFallCompletedTypes[rockFallsFinished] = (RockFallType)type;
						effect_rockFallCompletedIndexes[rockFallsFinished++] = i;
					}
				}
			}
		}
	}
	*rockFallTypes = effect_rockFallCompletedTypes;
	*rockFallIndexes = effect_rockFallCompletedIndexes;

	for (type = 0; type < EFFECT_ELECTRICFENCE_MAXTYPES; type++) {
		for (i = 0; i < EFFECT_ELECTRICFENCE_MAXCONTAINERS; i++) {
			if (!effectGlobs.efenceEffects[type].finishedTable[i]) {
				if (Gods98::Container_MoveAnimation(effectGlobs.efenceEffects[type].contTable[i], elapsedWorld) > 0.0f) {
					Gods98::Container_Hide(effectGlobs.efenceEffects[type].contTable[i], true);
					effectGlobs.efenceEffects[type].finishedTable[i] = true;
				}
			}
		}
	}

	return rockFallsFinished;
}

// <LegoRR.exe @0040c4d0>
void __cdecl LegoRR::Effect_Update_BoulderExplode(real32 elapsedWorld)
{
	for (uint32 i = 0; i < EFFECT_BOULDEREXPLODE_MAXCONTAINERS; i++) {
		if (effectGlobs.boulderExplodeContTable[i] != nullptr) {
			const real32 overrun = Gods98::Container_MoveAnimation(effectGlobs.boulderExplodeContTable[i], elapsedWorld);
			if (overrun > 0.0f) {
				Gods98::Container_Remove(effectGlobs.boulderExplodeContTable[i]);
				effectGlobs.boulderExplodeContTable[i] = nullptr;
			}
		}
	}
}

// <LegoRR.exe @0040c520>
void __cdecl LegoRR::Effect_Update_SmashPath(real32 elapsedWorld)
{
	for (uint32 i = 0; i < EFFECT_SMASHPATH_MAXCONTAINERS; i++) {
		if (effectGlobs.smashPathContTable[i] != nullptr) {
			const real32 overrun = Gods98::Container_MoveAnimation(effectGlobs.smashPathContTable[i], elapsedWorld);
			if (overrun > 0.0f) {
				Gods98::Container_Remove(effectGlobs.smashPathContTable[i]);
				effectGlobs.smashPathContTable[i] = nullptr;
			}
		}
	}
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Effect_GetBlockPos_RockFall(RockFallType rockFallType, uint32 index, OUT sint32* bx, OUT sint32* by)
{
	const EffectRockFall* rockFall = &effectGlobs.rockFallEffects[effectGlobs.rockFallStyleIndex][rockFallType];

	*bx = (sint32)rockFall->xBlockPosTable[index];
	*by = (sint32)rockFall->yBlockPosTable[index];
}

// <LegoRR.exe @0040c5b0>

Gods98::Container* __cdecl LegoRR::Effect_GetTumbleNull_RockFall(uint32 bx, uint32 by)
{
	uint32 rockFallType, i;
	EffectRockFall* rockFall;

	for (rockFallType = 0; rockFallType < (uint32)ROCKFALL_TYPE_COUNT; rockFallType++) {
		rockFall = &effectGlobs.rockFallEffects[effectGlobs.rockFallStyleIndex][rockFallType];
		if (rockFall->cont != nullptr) {
			for (i = 0; i < EFFECT_ROCKFALL_MAXCONTAINERS; i++) {
				if (!rockFall->finishedTable[i] && bx == rockFall->xBlockPosTable[i] && by == rockFall->yBlockPosTable[i]) {
					goto found;
				}
			}
		}
	}
	return nullptr;

found:
	for (by = 0; by < rockFall->tumbleNullFrames; by++) {
		if (!(rockFall->tumbleNullUsedTable[i] & (1 << by))) break;
	}
	if (by != rockFall->tumbleNullFrames) {
		rockFall->tumbleNullUsedTable[i] |= (1 << by);
		const char* partName = Gods98::Container_FormatPartName(rockFall->contTable[i], rockFall->tumbleNullName, &by);
		return Gods98::Container_SearchTree(rockFall->contTable[i], partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
	}
	return nullptr;
}

// <LegoRR.exe @0040c690>
void __cdecl LegoRR::Effect_RemoveAll_BoulderExplode(void)
{
	for (uint32 i = 0; i < EFFECT_BOULDEREXPLODE_MAXCONTAINERS; i++) {
		if (effectGlobs.boulderExplodeContTable[i] != nullptr) {
			Gods98::Container_Remove(effectGlobs.boulderExplodeContTable[i]);
			effectGlobs.boulderExplodeContTable[i] = nullptr;
		}
	}
}

// <LegoRR.exe @0040c6c0>

void __cdecl LegoRR::Effect_RemoveAll_RockFall(void)
{
	for (uint32 rockFallType = 0; rockFallType < (uint32)ROCKFALL_TYPE_COUNT; rockFallType++) {
		EffectRockFall* rockFall = &effectGlobs.rockFallEffects[effectGlobs.rockFallStyleIndex][rockFallType];
		if (rockFall->cont != nullptr) {
			for (uint32 i = 0; i < EFFECT_ROCKFALL_MAXCONTAINERS; i++) {
				Gods98::Container_Remove(rockFall->contTable[i]);
				rockFall->contTable[i] = nullptr;
			}
		}
	}
}

// <LegoRR.exe @0040c720>
void __cdecl LegoRR::Effect_Load_Explosion(Gods98::Container* contRoot, const char* filename)
{
	effectGlobs.explosionCont = Gods98::Container_Load(contRoot, filename, CONTAINER_LWSSTRING, true);
	Gods98::Container_Hide(effectGlobs.explosionCont, true);
}

// <LegoRR.exe @0040c750>

void __cdecl LegoRR::Effect_Spawn_Explosion(OPTIONAL LegoObject* liveObj, OPTIONAL const Point2F* wPos)
{
	Vector3F effectPos;
	if (!(liveObj == nullptr)) {
		LegoObject_GetPosition(liveObj, &effectPos.x, &effectPos.y);
	} else {
		effectPos.x = wPos->x;
		effectPos.y = wPos->y;
	}
	const real32 zPos = Map3D_GetWorldZ(noinline(Lego_GetMap)(), effectPos.x, effectPos.y);
	effectPos.z = zPos - 1.0f;

	if (effectGlobs.explosionCount < EFFECT_EXPLOSION_MAXCONTAINERS) {
		Gods98::Container* cont = Gods98::Container_Clone(effectGlobs.explosionCont);
		effectGlobs.explosionContTable[effectGlobs.explosionCount] = cont;
		cont = effectGlobs.explosionContTable[effectGlobs.explosionCount];
		effectGlobs.explosionCount++;
		Gods98::Container_Hide(cont, false);
		Gods98::Container_SetPosition(cont, nullptr, effectPos.x, effectPos.y, effectPos.z);
		Gods98::Container_SetOrientation(cont, nullptr, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
		Gods98::Container_SetAnimationTime(cont, 0.0f);
	}
}

// <LegoRR.exe @0040c830>

void __cdecl LegoRR::Effect_Update_Explosion(real32 elapsedWorld)
{
	sint32 i;
	for (i = 0; i < (sint32)effectGlobs.explosionCount; i++) {
		Gods98::Container* cont = effectGlobs.explosionContTable[i];
		const real32 overrun = Gods98::Container_MoveAnimation(cont, elapsedWorld);

		if (overrun != 0.0f) {
			Gods98::Container_Remove(cont);
			effectGlobs.explosionCount--;
			effectGlobs.explosionContTable[i] = effectGlobs.explosionContTable[effectGlobs.explosionCount];
			i--;
		}

	}
}

// <LegoRR.exe @0040c8a0>
LegoRR::EffectMisc* __cdecl LegoRR::Effect_GetMiscEffectData(MiscEffectType miscEffectType)
{
	switch (miscEffectType) {
	case MISCOBJECT_LAZERHIT:
		return &effectGlobs.lazerHitEffect;
	case MISCOBJECT_PUSHERHIT:
		return &effectGlobs.pusherHitEffect;
	case MISCOBJECT_FREEZERHIT:
		return &effectGlobs.freezerHitEffect;
	case MISCOBJECT_PATHDUST:
		return &effectGlobs.pathDustEffect;
	case MISCOBJECT_LAVAEROSIONSMOKE1:
		return &effectGlobs.lavaErosionSmokeEffects[0];
	case MISCOBJECT_LAVAEROSIONSMOKE2:
		return &effectGlobs.lavaErosionSmokeEffects[1];
	case MISCOBJECT_LAVAEROSIONSMOKE3:
		return &effectGlobs.lavaErosionSmokeEffects[2];
	case MISCOBJECT_LAVAEROSIONSMOKE4:
		return &effectGlobs.lavaErosionSmokeEffects[3];
	case MISCOBJECT_BIRDSCARER:
		return &effectGlobs.birdScarerEffect;
	case MISCOBJECT_UPGRADEEFFECT:
		return &effectGlobs.upgradeEffect;
	default:
		return nullptr;
	}
}

// <LegoRR.exe @0040c920>
bool32 __cdecl LegoRR::Effect_Load_Misc(EffectMisc* effectMisc, Gods98::Container* contRoot, const char* filename)
{
	if (filename == nullptr)
		return false;

	effectMisc->cont = Gods98::Container_Load(contRoot, filename, "LWS", true);
	if (effectMisc->cont == nullptr) {
		effectMisc->cont = Gods98::Container_Load(contRoot, filename, "LWO", true);
		if (effectMisc->cont == nullptr) {
			return false;
		}
	}

	Gods98::Container_Hide(effectMisc->cont, true);
	return true;
}

// <LegoRR.exe @0040c990>

void __cdecl LegoRR::Effect_Initialise(const Gods98::Config* config, const char* gameName, Gods98::Container* contRoot)
{
	Effect_Load_Misc(&effectGlobs.lazerHitEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "LazerHit", 0)));
	Effect_Load_Misc(&effectGlobs.pusherHitEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "PusherHit", 0)));
	Effect_Load_Misc(&effectGlobs.freezerHitEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "FreezerHit", 0)));
	Effect_Load_Misc(&effectGlobs.pathDustEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "PathDust", 0)));
	Effect_Load_Misc(&effectGlobs.lavaErosionSmokeEffects[0], contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "LavaErosionSmoke1", 0)));
	Effect_Load_Misc(&effectGlobs.lavaErosionSmokeEffects[1], contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "LavaErosionSmoke2", 0)));
	Effect_Load_Misc(&effectGlobs.lavaErosionSmokeEffects[2], contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "LavaErosionSmoke3", 0)));
	Effect_Load_Misc(&effectGlobs.lavaErosionSmokeEffects[3], contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "LavaErosionSmoke4", 0)));
	Effect_Load_Misc(&effectGlobs.birdScarerEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "BirdScarer", 0)));
	Effect_Load_Misc(&effectGlobs.upgradeEffect, contRoot,
					 Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "MiscObjects", "UpgradeEffect", 0)));
}

// <LegoRR.exe @0040cb70>

void __cdecl LegoRR::Effect_Update_MiscEffect(EffectMisc* miscEffect, real32 elapsedWorld)
{
	uint32 i = 0;
	if (miscEffect->count > 0) {
		Gods98::Container** pCont = miscEffect->contTable;
		do {
			Gods98::Container* cont = *pCont;
			if (miscEffect == &effectGlobs.birdScarerEffect) {
				miscEffect->birdScarerTimer = elapsedWorld + miscEffect->birdScarerTimer;
				if (miscEffect->birdScarerTimer > (STANDARD_FRAMERATE / 2.0f)) {
					Vector3F effectPos;
					Gods98::Container_GetPosition(cont, nullptr, &effectPos);

					Point2F effectPos2D;
					effectPos2D.x = effectPos.x;
					effectPos2D.y = effectPos.y;
					LegoObject_DoBirdScarerRadiusCallbacks(nullptr, &effectPos2D, legoGlobs.BirdScarerRadius);

					miscEffect->birdScarerTimer = 0.0f;
				}
			}

			real32 overrun = Gods98::Container_MoveAnimation(cont, elapsedWorld);
			if (overrun != 0.0f) {
				Gods98::Container_Remove(cont);

				miscEffect->count--;
				if (i == miscEffect->count) {
					*pCont = nullptr;
				}
				else {
					*pCont = miscEffect->contTable[miscEffect->count];
				}
				i--;
				pCont--;
			}
			i++;
			pCont++;
		} while (i < miscEffect->count);
	}
}

// <LegoRR.exe @0040cc40>
void __cdecl LegoRR::Effect_Update_MiscEffectsAll(real32 elapsedWorld)
{
	Effect_Update_MiscEffect(&effectGlobs.lazerHitEffect, elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.pusherHitEffect, elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.freezerHitEffect, elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.pathDustEffect, elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.lavaErosionSmokeEffects[0], elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.lavaErosionSmokeEffects[1], elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.lavaErosionSmokeEffects[2], elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.lavaErosionSmokeEffects[3], elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.birdScarerEffect, elapsedWorld);
	Effect_Update_MiscEffect(&effectGlobs.upgradeEffect, elapsedWorld);
}

// <LegoRR.exe @0040cce0>

bool32 __cdecl LegoRR::Effect_Spawn_Particle(MiscEffectType miscEffectType, const Vector3F* wPos, OPTIONAL const Vector3F* dir)
{
	// Stock 0x0040cce0: count checked before the null checks, timer reset first, two orientation calls.
	EffectMisc* miscEffect = Effect_GetMiscEffectData(miscEffectType);

	if (miscEffect->count < EFFECT_MISC_MAXCONTAINERS && miscEffect != nullptr && miscEffect->cont != nullptr) {
		miscEffect->birdScarerTimer = 0.0f;
		miscEffect->contTable[miscEffect->count] = Gods98::Container_Clone(miscEffect->cont);
		Gods98::Container_SetAnimationTime(miscEffect->contTable[miscEffect->count], 0.0f);
		Gods98::Container_SetPosition(miscEffect->contTable[miscEffect->count], nullptr, wPos->x, Effect_Inline_Y(wPos), Effect_Inline_Z(wPos));
		if (dir != nullptr) Gods98::Container_SetOrientation(miscEffect->contTable[miscEffect->count], nullptr, dir->x, Effect_Inline_Y(dir), Effect_Inline_Z(dir), 0.0f, 0.0f, -1.0f);
		else Gods98::Container_SetOrientation(miscEffect->contTable[miscEffect->count], nullptr, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
		miscEffect->count++;
		return true;
	}
	return false;
}

#pragma endregion
