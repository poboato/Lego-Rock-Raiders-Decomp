// Main.h : 
//
/// APIS: IDirect3DRM3, IDirect3DRMDevice3, 
///       IDirect3DDevice3
///       IDirectDraw4, IDirectDrawSurface4
/// DEPENDENCIES: Animation, Config, DirectDraw, Draw, Files, Input, Registry,
///               Sound, Utils, Init, Gods_Go, (Dxbug, Errors, Fonts, Images, Memory)
/// DEPENDENTS: ...

#pragma once

#include "../platform/windows.h"

#include "../common.h"
#include "geometry.h"

/**********************************************************************************
 ******** Forward Global Namespace Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct IDirect3DRM3;
struct IDirect3DRMDevice3;
struct IDirect3DDevice3;

#pragma endregion

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

#pragma endregion

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef bool32 (__cdecl* MainStateInitialise)(void);
typedef bool32 (__cdecl* MainStateMainLoop)(real32 elapsedTime);
typedef void (__cdecl* MainStateShutdown)(void);
// (unused)
typedef void (__cdecl* MainWindowCallback)(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define GRAPHICS_MAXRENDERSTATES			200

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

flags_scoped(MainFlags) : uint32
{
	MAIN_FLAG_NONE						= 0,

	MAIN_FLAG_UPDATED					= 0x1,			// (runtime) D3D (retained) engine has been updated this loop
	MAIN_FLAG_FULLSCREEN				= 0x2,			// (runtime) App is in fullscreen mode
	MAIN_FLAG_VIDEOTEXTURE				= 0x4,			// (runtime) Set if `device->flags & GRAPHICS_DEVICE_FLAG_VIDEOTEXTURE`
	MAIN_FLAG_MIPMAPENABLED				= 0x8,			// (runtime) 
	MAIN_FLAG_PAUSED					= 0x10,			// (runtime) Game loop elapsed time is 0.0 (different from in-game pause)
	MAIN_FLAG_DONTMANAGETEXTURES		= 0x20,			// -nm : (runtime: Set if not -ftm)
	MAIN_FLAG_BEST						= 0x40,			// -best : Choose best-fit driver/device/screen mode on startup
	MAIN_FLAG_DUMPMODE					= 0x80,			// (runtime)
	MAIN_FLAG_WINDOW					= 0x100,		// -window : App WILL launch in windowed mode with -best
	MAIN_FLAG_STARTLEVEL				= 0x200,		// -startlevel : mainGlobs.startLevel buffer is valid
	MAIN_FLAG_CLEANSAVES				= 0x400,		// -cleansaves : Remove all save data
	MAIN_FLAG_SAVELANGFILE				= 0x800,		// -langsuffix : (disabled)
	MAIN_FLAG_LANGDUMPUNKNOWN			= 0x1000,		// -langdump : (disabled)
	MAIN_FLAG_DEBUGMODE					= 0x2000,		// -debug : Basic debug mode features
	MAIN_FLAG_DUALMOUSE					= 0x4000,		// -dualmouse : 
	MAIN_FLAG_DEBUGCOMPLETE				= 0x8000,		// -debugcomplete : full debug mode features, triggers -debug
	MAIN_FLAG_TESTERCALL				= 0x10000,		// -testercall : Similar to -testlevels, but with extended behaviour
	MAIN_FLAG_LEVELSOPEN				= 0x20000,		// -testlevels : All levels are unlocked
	MAIN_FLAG_FORCETEXTUREMANAGEMENT	= 0x40000,		// -ftm : 
	MAIN_FLAG_FORCEVERTEXFOG			= 0x80000,		// -fvf : 
	MAIN_FLAG_REDUCESAMPLES				= 0x100000,		// -reducesamples : '!' key prefix ignores Samples
	MAIN_FLAG_SHOWVERSION				= 0x200000,		// -showversion : 
	MAIN_FLAG_REDUCEANIMATION			= 0x400000,		// -reduceanimation : '!' key prefix ignores Animations
	MAIN_FLAG_REDUCEPROMESHES			= 0x800000,		// -reducepromeshes : '!' key prefix ignores Promeshes(?)
	MAIN_FLAG_REDUCEFLICS				= 0x1000000,	// -reduceflics : '!' key prefix ignores Flics (.flh)
	MAIN_FLAG_REDUCEIMAGES				= 0x2000000,	// -reduceimages : '!' key prefix ignores Images
};
flags_scoped_end_at(MainFlags, 0x4, 103);

// Experimental commandline flags used by LegoRR
flags_scoped(MainCLFlags) : uint32
{
	CL_FLAG_NONE		= 0,

	// Blocks will fade between textures. Looks neat with Power Paths lighting up with power.
	// Only seems to work correctly with -ftm(?) commandline option.
	// Otherwise there's just a delay, then instant-texture-change.
	CL_FLAG_BLOCKFADE	= 0x8000,
};
flags_scoped_end_at(MainCLFlags, 0x4, 116);

// We can safely hardcode these values since D3DRM won't change
// same as enum Main_Quality (just different symbol names)
// (unused for now, until Graphics can be untangled from Main)
enum class Graphics_FogMethod : uint32
{
	Vertex = 0x1, // = D3DRMFOGMETHOD_VERTEX,
	Table  = 0x2, // = D3DRMFOGMETHOD_TABLE,
	Any    = 0x4, // = D3DRMFOGMETHOD_ANY,
};
assert_sizeof_at(Graphics_FogMethod, 0x4, 128);

// same as enum Main_Quality (just different symbol names)
enum class Graphics_Quality : uint32
{
	Wireframe = 0, // (placeholder: D3DRMRENDER_WIREFRAME)
	UnlitFlat = 1, // (placeholder: D3DRMRENDER_UNLITFLAT) lighting not supported by immediate mode, same as Flat
	Flat      = 2, // (placeholder: D3DRMRENDER_FLAT)
	Gouraud   = 3, // (placeholder: D3DRMRENDER_GOURAUD)
	Phong     = 4,

	Count,

	/*/// OLD:
	WIREFRAME      = 0,
	UNLITFLATSHADE = 1,
	FLATSHADE      = 2,
	GOURAUDSHADE   = 3,
	PHONGSHADE     = 4,*/
};
assert_sizeof_at(Graphics_Quality, 0x4, 149);


