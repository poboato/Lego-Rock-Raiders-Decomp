// Main.cpp : 
//

#include "../platform/windows.h"
#include "../platform/d3drm.h"		// <d3drmwin.h>
#include "../platform/timeapi.h"
#include "../../../resources/resource.h"

#include "geometry.h"

#include "Sound.h"
#include "Animation.h"
#include "Config.h"
#include "Errors.h"
#include "Files.h"
#include "Memory.h"
#include "Utils.h"
#include "DirectDraw.h"
#include "Draw.h"
#include "Fonts.h"
#include "Images.h"
#include "Input.h"
#include "Dxbug.h"
#include "Registry.h"
#include "Graphics.h"
#include "Init.h"

#include "Main.h"

#include "../LegoRR/Lego.h"  // Gods_Go

extern "C" void debug_frame_tick(void); // unused declaration

/**********************************************************************************
 ******** Game Entry point
 **********************************************************************************/

#pragma region Entry point

namespace Gods98
{; // !<---

// This is the GAME entry point as called by WinMain,
//  this should hook the Main_State loop functions and only perform basic initial setup.
// (this can return bool32, but does not)
// (LRR_Go)
// <LegoRR.exe: address not established>
/*void __cdecl Gods_Go(const char* programName)
{
	((void (__cdecl*)(const char*))0x0041fa20)(programName);
}*/

}
#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define MAIN_PRODUCTREGISTRY	"SOFTWARE\\LEGO Media\\Games\\Rock Raiders"

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00505800>
__declspec(selectany) Main_Globs mainGlobs = { 0 };
}

Gods98::Main_Globs2 Gods98::mainGlobs2 = { 0 };

// Visual styles with dll: <https://stackoverflow.com/a/25271493/7517185>

// Store these here to move them out of WinMain loop, allowing to handle update times in other functions.
static real32 _mainDeltaTime = 1.0f;
static uint32 _mainLastTime = 0;
static real64 _mainAccumulatorMS = 0.0f;
static real32 _mainMaxFrameTiming = 0.0f;
static bool _mainLowPriority = false;




static uint32 _mainStartTime = 0;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
uint32 __cdecl Gods98::noinline(Main_ProgrammerMode)(void)
{
	return Main_ProgrammerMode();
}

