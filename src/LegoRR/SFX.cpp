// SFX.cpp : 
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Containers.h"
#include "../legacy.h"

#include "SFX.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00501468>
SFX_Globs sfxGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00464740>

void __cdecl LegoRR::SFX_Initialise(void)
{

    sfxGlobs.hashNameList = (uint32*)Gods98::Mem_Alloc(0x7bc);

    sfxGlobs.hashNameList[0] = Gods98::Util_HashString("SFX_NULL", false, true);
    sfxGlobs.hashNameList[1] = Gods98::Util_HashString("SFX_Stamp", false, true);
    sfxGlobs.hashNameList[2] = Gods98::Util_HashString("SFX_Drill", false, true);
    sfxGlobs.hashNameList[3] = Gods98::Util_HashString("SFX_DrillFade", false, true);
    sfxGlobs.hashNameList[4] = Gods98::Util_HashString("SFX_RockBreak", false, true);
    sfxGlobs.hashNameList[5] = Gods98::Util_HashString("SFX_Drip", false, true);
    sfxGlobs.hashNameList[6] = Gods98::Util_HashString("SFX_Ambient", false, true);
    sfxGlobs.hashNameList[7] = Gods98::Util_HashString("SFX_AmbientLoop", false, true);
    sfxGlobs.hashNameList[8] = Gods98::Util_HashString("SFX_Step", false, true);
    sfxGlobs.hashNameList[9] = Gods98::Util_HashString("SFX_RockMonster", false, true);
    sfxGlobs.hashNameList[10] = Gods98::Util_HashString("SFX_RockMonster2", false, true);
    sfxGlobs.hashNameList[11] = Gods98::Util_HashString("SFX_RockMonsterStep", false, true);
    sfxGlobs.hashNameList[12] = Gods98::Util_HashString("SFX_MFDeposit", false, true);
    sfxGlobs.hashNameList[13] = Gods98::Util_HashString("SFX_ButtonPressed", false, true);
    sfxGlobs.hashNameList[14] = Gods98::Util_HashString("SFX_MFLift", false, true);
    sfxGlobs.hashNameList[15] = Gods98::Util_HashString("SFX_MFThrow", false, true);
    sfxGlobs.hashNameList[16] = Gods98::Util_HashString("SFX_Walker", false, true);
    sfxGlobs.hashNameList[17] = Gods98::Util_HashString("SFX_YesSir", false, true);
    sfxGlobs.hashNameList[18] = Gods98::Util_HashString("SFX_Build", false, true);
    sfxGlobs.hashNameList[19] = Gods98::Util_HashString("SFX_Okay", false, true);
    sfxGlobs.hashNameList[20] = Gods98::Util_HashString("SFX_NotOkay", false, true);
    sfxGlobs.hashNameList[21] = Gods98::Util_HashString("SFX_InterfaceSlideOnScreen", false, true);
    sfxGlobs.hashNameList[22] = Gods98::Util_HashString("SFX_InterfaceSlideOffScreen", false, true);
    sfxGlobs.hashNameList[23] = Gods98::Util_HashString("SFX_PanelSlideOnScreen", false, true);
    sfxGlobs.hashNameList[24] = Gods98::Util_HashString("SFX_PanelSlideOffScreen", false, true);
    sfxGlobs.hashNameList[25] = Gods98::Util_HashString("SFX_Siren", false, true);
    sfxGlobs.hashNameList[26] = Gods98::Util_HashString("SFX_CrystalRecharge", false, true);
    sfxGlobs.hashNameList[27] = Gods98::Util_HashString("SFX_Laser", false, true);
    sfxGlobs.hashNameList[28] = Gods98::Util_HashString("SFX_LaserHit", false, true);
    sfxGlobs.hashNameList[29] = Gods98::Util_HashString("SFX_LazerRecharge", false, true);
    sfxGlobs.hashNameList[30] = Gods98::Util_HashString("SFX_TopPriority", false, true);
    sfxGlobs.hashNameList[31] = Gods98::Util_HashString("SFX_ImmovableRock", false, true);
    sfxGlobs.hashNameList[32] = Gods98::Util_HashString("SFX_Wall", false, true);
    sfxGlobs.hashNameList[33] = Gods98::Util_HashString("SFX_Floor", false, true);
    sfxGlobs.hashNameList[34] = Gods98::Util_HashString("SFX_BoulderHit", false, true);
    sfxGlobs.hashNameList[35] = Gods98::Util_HashString("SFX_Place", false, true);
    sfxGlobs.hashNameList[36] = Gods98::Util_HashString("SFX_PlaceOre", false, true);
    sfxGlobs.hashNameList[37] = Gods98::Util_HashString("SFX_PlaceCrystal", false, true);
    sfxGlobs.hashNameList[38] = Gods98::Util_HashString("SFX_Lava", false, true);
    sfxGlobs.hashNameList[39] = Gods98::Util_HashString("SFX_RockWipe", false, true);
    sfxGlobs.hashNameList[40] = Gods98::Util_HashString("SFX_FallIn", false, true);
    sfxGlobs.hashNameList[41] = Gods98::Util_HashString("SFX_MusicLoop", false, true);
    sfxGlobs.hashNameList[42] = Gods98::Util_HashString("SFX_CaptainSlide", false, true);
    sfxGlobs.hashNameList[43] = Gods98::Util_HashString("SFX_Dynamite", false, true);
    sfxGlobs.hashNameList[44] = Gods98::Util_HashString("SFX_AmbientMusicLoop", false, true);

    Gods98::Container_SetSoundTriggerCallback(SFX_Container_SoundTriggerCallback, nullptr);
}

