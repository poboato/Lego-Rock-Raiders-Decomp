/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* vcmatch-c @00452290 */
#include <string.h>
// <LegoRR.exe @00451fd0>
sint32 __cdecl Message_ParsePTLName(const char* ptlName)
{
	// No match returns nothing (eax is left as it was); C allows that, C++ does not.
	struct PTL_Message_Globs { char _pad0[0x14270 - 0x0]; char * messageName[65]; char _pad1[0x14380 - 0x14374]; };
	extern struct PTL_Message_Globs messageGlobs;
	uint32 i;
	for (i = 0; i < 65; i++) {
		// Skip "Message_" in name
		if (_stricmp(messageGlobs.messageName[i] + 8, ptlName) == 0) {
			return (sint32)i;
		}
	}
}
/* end @00452290 */