// <LegoRR.exe: no separate copy>
const char* __cdecl Gods98::noinline(Main_GetStartLevel)(void)
{
	return Main_GetStartLevel();
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::noinline(appWidth)(void)
{
	return appWidth();
}

// <LegoRR.exe: no separate copy>
sint32 __cdecl Gods98::noinline(appHeight)(void)
{
	return appHeight();
}

// <LegoRR.exe @004777a0>
sint32 __stdcall Gods98::Main_WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
							          _In_ LPSTR     lpCmdLine, _In_     sint32    nCmdShow)
{

	// Stock LegoRR.exe body: mutex check, command line handling and the
	// frame-timing loop all live in WinMain.
	bool32 setup = true, nosound = false, insistOnCD = false;
	const char* productName = "Lego Rock Raiders";
	char mutexName[128];
	char commandLine[1024];
	char noHALMsg[1024];
	char tempStr[1024];
	real32 time;
	uint32 lastTime, currTime;
	char* cl;
	char* s;

	if (productName) {
		std::sprintf(mutexName, "%s Mutex", productName);
		::CreateMutexA(nullptr, true, mutexName);
		if (::GetLastError() == ERROR_ALREADY_EXISTS) {
			return 0;  // App is already running
		}
	}

	for (s=cl=::GetCommandLineA() ; *cl!='\0' ; cl++) if (*cl == '\\') s = cl+1;
	std::strcpy(mainGlobs.programName, s);
	for (s=mainGlobs.programName ; *s!='\0' ; s++) if (*s == '"') *s = '\0';
	for (s=cl=mainGlobs.programName ; *cl!='\0' ; cl++) if (*cl == '.') s = cl+1;
	if (s != mainGlobs.programName) {
		::_strupr(s);
		if (s = std::strstr(mainGlobs.programName, ".EXE")) *s = '\0';
	}

	mainGlobs.className = mainGlobs.programName;
	mainGlobs.active = false;
	mainGlobs.exit = false;
	mainGlobs.stateSet = false;
	mainGlobs.hInst = hInstance;
	mainGlobs.fixedFrameTiming = 0.0f;
	mainGlobs.flags = MainFlags::MAIN_FLAG_NONE;

	if (Registry_GetValue(MAIN_PRODUCTREGISTRY, "StandardParameters", RegistryValue::String, tempStr, sizeof(tempStr))) {
		std::sprintf(commandLine, "%s %s", lpCmdLine, tempStr);
	} else std::sprintf(commandLine, "%s", lpCmdLine);
	Main_ParseCommandLine(commandLine, &nosound, &insistOnCD);

	if (!Registry_GetValue(MAIN_PRODUCTREGISTRY, "NoHALMessage", RegistryValue::String, noHALMsg, sizeof(noHALMsg))) {
		std::sprintf(noHALMsg, "No DirectX 3D accelerator could be found.");
	}

	Error_Initialise();
	Mem_Initialise();
	File_Initialise(mainGlobs.programName, insistOnCD, MAIN_PRODUCTREGISTRY);
	Config_Initialise();
	Input_InitKeysAndDI();

	if (Main_InitApp(hInstance)) {
		DirectDraw_Initialise(mainGlobs.hWnd);
		if (Sound_Initialise(nosound) &&
			Init_Initialise(setup,
							mainGlobs.flags & MainFlags::MAIN_FLAG_DEBUGMODE,
							mainGlobs.flags & MainFlags::MAIN_FLAG_BEST,
							mainGlobs.flags & MainFlags::MAIN_FLAG_WINDOW,
							noHALMsg))
		{
			Animation_Initialise(DirectDraw());
			Draw_Initialise(nullptr);
			Gods_Go(mainGlobs.programName);

			if (mainGlobs.stateSet) {
				if (mainGlobs.currState.Initialise != nullptr) {
					if (!mainGlobs.currState.Initialise()) {
						Error_Warn(true, "Initialisation function failed...");
						mainGlobs.currState.Initialise = nullptr;
						mainGlobs.currState.MainLoop = nullptr;
						mainGlobs.currState.Shutdown = nullptr;
					}
				}

				if (mainGlobs.currState.MainLoop != nullptr) {
					time = 1.0f;
					lastTime = ::timeGetTime();

					while (!mainGlobs.exit) {
						INPUT.lClicked = false;
						INPUT.rClicked = false;
						INPUT.lDoubleClicked = false;
						INPUT.rDoubleClicked = false;

						Main_HandleIO();
						if (mainGlobs.flags & MainFlags::MAIN_FLAG_FULLSCREEN) mainGlobs.active = true;

						Input_ReadKeys();
						Input_ReadMouse2();

						if (!mainGlobs.currState.MainLoop(time)) mainGlobs.exit = true;

						Graphics_Finalise3D();
						DirectDraw_Flip();
						mainGlobs.flags &= ~MainFlags::MAIN_FLAG_UPDATED;

						if (mainGlobs.flags & MainFlags::MAIN_FLAG_DUMPMODE) {
							time = STANDARD_FRAMERATE / 30.0f;
						} else if (mainGlobs.flags & MainFlags::MAIN_FLAG_PAUSED) {
							time = 0.0f;
							lastTime = ::timeGetTime();
						} else if (0.0f == mainGlobs.fixedFrameTiming) {
							currTime = ::timeGetTime();
							time = (real32)(currTime - lastTime) * 0.025f;
							lastTime = currTime;
							if (time > 3.0f) time = 3.0f;
						} else {
							time = mainGlobs.fixedFrameTiming;
							lastTime = ::timeGetTime();
						}
					}
				}

				if (mainGlobs.currState.Shutdown != nullptr) mainGlobs.currState.Shutdown();

			} else Error_Warn(true, "No State Set: Exiting...");
		} else Error_Warn(true, "Initialisation Failed: Exiting...");
		DirectDraw_Shutdown();
		::DestroyWindow(mainGlobs.hWnd);
	} else Error_Warn(true, "Unable to initialise window");

	Input_ReleaseKeysAndDI();
	Config_Shutdown();
	Mem_Shutdown(false);
	Error_CloseLog();
	Error_Shutdown();

	return 0;

}