enum class CursorVisibility
{
	Never,		// Never show the mouse cursor over the window or its border.
	TitleBar,	// Show mouse cursor over the title bar (and system menu).
	Always,		// Always show mouse cursor, even when inside the client area.

	Count,

	Default = Never,
};


enum class CursorClipping
{
	Off,		// Never clip the cursor.
	MenuArea,	// Clip the cursor and allow accessing the system menu bar.
	GameArea,	// Clip the cursor and prevent accessing the system menu bar.

	Count,

	Default = Off,
};

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Main_State
{
	/*0,4*/ MainStateInitialise Initialise;
	/*4,4*/ MainStateMainLoop MainLoop;
	/*8,4*/ MainStateShutdown Shutdown;
	/*c*/
};
assert_sizeof_at(Main_State, 0xc, 191);

struct Graphics_StateChangeData
{
	/*0,4*/ uint32 origValue;
	/*4,4*/ bool32 changed;
	/*8*/
};
assert_sizeof_at(Graphics_StateChangeData, 0x8, 200);

struct Main_Globs
{
	/*000,4*/	HWND hWnd;					// [WND] Handle for the LegoRR window
	/*004,4*/	HINSTANCE hInst;			// [WND] Handle for the LegoRR module/instance

	// [mandatory address]
	/*008,4*/	bool32 active;				// App has focus (forced to true for FullScreen)

	/*00c,4*/	bool32 exit;				// App will quit at the end of the current WinMain loop
	/*010,4*/	const char* className;		// [WND] Name of the window class
	/*014,100*/	char programName[256];		// Name of the program (with ".exe" stripped)
	/*114,4*/	IDirect3DRM3* lpD3DRM;		// [D3DRM] engine
	/*118,4*/	IDirect3DRMDevice3* device;	// [D3DRM] device
	/*11c,4*/	IDirect3DDevice3* imDevice;	// [D3D] engine
	/*120,4*/	/*Graphics_FogMethod*/ uint32 fogMethod;	// [D3DRM] scene fog method

	// [mandatory address]
	/*124,4*/	uint32 appWidth;			// App resolution width
	/*128,4*/	uint32 appHeight;			// App resolution height

	/*12c,c*/	Main_State currState;		// State holding Initialise/MainLoop/Shutdown callbacks
	/*138,4*/	bool32 stateSet;			// currState has been initialised

	// [mandatory address]
	/*13c,4*/	real32 fixedFrameTiming;	// Enforced elapsed-time passed to currState.MainLoop