// <LegoRR.exe @00464c20>
void __cdecl LegoRR::SFX_Container_SoundTriggerCallback(const char* sfxName, Gods98::Container* cont, void* data)
{
    SFX_ID sfxID;
    if (SFX_GetType(sfxName, &sfxID)) {
        SFX_Random_PlaySound3DOnContainer(cont, sfxID, false, true, nullptr);
    }
}

// <LegoRR.exe @00464c50>
void __cdecl LegoRR::SFX_SetSamplePopulateMode(bool32 on)
{
    if (on) sfxGlobs.flags |= SFX_GlobFlags::SFX_GLOB_FLAG_POPULATEMODE;
    else    sfxGlobs.flags &= ~SFX_GlobFlags::SFX_GLOB_FLAG_POPULATEMODE;
}

// <LegoRR.exe @00464d00>

bool32 __cdecl LegoRR::SFX_LoadSampleProperty(char* value, SFX_ID sfxID)
{
	char volBuff[64];
	char* sampleNames[100];
	SFX_Property* lastItem;
	SFX_Property* curItem;
	bool32 stream, simultaneous, success;
	sint32 volume, sound3DHandle;
	uint32 i, count;
	char* s;
	char* v;

	curItem = &sfxGlobs.samplePropTable[sfxID];
	stream = false;
	success = true;
	lastItem = nullptr;
	curItem->next = nullptr;

	count = Gods98::Util_Tokenise(value, sampleNames, ",");

	for (i = 0; i < count; i++) {
		s = sampleNames[i];

		if (*s == '*') { // simultaneous modifier ("multi")
			simultaneous = true;
			s++;
		}
		else simultaneous = false;

		volume = 0;
		if (*s == '#') { // volume modifier: #-vol#
			s++;
			if (*s != '#') {
				v = volBuff;
				do {
					*v++ = *s++;
				} while (*s != '#');
			}
			volume = std::atoi(volBuff);
			s++;
		}

		if (*s == '@') { // stream modifier
			stream = true;
			s++;
		}

		sound3DHandle = Gods98::Sound3D_Load(s, stream, simultaneous, volume);
		curItem->sound3DHandle = sound3DHandle;
		if (sound3DHandle != -1) {
			if (lastItem != nullptr) {
				curItem = &sfxGlobs.sampleGroupTable[sfxGlobs.sampleGroupCount++];
				lastItem->next = curItem;
				curItem->next = nullptr;
			}
			lastItem = curItem;
		}
		else success = false;
	}
	return success;
}

