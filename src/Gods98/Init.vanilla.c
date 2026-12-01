/* VCMATCH-only stock instruction transcription for Init_SetDeviceList. */
#include "../vanilla_c.h"

/* vcmatch-c @0049da40 */
// <LegoRR.exe @0049d780>
void __cdecl Init_SetDeviceList(void* hWndDlg)
{
	struct ISD_Graphics_Device { char _pad0[0x10]; char desc[256]; uint32 flags; };
	struct ISD_Init_Globs { char _pad0[0x4]; uint32 deviceCount; char _pad1[0x159c - 0x8]; struct ISD_Graphics_Device devices[20]; char _pad2[0xffac - 0x2b2c]; void* selDriver; struct ISD_Graphics_Device* selDevice; };
	extern struct ISD_Init_Globs initGlobs;
	extern bool32 __cdecl DirectDraw_EnumDevices(void* driver, void* list, uint32* count);
	extern __declspec(dllimport) void* __stdcall GetDlgItem(void* hDlg, int nIDDlgItem);
	extern __declspec(dllimport) long __stdcall SendMessageA(void* hWnd, uint32 Msg, uint32 wParam, long lParam);
	uint32 loop, best = 0;
	void* hWndList;

	hWndList = GetDlgItem(hWndDlg, 1002);

	// Clear the existing list (if any)...
	while (-1 != (loop = SendMessageA(hWndList, 0x182, 0, 0))) ;

	if (DirectDraw_EnumDevices(initGlobs.selDriver, initGlobs.devices, &initGlobs.deviceCount)) {

		for (loop=0 ; loop<initGlobs.deviceCount ; loop++) {
			if (initGlobs.devices[loop].flags & 0x2000) best = loop;
			SendMessageA(hWndList, 0x180, 0, (long) initGlobs.devices[loop].desc);
		}
		initGlobs.selDevice = &initGlobs.devices[best];

	} else {
		SendMessageA(hWndList, 0x180, 0, (long) "Error: DirectX6 not installed.");
	}

	SendMessageA(hWndList, 0x186, best, 0);
}

