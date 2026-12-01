/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"


/* vcmatch-c @00464f30 */
// <LegoRR.exe @00464c70>
bool32 __cdecl SFX_GetType(const char* sfxName, sint32* sfxID)
{
	/* Stock hashes sfxName a second time in populate mode. */
	struct GT_SFX_Globs { char _pad0[0x15b8]; uint32* hashNameList; uint32 hashNameCount; char _pad1[0x15c4 - 0x15c0]; uint32 flags; };
	extern struct GT_SFX_Globs sfxGlobs;
	extern uint32 __cdecl Util_HashString(const char* str, bool32 bIgnoreBlanks, bool32 upperCase);
	uint32 hashValue, totalCount, i;

	if (sfxName != NULL) {
		hashValue = Util_HashString(sfxName, FALSE, TRUE);
		i = 0;
		totalCount = sfxGlobs.hashNameCount + 45;
		for (; i < totalCount; i++) {
			if (hashValue == sfxGlobs.hashNameList[i]) {
				*sfxID = i;
				return TRUE;
			}
		}
		if (sfxGlobs.flags & 0x2) {
			*sfxID = totalCount;
			sfxGlobs.hashNameList[totalCount] = Util_HashString(sfxName, FALSE, TRUE);
			sfxGlobs.hashNameCount++;
			return TRUE;
		}
	}
	return FALSE;
}
/* end @00464f30 */

/* vcmatch-c @00465260 */
// <LegoRR.exe @00464fa0>
sint32 __cdecl SFX_Random_PlaySoundNormal(sint32 sfxID, bool32 loop)
{
	// Queue mode and sound-off return nothing (eax is left as it was); C allows that, C++ does not.
	struct RPS_SFX_Instance { sint32 sfxID; char _pad0[0x14 - 0x4]; uint32 flags; };
	struct RPS_SFX_Globs { char _pad0[0x15c4 - 0x0]; uint32 flags; struct RPS_SFX_Instance sfxInstanceTable[10]; uint32 sfxInstanceCount; char _pad1[0x1770 - 0x16bc]; };
	extern struct RPS_SFX_Globs sfxGlobs;
	extern sint32 __cdecl SFX_Random_GetSound3DHandle(sint32 sfxID);
	extern sint32 __cdecl Sound3D_Play2(sint32 play, void * frame, sint32 soundTableIndex, bool32 loop, void * wPos);

	if (sfxGlobs.flags & 0x8) {
		if (sfxGlobs.sfxInstanceCount < 10) {
			struct RPS_SFX_Instance* sfxInst = &sfxGlobs.sfxInstanceTable[sfxGlobs.sfxInstanceCount++];
			sfxInst->sfxID = sfxID;
			sfxInst->flags &= ~0x1;
		}
	}
	else if (sfxID != 0 && (sfxGlobs.flags & 0x1)) {
		sint32 handle = SFX_Random_GetSound3DHandle(sfxID);
		if (handle) return Sound3D_Play2(2, NULL, handle, loop, NULL);
	}
}
/* end @00465260 */