// <LegoRR.exe @00477bf0>

void __cdecl Gods98::Main_ParseCommandLine(const char* lpCmdLine, OUT bool32* nosound, OUT bool32* insistOnCD)
{
	const char* argPos;

	argPos = Util_StrIStr(lpCmdLine, "-insistOnCD");
	if (argPos != nullptr) {
		*insistOnCD = 1;
	}
	argPos = Util_StrIStr(lpCmdLine, "-nosound");
	if (argPos != nullptr) {
		*nosound = 1;
	}
	argPos = Util_StrIStr(lpCmdLine, "-debug");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_DEBUGMODE;
	}
	argPos = Util_StrIStr(lpCmdLine, "-nm");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_DONTMANAGETEXTURES;
	}
	argPos = Util_StrIStr(lpCmdLine, "-ftm");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_FORCETEXTUREMANAGEMENT;
	}
	argPos = Util_StrIStr(lpCmdLine, "-fvf");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_FORCEVERTEXFOG;
	}
	argPos = Util_StrIStr(lpCmdLine, "-best");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_BEST;
	}
	argPos = Util_StrIStr(lpCmdLine, "-window");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_WINDOW;
	}
	argPos = Util_StrIStr(lpCmdLine, "-dualmouse");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_DUALMOUSE;
	}
	argPos = Util_StrIStr(lpCmdLine, "-debugcomplete");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_DEBUGCOMPLETE;
	}
	argPos = Util_StrIStr(lpCmdLine, "-testercall");
	if (argPos != nullptr) {
		mainGlobs.programmerLevel = 2;
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_TESTERCALL;
	}
	argPos = Util_StrIStr(lpCmdLine, "-testlevels");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_LEVELSOPEN;
	}
	argPos = Util_StrIStr(lpCmdLine, "-reducesamples");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_REDUCESAMPLES;
	}
	argPos = Util_StrIStr(lpCmdLine, "-showversion");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_SHOWVERSION;
	}
	argPos = Util_StrIStr(lpCmdLine, "-reduceanimation");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_REDUCEANIMATION;
	}
	argPos = Util_StrIStr(lpCmdLine, "-reducepromeshes");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_REDUCEPROMESHES;
	}
	argPos = Util_StrIStr(lpCmdLine, "-reduceflics");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_REDUCEFLICS;
	}
	argPos = Util_StrIStr(lpCmdLine, "-reduceimages");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_REDUCEIMAGES;
	}
	argPos = Util_StrIStr(lpCmdLine, "-startlevel");
	if (argPos != nullptr) {
		const char* p = argPos + 0xb;
		int i = 0;
		while (*p != '\0' && *p == ' ') {
			p++;
		}
		while (*p != '\0' && *p != ' ') {
			mainGlobs.startLevel[i] = *p;
			i++;
			p++;
		}
		mainGlobs.startLevel[i] = '\0';
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_STARTLEVEL;
	}
	argPos = Util_StrIStr(lpCmdLine, "-flags");
	if (argPos != nullptr) {
		mainGlobs.clFlags = std::atoi(argPos + 6);
	}
	argPos = Util_StrIStr(lpCmdLine, "-fpslock");
	if (argPos != nullptr) {
		uint32 fpsLock = std::atoi(argPos + 8);
		if (fpsLock != 0) {
			mainGlobs.fixedFrameTiming = STANDARD_FRAMERATE / (real32)fpsLock;
		}
	}
	argPos = Util_StrIStr(lpCmdLine, "-programmer");
	if (argPos != nullptr) {
		mainGlobs.programmerLevel = std::atoi(argPos + 0xb);
		if (mainGlobs.programmerLevel == 0) {
			mainGlobs.programmerLevel = 1;
		}
	} else {
		mainGlobs.programmerLevel = 0;
	}
	argPos = Util_StrIStr(lpCmdLine, "-cleansaves");
	if (argPos != nullptr) {
		mainGlobs.flags = mainGlobs.flags | MainFlags::MAIN_FLAG_CLEANSAVES;
	}
}

// <LegoRR.exe @00477f30>

