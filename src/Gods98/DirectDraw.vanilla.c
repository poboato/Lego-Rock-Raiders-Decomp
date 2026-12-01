/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* vcmatch-c @0047c770 */
// <LegoRR.exe @0047c4b0>
bool32 __cdecl DirectDraw_EnumModes(const void* pDriver, bool32 fullScreen, void* list, uint32* count)
{
	// Gods98 is C: DirectDraw calls go through lpVtbl (reloaded before each call), and VC5's C
	// front end allocates registers differently from the C++ module's version of this function.
	struct DEM_Driver { unsigned char guid[16]; char desc[0x100]; uint32 flags; };
	struct DEM_DD;
	struct DEM_DDVtbl {
		long (__stdcall* QueryInterface)(struct DEM_DD* self, const void* riid, void** obj);
		unsigned long (__stdcall* AddRef)(struct DEM_DD* self);
		unsigned long (__stdcall* Release)(struct DEM_DD* self);
		void* _pad0[5];
		long (__stdcall* EnumDisplayModes)(struct DEM_DD* self, uint32 flags, void* desc, void* context, void* callback);
	};
	struct DEM_DD { struct DEM_DDVtbl* lpVtbl; };
	struct DEM_Globs { char _pad0[0x2c]; void* modeList; char _pad1[0x38 - 0x30]; uint32 modeCount; };
	extern struct DEM_Globs directDrawGlobs;
	extern const unsigned char IID_IDirectDraw4[16];
	extern long __stdcall vcm_0049b6c8(void* guid, struct DEM_DD** lplpDD, void* unkOuter); /* DirectDrawCreate */
	extern long __stdcall DirectDraw_EnumModeCallback(void* desc, void* context);

	const struct DEM_Driver* driver = (const struct DEM_Driver*)pDriver;
	bool32 res = FALSE;
	struct DEM_DD* lpDD1;
	struct DEM_DD* lpDD;

	directDrawGlobs.modeCount = 0;

	if (driver) {
		if (driver->flags & 0x1) {
			void* guid;
			if (driver->flags & 0x10) guid = NULL;
			else guid = (void*)&driver->guid;
			if (vcm_0049b6c8(guid, &lpDD1, NULL) == 0) {
				if (lpDD1->lpVtbl->QueryInterface(lpDD1, IID_IDirectDraw4, (void**)&lpDD) == 0) {
					directDrawGlobs.modeList = list;
					lpDD->lpVtbl->EnumDisplayModes(lpDD, 0, NULL, &fullScreen, DirectDraw_EnumModeCallback);
					res = TRUE;
					lpDD->lpVtbl->Release(lpDD);
				}
				lpDD1->lpVtbl->Release(lpDD1);
			}
		}
	}

	*count = directDrawGlobs.modeCount;
	return res;
}
/* end @0047c770 */