/// REPLACED BY: SFX_Current_GetSound3DHandle
// <LegoRR.exe @00464e20>
sint32 __cdecl LegoRR::SFX_Random_GetSound3DHandle(SFX_ID sfxID)
{
	uint32 groupIndex = 0;

	if (sfxID == SFX_NULL) {
		return -1;
	}

	if (sfxGlobs.samplePropTable[sfxID].next != nullptr) {
		SFX_Property* sfxGroup;

		for (sfxGroup = &sfxGlobs.samplePropTable[sfxID]; sfxGroup != nullptr; sfxGroup = sfxGroup->next) {
			groupIndex++;
		}

		SFX_Property* sfxProp = &sfxGlobs.samplePropTable[sfxID];

		sint16 rng = Gods98::Maths_Rand();
		groupIndex = (uint32)(sint32)rng % groupIndex;
		sfxGroup = sfxProp;
		for (; groupIndex > 0; groupIndex--) {
			sfxGroup = sfxGroup->next;
		}

		sint32 swapHandle = sfxGroup->sound3DHandle;
		sfxGroup->sound3DHandle = sfxProp->sound3DHandle;
		sfxProp->sound3DHandle = swapHandle;
	}
	return sfxGlobs.samplePropTable[sfxID].sound3DHandle;
}

// <LegoRR.exe @00464e80>
void __cdecl LegoRR::SFX_StopGlobalSample(void)
{
	if (sfxGlobs.globalSampleSoundHandle != -1 && sfxGlobs.globalSampleDuration > 0.0f) {
		SFX_Sound3D_StopSound(sfxGlobs.globalSampleSoundHandle);
		sfxGlobs.globalSampleSoundHandle = -1;
		sfxGlobs.globalSampleDuration = 0.0f;
	}
}

// <LegoRR.exe @00464ec0>
bool32 __cdecl LegoRR::SFX_SetGlobalSampleDurationIfLE0_AndNullifyHandle(real32 duration)
{
	if (sfxGlobs.globalSampleDuration <= 0.0f) {
		sfxGlobs.globalSampleDuration = duration;
		sfxGlobs.globalSampleSoundHandle = -1;
		return true;
	}
	return false;
}