void __cdecl Gods98::Main_LoopUpdate(bool32 clear)
{
	Main_HandleIO();
	Input_ReadKeys();
	Input_ReadMouse2();
	Graphics_Finalise3D();
	DirectDraw_Flip();
	if (clear) ((void (__cdecl*)(const Area2F*, uint32))DirectDraw_Clear)(nullptr, 0);
	mainGlobs.flags &= ~MainFlags::MAIN_FLAG_UPDATED;
}

// <LegoRR.exe: no separate copy>
Gods98::MainCLFlags __cdecl Gods98::noinline(Main_GetCLFlags)(void)
{
	return Main_GetCLFlags();
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl Gods98::Main_SetState(const Main_State* state)
{

	/// TODO: This is a good place to setup wrapping around Main_State functions.
	///  function pointers allow using original functions without overwriting the assembly.
	if (state != nullptr) {
		mainGlobs.currState = *state;
		mainGlobs.stateSet = true;
		return true;
	}
	return false;
}


/// Unused; kept so VC5 numbers this file's symbols as before.
extern "C" uint32 g_debugFrozenTime;

// <LegoRR.exe @00478000>

uint32 __cdecl Gods98::Main_GetTime(void)
{

	return legacy::timeGetTime();

}

// <LegoRR.exe @00478010>
bool32 __cdecl Gods98::Main_DispatchMessage(const MSG* msg)
{

	if ((mainGlobs.flags & MainFlags::MAIN_FLAG_FULLSCREEN) &&
		(msg->message == WM_ACTIVATEAPP || msg->message == WM_SYSKEYDOWN ||
		 msg->message == WM_SYSKEYUP)) return false;
	else return true;
}

// <LegoRR.exe @00478040>

void __cdecl Gods98::Main_HandleIO(void)
{
	MSG msg;

	int hasMessage = ::PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE);
	while (hasMessage != 0) {
		bool32 shouldDispatch = Main_DispatchMessage(&msg);
		if (shouldDispatch != 0) {
			::TranslateMessage(&msg);
			::DispatchMessageA(&msg);
		}
		hasMessage = ::PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE);
	}
}

// <LegoRR.exe @004780b0>

void __cdecl Gods98::Main_SetupDisplay(bool32 fullScreen, uint32 xPos, uint32 yPos, uint32 width, uint32 height)
{
	RECT rect;

	mainGlobs.appWidth = width;
	mainGlobs.appHeight = height;
	if (fullScreen) mainGlobs.flags |= MainFlags::MAIN_FLAG_FULLSCREEN;

	Error_FullScreen(fullScreen);

	if (!fullScreen) {
		rect.left = xPos;
		mainGlobs.style = WS_POPUP | WS_SYSMENU | WS_CAPTION;
		rect.top = yPos;
		rect.right = width + xPos;
		rect.bottom = height + yPos;

		Main_AdjustWindowRect((Rect2I*) &rect);

		::SetWindowLongA(mainGlobs.hWnd, GWL_STYLE, mainGlobs.style);
		::SetWindowPos(mainGlobs.hWnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);

		::ShowCursor(false);

	}
	else {
		HWND hWndDesktop = ::GetDesktopWindow();

		::GetWindowRect(hWndDesktop, &rect);

		::SetWindowPos(mainGlobs.hWnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);

		::SetCursor(nullptr);

	}

	::ShowWindow(mainGlobs.hWnd, SW_SHOW);
	::SetActiveWindow(mainGlobs.hWnd);
}

// <LegoRR.exe @00478310>

void __cdecl Gods98::Main_AdjustWindowRect(IN OUT Rect2I* rect)
{
	if (!(mainGlobs.flags & MainFlags::MAIN_FLAG_FULLSCREEN)) {
		::AdjustWindowRect(reinterpret_cast<RECT*>(rect), mainGlobs.style, false);
	}
}

// <LegoRR.exe @004783d0>
void __cdecl Gods98::Main_SetTitle(const char* title)
{

	::SetWindowTextA(mainGlobs.hWnd, title);
}

// <LegoRR.exe @004783f0>

