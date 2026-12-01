// Input.cpp : 
//

#include "../platform/dinput.h"

#include "Errors.h"
#include "Dxbug.h"
#include "Main.h"

#include "Input.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @0076aa00>
__declspec(selectany) Input_Globs INPUT = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// External Function Prototypes

// Mouse data

// Mouse positions
// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::noinline(msx)(void)
{
	log_firstcall();

	return msx();
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::noinline(msy)(void)
{
	log_firstcall();

	return msy();
}

// Left and right mouse buttons
// <LegoRR.exe: no separate copy>
bool32 __cdecl Gods98::noinline(mslb)(void)
{
	log_firstcall();

	return mslb();
}

/*
// <inlined>
__inline bool32 __cdecl Gods98::msrb()
{
	return INPUT.msrb;
}

// Relative mouse movement
// <inlined>
__inline sint32 __cdecl Gods98::msxr()
{
	return INPUT.diffx;
}

// <inlined>
__inline sint32 __cdecl Gods98::msyr()
{
	return INPUT.diffy;
}

// <inlined>
__inline bool32 __cdecl Gods98::mslbheld()
{
	return INPUT.mslbheld;
}

// <inlined>
__inline bool32 __cdecl Gods98::Input_LClicked()
{
	return INPUT.lClicked;
}
*/

// Initialise direct input and the key board
// <LegoRR.exe @0047ed90>

bool32 __cdecl Gods98::Input_InitKeysAndDI(void)
{
	log_firstcall();
	// Stock 0x0047ed90 is C: DirectInput calls go through lpVtbl, reloaded before each call,
	// and CHKDI_F reports the original file and lines 118/121/124/127 (set with #line).
	#define DI_VT(p) (*(void***)(p))
	GUID guid = GUID_SysKeyboard;
#line 118 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
	CHKDI_F(((HRESULT(__stdcall*)(HINSTANCE, DWORD, LPDIRECTINPUTA*, LPUNKNOWN))0x0049ca68)(Main_hInst(), DIRECTINPUT_VERSION, &INPUT.lpdi, nullptr)); // not via the inline wrapper (stock)

#line 121 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
	CHKDI_F(((HRESULT (__stdcall*)(IDirectInputA*, const GUID*, IDirectInputDeviceA**, IUnknown*))DI_VT(INPUT.lpdi)[3])(INPUT.lpdi, &guid, &INPUT.lpdiKeyboard, nullptr));

#line 124 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
	CHKDI_F(((HRESULT (__stdcall*)(IDirectInputDeviceA*, const DIDATAFORMAT*))DI_VT(INPUT.lpdiKeyboard)[11])(INPUT.lpdiKeyboard, &c_dfDIKeyboard));

#line 127 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
	CHKDI_F(((HRESULT (__stdcall*)(IDirectInputDeviceA*, HWND, DWORD))DI_VT(INPUT.lpdiKeyboard)[13])(INPUT.lpdiKeyboard, Main_hWnd(), DISCL_NONEXCLUSIVE | DISCL_FOREGROUND));
	HRESULT hRes = ((HRESULT (__stdcall*)(IDirectInputDeviceA*))DI_VT(INPUT.lpdiKeyboard)[7])(INPUT.lpdiKeyboard);
	if (hRes == DI_OK) INPUT.fKeybdAcquired = true;
	else INPUT.fKeybdAcquired = false;
	#undef DI_VT
	return true;
}
#line 171 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
// Read the key board (called from message peek)
// <LegoRR.exe @0047eef0>

void __cdecl Gods98::Input_ReadKeys(void)
{
	log_firstcall();

	if (!(Main_FullScreen() ? true : Main_AppActive()))
	{
		// Zero out the keymaps.
		std::memset(INPUT.Key_Map, 0, sizeof(INPUT.Key_Map));
		std::memset(INPUT.prevKey_Map, 0, sizeof(INPUT.prevKey_Map));
		INPUT.lpdiKeyboard->Unacquire();
		return;
	}

	// Is the key device set up?
	IDirectInputDeviceA* pKeyboard = INPUT.lpdiKeyboard;
	if (!pKeyboard) return;

	HRESULT hRes;
	if (INPUT.fKeybdAcquired)
	{
		// Zero key map entries
		std::memcpy(INPUT.prevKey_Map, INPUT.Key_Map, sizeof(INPUT.Key_Map));
		std::memset(INPUT.Key_Map, 0, sizeof(INPUT.Key_Map));
		hRes = pKeyboard->GetDeviceState(sizeof(INPUT.Key_Map), INPUT.Key_Map);
	}
	else hRes = DIERR_INPUTLOST;

	if (hRes != DI_OK)
	{
		// Opps, we lost control of the keyboard, reacquire
		INPUT.fKeybdAcquired = false;
		pKeyboard = INPUT.lpdiKeyboard;
		if (((HRESULT (__stdcall*)(IDirectInputDeviceA*))(*(void***)pKeyboard)[7])(pKeyboard) == DI_OK) INPUT.fKeybdAcquired = true;
	}

	// failed to read the keyboard, so just return and hope it comes back!
	return;
}
#line 251 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
// Any key pressed (returns number of keys pressed)
// <LegoRR.exe @0047efb0>
uint32 __cdecl Gods98::Input_AnyKeyPressed(void)
{

	uint32 ret = 0;
	const bool8* lp = INPUT.Key_Map;
	for (uint32 i=0; i<INPUT_MAXKEYS; i++)
	{
		if(*lp)
			ret++;
		lp++;
	}
	return ret;
}

// Release the keys and direct input
// <LegoRR.exe @0047efd0>
void __cdecl Gods98::Input_ReleaseKeysAndDI(void)
{
	log_firstcall();

	// If we have control over the keyboard then release it first
	if(INPUT.fKeybdAcquired)
	{
		INPUT.lpdiKeyboard->Unacquire();
		INPUT.fKeybdAcquired = false;
	}
	
	// If the keyboard object exsits then release it
	if(INPUT.lpdiKeyboard != nullptr) INPUT.lpdiKeyboard->Release();

	// If the direct input object exsits then release it
	if(INPUT.lpdi != nullptr) INPUT.lpdi->Release();
}

// Read the mouse state
// <LegoRR.exe @0047f010>

void __cdecl Gods98::Input_ReadMouse2(void)
{

	RECT dummy;
	if (::GetClientRect(Main_hWnd(), &dummy)){

		POINT clientPos;
		POINT cursorPos;
		clientPos.y = 0;
		clientPos.x = 0;
		::ClientToScreen(Main_hWnd(), &clientPos);
		::GetCursorPos(&cursorPos);

		int mouseX = cursorPos.x - clientPos.x;
		int mouseY = cursorPos.y - clientPos.y;

		if (mouseX >= (int)appWidth()) {
			mouseX = appWidth() - 1;
		}
		if (mouseY >= (int)appHeight()) {
			mouseY = appHeight() - 1;
		}
		if (mouseX < 0) {
			mouseX = 0;
		}
		if (mouseY < 0) {
			mouseY = 0;
		}

		INPUT.diffx = mouseX - INPUT.msx;
		INPUT.diffy = mouseY - INPUT.msy;
		INPUT.msx = mouseX;
		INPUT.msy = mouseY;

	}
}
#line 359 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
// <LegoRR.exe @0047f0d0>

BOOL __cdecl Gods98::Input_SetCursorPos(sint32 x, sint32 y)
{
	POINT client;
	client.y = 0;
	client.x = 0;
	::ClientToScreen(Main_hWnd(), &client);

	INPUT.msx = x;
	INPUT.msy = y;
	INPUT.diffx = 0;
	INPUT.diffy = 0;

	return ::SetCursorPos(client.x + x, client.y + y);
}
#line 398 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Input.c"
#pragma endregion
