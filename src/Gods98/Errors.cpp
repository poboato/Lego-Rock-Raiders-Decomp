// Errors.cpp : 
//

#include "../platform/windows.h"
#include "../platform/dinput.h"
#include <process.h>				// _getpid()

#include "Files.h"

#include "Errors.h"


#define LOG_CONSOLEWINDOW

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00575ce0>
__declspec(selectany) Error_Globs errorGlobs = { 0 };
}

Gods98::Error_LogLevels Gods98::errorLogLevels = { false, true, true, true, true }; // Default log levels (Debug, Trace, Info, Warning, Fatal)

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Error_Initialise(void)
{

	errorGlobs.dumpFile = nullptr;
	errorGlobs.loadLogFile = nullptr;
	errorGlobs.loadErrorLogFile = nullptr;
	errorGlobs.redundantLogFile = nullptr;

	errorGlobs.fullScreen = false;

	// Initialised by global variable definition.
	//errorLogLevels.debugVisible = false;
	//errorLogLevels.traceVisible = true;
	//errorLogLevels.infoVisible  = true;
	//errorLogLevels.warnVisible  = true;
	//errorLogLevels.fatalVisible = true;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Error_FullScreen(bool32 on)
{

	errorGlobs.fullScreen = on;
}

// <LegoRR.exe @0048b290>
void __cdecl Gods98::Error_CloseLog(void)
{

	if (errorGlobs.dumpFile) File_Close(errorGlobs.dumpFile);
	if (errorGlobs.loadLogFile) File_Close(errorGlobs.loadLogFile);
	if (errorGlobs.loadErrorLogFile) File_Close(errorGlobs.loadErrorLogFile);

	errorGlobs.dumpFile = errorGlobs.loadLogFile = errorGlobs.loadErrorLogFile = nullptr;
}

// <LegoRR.exe @0048b2f0>
void __cdecl Gods98::Error_Shutdown(void)
{

	Error_CloseLog();

	if (errorGlobs.redundantLogFile = File_Open(errorGlobs.redundantLogName, "w"))
	{
		File_CheckRedundantFiles(errorGlobs.loadLogName);

		File_Close(errorGlobs.redundantLogFile);
	}
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @005764f8>
__declspec(selectany) char unused_005764f8[8] = { 0 };
}