	/*140,640*/	Graphics_StateChangeData renderStateData[GRAPHICS_MAXRENDERSTATES];	// D3D (retained) render states
	/*780,4*/	uint32 style;				// [WND] Window (normal) style

	// [mandatory address]
	/*784,4*/	MainFlags flags;			// Command line options and dynamic runtime flags
	/*788,4*/	uint32 programmerLevel;

	/*78c,80*/	char startLevel[128];
	/*80c,80*/	char languageName[128];
	/*88c,4*/	MainCLFlags clFlags;		// Cmdline -flags for enabling WIP features
	/*890,4*/	HACCEL accels;				// [WND] Gods98 functionality has been modified and extended.
	/*894,4*/	MainWindowCallback windowCallback; // [WND]
	/*898*/
};
assert_sizeof_at(Main_Globs, 0x898, 243);


struct Main_Globs2
{
	/// STATE:
	bool32				cmdlineParsed;	// Main_ParseCommandLine has been called
	bool32				displaySetup;	// Main_SetupDisplay has been called

	/// USER-SPECIFIED:
	HICON				icon;			// Icon assigned to the titlebar and Windows taskbar
	HMENU				menu;			// System menu shown at the top of the window
	HCURSOR				cursor;			// (unused) Cursor shown over the window client area
	bool32				iconOwner;		// Cleanup is performed on icon
	bool32				menuOwner;		// Cleanup is performed on menu
	bool32				cursorOwner;	// Cleanup is performed on cursor
	bool32				accelsOwner;	// Cleanup is performed on accels (accels is in mainGlobs)

	/// FIXES:
	CursorVisibility	cursorVisibility;	// Mouse cursor visibilty fix behaviour
	CursorClipping		cursorClipping;		// Trapping the cursor in the game window.

	/// CONTROL:
	sint32				advanceFrames;	// Number of frames to advance when in the Main_IsPaused state

	uint32				windowScale;
};

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00505800>
extern Main_Globs mainGlobs;


extern Main_Globs2 mainGlobs2;

#pragma endregion

/**********************************************************************************
 ******** Game Entry point
 **********************************************************************************/

#pragma region Entry point





// <LegoRR.exe: address not established>
void __cdecl Gods_Go(const char* programName);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions






inline sint32 Main_RenderScale() { return 1; } // the original always drew at one scale: `x *= 1` folds away

// This really needs to be moved once there's a better method for executing command line arguments.







inline sint32 Main_Scale() { return static_cast<sint32>(mainGlobs2.windowScale); }











__inline HACCEL Main_GetAccel(void) { return mainGlobs.accels; }


__inline HICON Main_GetIcon(void) { return mainGlobs2.icon; }


__inline HMENU Main_GetMenu(void) { return mainGlobs2.menu; }


__inline CursorVisibility Main_GetCursorVisibility(void) { return mainGlobs2.cursorVisibility; }


__inline CursorClipping Main_GetCursorClipping(void) { return mainGlobs2.cursorClipping; }


__inline bool32 Main_IsWindowSetup(void) { return mainGlobs.hWnd != nullptr; }


__inline bool32 Main_IsCommandLineParsed(void) { return mainGlobs2.cmdlineParsed; }


__inline bool32 Main_IsDisplaySetup(void) { return mainGlobs2.displaySetup; }





__inline bool32 Main_IsShowVersion(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_SHOWVERSION); }





__inline bool32 Main_IsLevelsOpen(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_LEVELSOPEN); }





__inline bool32 Main_IsTesterCall(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_TESTERCALL); }





__inline bool32 Main_IsDebugMode(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_DEBUGMODE); }





__inline bool32 Main_IsDebugComplete(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_DEBUGCOMPLETE); }





__inline bool32 Main_IsDualMouse(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_DUALMOUSE); }





__inline bool32 Main_IsDumpMode(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_DUMPMODE); }





__inline bool32 Main_IsCLBlockFade(void) { return (mainGlobs.clFlags & MainCLFlags::CL_FLAG_BLOCKFADE); }





__inline bool32 Main_IsCLFlag(MainCLFlags clFlag) { return (mainGlobs.clFlags & clFlag); }











__inline bool32 Main_IsClosing(void) { return mainGlobs.exit; }


__inline void Main_CloseApp(bool32 close) { mainGlobs.exit = close; }