// <LegoRR.exe @00464ef0>
bool32 __cdecl LegoRR::SFX_Random_SetAndPlayGlobalSample(SFX_ID sfxID, OPTIONAL OUT sint32* handle)
{
	if (sfxGlobs.globalSampleDuration <= 0.0f) {
		sfxGlobs.globalSampleSoundHandle = SFX_Random_PlaySoundNormal(sfxID, false);

		if (sfxGlobs.globalSampleSoundHandle != -1) {
			sfxGlobs.globalSampleDuration = SFX_Random_GetSamplePlayTime(sfxID) * STANDARD_FRAMERATE;
			sfxGlobs.globalSampleSFXType = sfxID;

			if (handle) *handle = sfxGlobs.globalSampleSoundHandle;

			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00464f60>
void __cdecl LegoRR::SFX_AddToQueue(SFX_ID sfxID, Gods98::SoundMode mode)
{
	if (sfxGlobs.soundQueueCount_1 < _countof(sfxGlobs.sfxInstanceTable)) {
		sfxGlobs.soundQueueSFXTable_1[sfxGlobs.soundQueueCount_1] = sfxID;
		sfxGlobs.soundQueueModesTable_1[sfxGlobs.soundQueueCount_1] = mode;
		sfxGlobs.soundQueueCount_1++;
	}
}

/// CHANGE: Gets the current-assigned sound3DHandle (instead of a random one).
// <LegoRR.exe @00465010>

void __cdecl LegoRR::SFX_Random_SetBufferVolume(SFX_ID sfxID, sint32 volume)
{
	Gods98::Sound3D_SetBufferVolume(SFX_Random_GetSound3DHandle(sfxID), volume);
}

/// CHANGE: Gets the current-assigned sound3DHandle (instead of a random one).
// <LegoRR.exe @00465030>
sint32 __cdecl LegoRR::SFX_Random_GetBufferVolume(SFX_ID sfxID)
{
	/// FIX APPLY: Sanity check for handle value (not -1 or 0).

	sint32 currentSound3DHandle = SFX_Random_GetSound3DHandle(sfxID);

		return Gods98::Sound3D_GetBufferVolume(currentSound3DHandle);

}

// if (SFX_IsQueueMode())
//   onCont and loop MUST be a boolean with the LSB (0x1) set or unset
// wPos must be non-null if (!onCont)
// <LegoRR.exe @00465050>
sint32 __cdecl LegoRR::SFX_Random_PlaySound3DOnContainer(Gods98::Container* cont, SFX_ID sfxID, bool32 loop, bool32 onCont, OPTIONAL const Vector3F* wPos)
{
	IDirect3DRMFrame3* frame = (cont ? Gods98::Container_GetMasterFrame(cont) : nullptr);

	return SFX_Random_PlaySound3DOnFrame(frame, sfxID, loop, onCont, wPos);
}

// if (SFX_IsQueueMode())
//   onFrame and loop MUST be a boolean with the LSB (0x1) set or unset
// wPos must be non-null if (SFX_IsQueueMode() && !onFrame)
// <LegoRR.exe @00465090>

sint32 __cdecl LegoRR::SFX_Random_PlaySound3DOnFrame(IDirect3DRMFrame3* frame, SFX_ID sfxID, bool32 loop, bool32 onFrame, OPTIONAL const Vector3F* wPos)
{
	if (sfxGlobs.flags & SFX_GlobFlags::SFX_GLOB_FLAG_QUEUEMODE) {
		if (sfxGlobs.sfxInstanceCount < 10) {
			SFX_Instance* sfxInst = &sfxGlobs.sfxInstanceTable[sfxGlobs.sfxInstanceCount++];
			sfxInst->sfxID = sfxID;
			sfxInst->frame = frame;
			sfxInst->flags = (SFX_InstanceFlags)((((onFrame & 1U) << 1 | (loop & 1U)) << 1) |
				(sfxInst->flags & 0xfffffff9) | SFX_InstanceFlags::SFX_INSTANCE_FLAG_SOUND3D);
			if (wPos) sfxInst->position = *wPos;
		}
	}
	else if (sfxID != SFX_NULL && (sfxGlobs.flags & SFX_GlobFlags::SFX_GLOB_FLAG_SOUNDON)) {
		sint32 rngSound3DHandle = SFX_Random_GetSound3DHandle(sfxID);
		if (rngSound3DHandle) {
			if (onFrame) {
				return Gods98::Sound3D_Play2(Gods98::Sound3DPlay::OnFrame, frame, rngSound3DHandle, loop, nullptr);
			}
			return Gods98::Sound3D_Play2(Gods98::Sound3DPlay::OnPos, nullptr, rngSound3DHandle, loop, wPos);
		}
	}

	return 0;
}

/// CHANGE: Gets the current-assigned sound3DHandle (instead of a random one).
// <LegoRR.exe @00465160>
real32 __cdecl LegoRR::SFX_Random_GetSamplePlayTime(SFX_ID sfxID)
{

	sint32 currentSound3DHandle = SFX_Random_GetSound3DHandle(sfxID);

	if (currentSound3DHandle != 0) {
		return Gods98::Sound3D_GetSamplePlayTime(currentSound3DHandle);
	}
	return 0.0f;
}

// <LegoRR.exe @00465190>
void __cdecl LegoRR::SFX_Sound3D_StopSound(sint32 handle)
{
	Gods98::Sound3D_StopSound(handle);
}

// <LegoRR.exe @004651a0>
void __cdecl LegoRR::SFX_Update(real32 elapsed)
{
	bool32 origQueueMode = SFX_IsQueueMode();

	sfxGlobs.globalSampleDuration -= elapsed;

	SFX_SetQueueMode(false, false);

	for (uint32 i = 0; i < sfxGlobs.soundQueueCount_2; i++) {
		SFX_Random_PlaySoundNormal(sfxGlobs.soundQueueSFXTable_2[i], (bool32)sfxGlobs.soundQueueModesTable_2[i]);
	}

	if (origQueueMode) {
		SFX_SetQueueMode_AndFlush(true);
	}

	std::memcpy(sfxGlobs.soundQueueSFXTable_2, sfxGlobs.soundQueueSFXTable_1, sfxGlobs.soundQueueCount_1 * sizeof(SFX_ID));
	std::memcpy(sfxGlobs.soundQueueModesTable_2, sfxGlobs.soundQueueModesTable_1, sfxGlobs.soundQueueCount_1 * sizeof(Gods98::SoundMode));
	sfxGlobs.soundQueueCount_2 = sfxGlobs.soundQueueCount_1;

	sfxGlobs.soundQueueCount_1 = 0;

	SFX_Sound3D_Update();
}

// <LegoRR.exe @00465250>
void __cdecl LegoRR::SFX_Sound3D_Update(void)
{
	Gods98::Sound3D_Update(); // (inlined)
}

// <LegoRR.exe @00465260>
void __cdecl LegoRR::SFX_SetSoundOn(bool32 soundOn, bool32 stopAll)
{
	if (soundOn) {
		sfxGlobs.flags |= SFX_GlobFlags::SFX_GLOB_FLAG_SOUNDON;
	}
	else {
		sfxGlobs.flags &= ~SFX_GlobFlags::SFX_GLOB_FLAG_SOUNDON;

		if (stopAll) {
			Gods98::Sound3D_StopAllSounds();
		}

		sfxGlobs.globalSampleSFXType = SFX_NULL;
	}
}

// <LegoRR.exe @004652a0>
void __cdecl LegoRR::SFX_SetSoundOn_AndStopAll(bool32 soundOn)
{
	SFX_SetSoundOn(soundOn, true);
}

// <LegoRR.exe @004652b0>
bool32 __cdecl LegoRR::SFX_IsQueueMode(void)
{
	return (sfxGlobs.flags & SFX_GlobFlags::SFX_GLOB_FLAG_QUEUEMODE);
}

// <LegoRR.exe @004652c0>
void __cdecl LegoRR::SFX_SetQueueMode_AndFlush(bool32 on)
{
	SFX_SetQueueMode(on, true);
}

// <LegoRR.exe @004652d0>
void __cdecl LegoRR::SFX_SetQueueMode(bool32 on, bool32 flushQueued)
{
	if (on) {
		sfxGlobs.flags |= SFX_GlobFlags::SFX_GLOB_FLAG_QUEUEMODE;
		return;
	}
	sfxGlobs.flags &= ~SFX_GlobFlags::SFX_GLOB_FLAG_QUEUEMODE;
	if (flushQueued) {
		uint32 i = 0;
		if (i < sfxGlobs.sfxInstanceCount) {
			SFX_InstanceFlags* pf = &sfxGlobs.sfxInstanceTable[0].flags;
			do {
				uint32 f = (uint32)*pf;
				SFX_Instance* sfxInst = (SFX_Instance*)((char*)pf - offsetof(SFX_Instance, flags));

				if (f & SFX_InstanceFlags::SFX_INSTANCE_FLAG_SOUND3D) {
					SFX_Random_PlaySound3DOnFrame(sfxInst->frame, sfxInst->sfxID,
												  (sint32)(f << 30) >> 31,
												  (sint32)(f << 29) >> 31,
												  &sfxInst->position);
				} else {
					SFX_Random_PlaySoundNormal(sfxInst->sfxID, (sint32)(f << 30) >> 31);
				}
				i++;
				pf += 6;
			} while (i < sfxGlobs.sfxInstanceCount);
		}
		sfxGlobs.sfxInstanceCount = 0;
	}
}

// <LegoRR.exe @00465370>
bool32 __cdecl LegoRR::SFX_IsSoundOn(void)
{
	return (sfxGlobs.flags & SFX_GlobFlags::SFX_GLOB_FLAG_SOUNDON);
}

#pragma endregion