bool32 __cdecl Gods98::Main_InitApp(HINSTANCE hInstance)
{
	WNDCLASSA wndClass;

	wndClass.style = CS_DBLCLKS;
	wndClass.lpfnWndProc = Main_WndProc;
	wndClass.cbClsExtra = 0;
	wndClass.cbWndExtra = 0;
	wndClass.hInstance = hInstance;
	wndClass.hIcon = nullptr;
	wndClass.hCursor = nullptr;
	wndClass.hbrBackground = nullptr;
	wndClass.lpszMenuName = nullptr;
	wndClass.lpszClassName = mainGlobs.className;

	if (::RegisterClassA(&wndClass)) {
		mainGlobs.hWnd = ::CreateWindowExA(WS_EX_APPWINDOW, mainGlobs.className, "",
			WS_POPUP | WS_SYSMENU,
			0, 0, 100, 100,
			nullptr, nullptr, hInstance, nullptr);

		if (mainGlobs.hWnd != nullptr) {
			::SetFocus(mainGlobs.hWnd);
			return 1;
		}

		::MessageBoxA(nullptr, "Unable to Create Main Window", "Fatal Error", 0);
		return 0;
	}

	::MessageBoxA(nullptr, "Unable to register window class", "Fatal Error", 0);
	return 0;
}