// Gets if the `MAIN_FLAG_FULLSCREEN` flag is set.
// <inlined>
__inline bool32 Main_FullScreen(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_FULLSCREEN); }

// <inlined>
__inline HWND Main_hWnd(void) { return mainGlobs.hWnd; }

// <inlined>
__inline HINSTANCE Main_hInst(void) { return mainGlobs.hInst; }

// <inlined>
__inline bool32 Main_AppActive(void) { return mainGlobs.active; }

// <inlined>
__inline MainFlags Main_GetFlags(void) { return mainGlobs.flags; }

// <LegoRR.exe: address not established>
uint32 __cdecl noinline(Main_ProgrammerMode)(void);
__inline uint32 Main_ProgrammerMode(void) { return mainGlobs.programmerLevel; }


__inline void Main_SetProgrammerMode(uint32 mode) { mainGlobs.programmerLevel = mode; }

// <LegoRR.exe: address not established>
const char* __cdecl noinline(Main_GetStartLevel)(void);
__inline const char* Main_GetStartLevel(void) { return (mainGlobs.flags & MainFlags::MAIN_FLAG_STARTLEVEL) ? mainGlobs.startLevel : nullptr; }

// <LegoRR.exe: address not established>
sint32 __cdecl noinline(appWidth)(void);
__inline sint32 appWidth(void) { return mainGlobs.appWidth; }

// <LegoRR.exe: address not established>
sint32 __cdecl noinline(appHeight)(void);
__inline sint32 appHeight(void) { return mainGlobs.appHeight; }






// <LegoRR.exe @004777a0>
sint32 __stdcall Main_WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
							  _In_ LPSTR     lpCmdLine, _In_     sint32    nCmdShow);

// <missing>
__declspec(noreturn) void __cdecl Main_Exit(void);




// <LegoRR.exe @00477bf0>
void __cdecl Main_ParseCommandLine(const char* lpCmdLine, OUT bool32* nosound, OUT bool32* insistOnCD);







// <LegoRR.exe @00477f30>
void __cdecl Main_LoopUpdate(bool32 clear);




// <LegoRR.exe: address not established>
__inline MainCLFlags Main_GetCLFlags(void) { return mainGlobs.clFlags; }
MainCLFlags __cdecl noinline(Main_GetCLFlags)(void);


__inline void Main_SetCLFlags(MainCLFlags clFlags) { mainGlobs.clFlags = clFlags; }

// <LegoRR.exe: address not established>
bool32 __cdecl Main_SetState(const Main_State* state);

// <LegoRR.exe @00478000>
uint32 __cdecl Main_GetTime(void);




// <LegoRR.exe @00478010>
bool32 __cdecl Main_DispatchMessage(const MSG* msg);

// <LegoRR.exe @00478040>
void __cdecl Main_HandleIO(void);

// <LegoRR.exe @004780b0>
void __cdecl Main_SetupDisplay(bool32 fullScreen, uint32 xPos, uint32 yPos, uint32 width, uint32 height);

// <LegoRR.exe @00478310>
void __cdecl Main_AdjustWindowRect(IN OUT Rect2I* rect);







// <LegoRR.exe @004783d0>
void __cdecl Main_SetTitle(const char* title);

// <LegoRR.exe @004783f0>
bool32 __cdecl Main_InitApp(HINSTANCE hInstance);

// <LegoRR.exe @004784c0>
LRESULT __cdecl Main_WndProc_Fullscreen(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

// <LegoRR.exe @004786c0>
LRESULT __cdecl Main_WndProc_Windowed(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

// <LegoRR.exe @00478880>
LRESULT __stdcall Main_WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);







// <LegoRR.exe @00478980>
//bool32 __cdecl noinline(Main_SetCDVolume)(real32 leftVolume, real32 rightVolume);
bool32 __cdecl Main_SetCDVolume(real32 leftVolume, real32 rightVolume);

// <LegoRR.exe @004789a0>
//bool32 __cdecl noinline(Main_GetCDVolume)(OUT real32* leftVolume, OUT real32* rightVolume);
bool32 __cdecl Main_GetCDVolume(OUT real32* leftVolume, OUT real32* rightVolume);

// <LegoRR.exe @004789c0>
bool32 __cdecl Main_CDVolume(IN OUT real32* leftVolume, IN OUT real32* rightVolume, bool32 set);




























void __cdecl Main_AdvanceFrame(void);


void __cdecl Main_SetAdvanceFrames(sint32 frames);







#pragma endregion

}
