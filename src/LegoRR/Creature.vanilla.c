/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* Creature_GetCameraNull: only the fields it touches, at their offsets. The original returns the
   (null) name when there is none, by falling off the end, which C++ rejects (C2202). */
typedef struct Container Container;
typedef struct CreatureModel { char pad0[0x20]; const char* cameraNullName; char pad1[0x54 - 0x24]; Container* cameraNulls[1]; } CreatureModel;

/* vcmatch-c @00406eb0 */
// <LegoRR.exe @00406f80>
Container* __cdecl Creature_GetCameraNull(CreatureModel* creature, uint32 frameNo)
{
	extern Container* __cdecl Creature_FindNull(CreatureModel* creature, const char* name, uint32 frameNo);

	if (creature->cameraNullName != NULL) {
		if (creature->cameraNulls[frameNo] != NULL) return creature->cameraNulls[frameNo];
		creature->cameraNulls[frameNo] = Creature_FindNull(creature, creature->cameraNullName, frameNo);
		return creature->cameraNulls[frameNo];
	}
}
/* end @00406eb0 */
