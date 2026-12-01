/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* Building_GetCameraNull: only the fields it touches, at their offsets. The original returns the
   (null) name when there is none, by falling off the end, which C++ rejects (C2202). */
typedef struct Container Container;
typedef struct BuildingModel { char pad0[0xc]; const char* cameraNullName; char pad1[0x40 - 0x10]; Container* cameraNulls[1]; } BuildingModel;

/* vcmatch-c @00408520 */
// <LegoRR.exe @004085f0>
Container* __cdecl Building_GetCameraNull(BuildingModel* building, uint32 frameNo)
{
	extern Container* __cdecl Building_FindNull(BuildingModel* building, const char* name, uint32 frameNo);

	if (building->cameraNullName != NULL) {
		if (building->cameraNulls[frameNo] != NULL) return building->cameraNulls[frameNo];
		building->cameraNulls[frameNo] = Building_FindNull(building, building->cameraNullName, frameNo);
		return building->cameraNulls[frameNo];
	}
}
/* end @00408520 */
