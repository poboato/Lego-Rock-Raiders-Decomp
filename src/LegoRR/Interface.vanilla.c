/* Original C candidates compiled only by vcmatch. */
#include "vanilla_c.h"

/* vcmatch-c @0041cc60 */
/* end @0041cc60 */

/* vcmatch-c @0041f0c0 */
// <LegoRR.exe @0041f190>
bool32 __cdecl Interface_Callback_HasObject(void* liveObjPtr, void* data)
{
	struct LegoObject { sint32 type; sint32 id; char pad8[0x3f0 - 0x8]; uint32 abilityFlags; };
	struct SearchInterfaceFindObject { sint32 objType; sint32 objID; uint32 statsFlags1; uint32 statsFlags2; uint32 abilityFlags; uint32 flags; };
	extern bool32 __cdecl LegoObject_IsActive(struct LegoObject* liveObj, bool32 ignoreUnpowered);
	extern uint32 __cdecl StatsObject_GetStatsFlags1(struct LegoObject* liveObj);
	extern uint32 __cdecl StatsObject_GetStatsFlags2(struct LegoObject* liveObj);
	struct LegoObject* liveObj = (struct LegoObject*)liveObjPtr;
	const struct SearchInterfaceFindObject* search = (const struct SearchInterfaceFindObject*)data;

	if (liveObj->type == 4 && !LegoObject_IsActive(liveObj, FALSE)) {
		return FALSE;
	}
	if (search->flags & 0x1) {
		if (liveObj->type != search->objType || liveObj->id != search->objID) {
			return FALSE;
		}
	}
	if (search->flags & 0x2) {
		if (!(search->abilityFlags & liveObj->abilityFlags))
			return FALSE;
	}
	if (search->statsFlags1 != 0 && !(search->statsFlags1 & StatsObject_GetStatsFlags1(liveObj))) {
		return FALSE;
	}
	if (search->statsFlags2 != 0 && !(search->statsFlags2 & StatsObject_GetStatsFlags2(liveObj))) {
		return FALSE;
	}
	return TRUE;
}
/* end @0041f0c0 */