// <LegoRR.exe @004784c0>
LRESULT __cdecl Gods98::Main_WndProc_Fullscreen(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{

	// Stock body: no window callback; both merged-mouse cases fall through into WM_LBUTTONDBLCLK.
	switch (message)
	{
	case WM_KEYDOWN:
	case WM_KEYUP:
		return 0;

	case WM_MOUSEMOVE:
		return 0;

	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
		if (mainGlobs.flags & MainFlags::MAIN_FLAG_DUALMOUSE) {
			switch (message)
			{
			case WM_LBUTTONDOWN:
				INPUT.mslb = INPUT.lClicked = true;
				return 0;
			case WM_LBUTTONUP:
				INPUT.mslb = INPUT.lClicked = false;
				return 0;
			case WM_RBUTTONDOWN:
				INPUT.msrb = INPUT.rClicked = true;
				return 0;
			case WM_RBUTTONUP:
				INPUT.msrb = INPUT.rClicked = false;
				return 0;
			}
		}
		else {
			switch (message)
			{
			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
				if (!INPUT.mslb) {
					INPUT.lClicked = true;
					INPUT.rClicked = true;
				}
				INPUT.mslb = INPUT.msrb = true;
				break;
			case WM_LBUTTONUP:
			case WM_RBUTTONUP:
				INPUT.lClicked = false;
				INPUT.rClicked = false;
				INPUT.mslb = INPUT.msrb = false;
				break;
			}
		}

	case WM_LBUTTONDBLCLK:
		INPUT.lDoubleClicked = true;
		return 0;
	case WM_RBUTTONDBLCLK:
		INPUT.rDoubleClicked = true;
		return 0;

	case WM_CLOSE:
		mainGlobs.exit = true;
		break;
	case WM_QUIT:
	case WM_DESTROY:
		mainGlobs.exit = true;
		break;

	case WM_SIZE:
	case WM_MOVE:
		return 0;

	case WM_ACTIVATE:
		return 0;

	case WM_ACTIVATEAPP:
		mainGlobs.active = (bool32) wParam;
		return 0;

	case WM_PAINT:
	case WM_CREATE:
	case WM_COMMAND:
		break;

	case WM_WINDOWPOSCHANGING:
		{
			WINDOWPOS *pos = (WINDOWPOS *) lParam;
			pos->flags &= ~(SWP_NOOWNERZORDER);
			return 0;
		}

	case WM_ENTERMENULOOP:
		return 0;
	case WM_EXITMENULOOP:
		return 0;
	case WM_NCACTIVATE:
		return 0;
	case WM_SYSKEYDOWN:
		return 0;
	}
	return ::DefWindowProcA(hWnd, message, wParam, lParam);

}

// <LegoRR.exe @004786c0>
LRESULT __cdecl Gods98::Main_WndProc_Windowed(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{

	// Stock body: no window callback; every mouse case falls through into WM_LBUTTONDBLCLK
	// (sibling of the matched Main_WndProc_Fullscreen vanilla body).
	switch (message)
	{
	case WM_CLOSE:
		mainGlobs.exit = true;
		break;
	case WM_QUIT:
		mainGlobs.exit = true;
		break;
	case WM_DESTROY:
		mainGlobs.exit = true;
		break;

	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
		if (mainGlobs.flags & MainFlags::MAIN_FLAG_DUALMOUSE) {
			switch (message)
			{
			case WM_LBUTTONDOWN:
				::SetCapture(hWnd);
				INPUT.mslb = INPUT.lClicked = true;
				break;
			case WM_LBUTTONUP:
				::ReleaseCapture();
				INPUT.mslb = INPUT.lClicked = false;
				break;
			case WM_RBUTTONDOWN:
				INPUT.msrb = INPUT.rClicked = true;
				break;
			case WM_RBUTTONUP:
				INPUT.msrb = INPUT.rClicked = false;
				break;
			}
		}
		else {
			switch (message)
			{
			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
				::SetCapture(hWnd);
				if (!INPUT.mslb) {
					INPUT.lClicked = true;
					INPUT.rClicked = true;
				}
				INPUT.mslb = INPUT.msrb = true;
				break;
			case WM_LBUTTONUP:
			case WM_RBUTTONUP:
				::ReleaseCapture();
				INPUT.lClicked = false;
				INPUT.rClicked = false;
				INPUT.mslb = INPUT.msrb = false;
				break;
			}
		}

	case WM_LBUTTONDBLCLK:
		INPUT.lDoubleClicked = true;
		break;
	case WM_RBUTTONDBLCLK:
		INPUT.rDoubleClicked = true;
		break;

	case WM_ACTIVATEAPP:
		mainGlobs.active = (bool32) wParam;
		return 0;

	case WM_ACTIVATE:
		break;

	default:
		return ::DefWindowProcA(hWnd, message, wParam, lParam);
	}
	return 0;

}

// <LegoRR.exe @00478880>

LRESULT __stdcall Gods98::Main_WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{

	if (mainGlobs.flags & MainFlags::MAIN_FLAG_FULLSCREEN) {
		return Main_WndProc_Fullscreen(hWnd, message, wParam, lParam);
	}
	else {
		return Main_WndProc_Windowed(hWnd, message, wParam, lParam);
	}

}

// <LegoRR.exe @00478980>
bool32 __cdecl Gods98::Main_SetCDVolume(real32 leftVolume, real32 rightVolume)
{

	return Main_CDVolume(&leftVolume, &rightVolume, true);
}

// <LegoRR.exe @004789a0>
bool32 __cdecl Gods98::Main_GetCDVolume(OUT real32* leftVolume, OUT real32* rightVolume)
{

	return Main_CDVolume(leftVolume, rightVolume, false);
}

// <LegoRR.exe @004789c0>

bool32 __cdecl Gods98::Main_CDVolume(IN OUT real32* leftVolume, IN OUT real32* rightVolume, bool32 set)
{
	uint32 deviceCount = ::mixerGetNumDevs();
	bool32 result = false;

	if (set) {
		if (*leftVolume  > 1.0f) *leftVolume  = 1.0f;
		if (*leftVolume  < 0.0f) *leftVolume  = 0.0f;
		if (*rightVolume > 1.0f) *rightVolume = 1.0f;
		if (*rightVolume < 0.0f) *rightVolume = 0.0f;
	}

	for (uint32 devID = 0; devID < deviceCount; devID++) {

		HMIXER hMixer;
		if (::mixerOpen(&hMixer, devID, 0, 0, 0) != MMSYSERR_NOERROR)
			continue;

		MIXERCAPS caps;
		std::memset(&caps, 0, sizeof(caps));
		::mixerGetDevCapsA(devID, &caps, sizeof(caps));

		for (uint32 destID = 0; destID < caps.cDestinations; destID++) {

			MIXERLINE mixerLine;
			std::memset(&mixerLine, 0, sizeof(mixerLine));
			mixerLine.cbStruct = sizeof(mixerLine);
			mixerLine.dwDestination = destID;

			if (::mixerGetLineInfoA((HMIXEROBJ)hMixer, &mixerLine, MIXER_GETLINEINFOF_DESTINATION) != MMSYSERR_NOERROR)
				continue;

			uint32 cConnections = mixerLine.cConnections;

			for (uint32 connID = 0; connID < cConnections; connID++) {

				mixerLine.cbStruct = sizeof(mixerLine);
				mixerLine.dwDestination = destID;
				mixerLine.dwSource = connID;

				if (::mixerGetLineInfoA((HMIXEROBJ)hMixer, &mixerLine, MIXER_GETLINEINFOF_SOURCE) != MMSYSERR_NOERROR ||
					mixerLine.dwComponentType != MIXERLINE_COMPONENTTYPE_SRC_COMPACTDISC)
				{
					continue;
				}

				MIXERLINECONTROLS controls;
				MIXERCONTROL* ctrlList;

				std::memset(&controls, 0, sizeof(controls));
				controls.cbStruct = sizeof(controls);
				controls.dwLineID = mixerLine.dwLineID;
				controls.cControls = mixerLine.cControls;
				controls.cbmxctrl = sizeof(MIXERCONTROL);

				ctrlList = (MIXERCONTROL*)Mem_Alloc(controls.cControls * sizeof(MIXERCONTROL));
				controls.pamxctrl = ctrlList;

				if (::mixerGetLineControlsA((HMIXEROBJ)hMixer, &controls, MIXER_GETLINECONTROLSF_ALL) == MMSYSERR_NOERROR) {
					MIXERCONTROL* ctrl = ctrlList;
					for (uint32 ctrlLoop = 0; ctrlLoop < mixerLine.cControls; ctrlLoop++, ctrl++) {

						if ((ctrl->dwControlType & 0x50000000) == 0 ||
							(ctrl->dwControlType & 0x50030001) == 0)
						{
							continue;
						}

						MIXERCONTROLDETAILS_UNSIGNED* valueList;
						MIXERCONTROLDETAILS details;
						DWORD ctrlID = ctrl->dwControlID;

						std::memset(&details, 0, sizeof(details));
						details.cbStruct = sizeof(details);
						details.cChannels = mixerLine.cChannels;
						details.dwControlID = ctrlID;
						details.cbDetails = sizeof(*valueList);
						details.hwndOwner = NULL;

						valueList = (MIXERCONTROLDETAILS_UNSIGNED*)Mem_Alloc(mixerLine.cChannels * sizeof(*valueList));
						details.paDetails = valueList;

						if (set) {
							uint32 uwVolumeL = (uint32)(*leftVolume * (ctrl->Bounds.dwMaximum - ctrl->Bounds.dwMinimum)) + ctrl->Bounds.dwMinimum;
							uint32 uwVolumeR = (uint32)(*rightVolume * (ctrl->Bounds.dwMaximum - ctrl->Bounds.dwMinimum)) + ctrl->Bounds.dwMinimum;
							if (mixerLine.cChannels == 2) {
								valueList[0].dwValue = uwVolumeL;
								valueList[1].dwValue = uwVolumeR;
							}
							else {
								for (uint32 vLoop = 0; vLoop < mixerLine.cChannels; vLoop++)
									valueList[vLoop].dwValue = (uwVolumeR + uwVolumeL) >> 1;
							}
							if (::mixerSetControlDetails((HMIXEROBJ)hMixer, &details, 0) == MMSYSERR_NOERROR) {
								result = true;
							}
						}
						else {
							if (::mixerGetControlDetailsA((HMIXEROBJ)hMixer, &details, 0) == MMSYSERR_NOERROR) {
								*leftVolume = (real32)(valueList[0].dwValue - ctrl->Bounds.dwMinimum) /
									(real32)(ctrl->Bounds.dwMaximum - ctrl->Bounds.dwMinimum);
								if (mixerLine.cChannels == 2)
									*rightVolume = (real32)(valueList[1].dwValue - ctrl->Bounds.dwMinimum) /
										(real32)(ctrl->Bounds.dwMaximum - ctrl->Bounds.dwMinimum);
								else
									*rightVolume = *leftVolume;
								result = true;
							}
						}

						Mem_Free(valueList);
					}
				}
				Mem_Free(ctrlList);
			}
		}

		::mixerClose(hMixer);
	}

	return result;
}


void __cdecl Gods98::Main_AdvanceFrame(void)
{
	Main_SetAdvanceFrames(1);
}

#pragma endregion
