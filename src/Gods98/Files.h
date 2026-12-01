// Files.h : 
//
/// APIS: -
/// DEPENDENCIES: Errors, Memory, Registry, Utils, Wad
/// DEPENDENTS: Containers, Advisor, Creature, Bubble, Building, Dependencies, Effects,
///             Encyclopedia, FrontEnd, HelpWindow, Lego, LightEffects, Objective,
///             ObjInfo, Panel, Priorities, PTL, Rewards, Stats, Upgrade, Vehicle, Weapons

#pragma once

#include "../common.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef void (__cdecl* FileLoadCallback)(const char* filename, uint32 fileSize, void* data);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define MAX_WAD_BASE_PATH				1024

#define FILE_DATADIRNAME				"Data"
#define FILE_KEYFILENAME				"cd.key"
#define FILE_DELMEFILENAME				"delme.dat"
#define FILE_MAXPATH					260

#define FILE_DEBUG_RLISTSIZE			2000

#ifndef WAD_ERROR
#define WAD_ERROR						(static_cast<Wad_HandleValue>(-1))
#endif

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum class SeekOrigin : sint32
{
	Set     = 0, // SEEK_SET
	Current = 1, // SEEK_CUR
	End     = 2, // SEEK_END
};
assert_sizeof_at(SeekOrigin, 0x4, 60);

enum class FileSys : sint32
{
	Wad      = 0, // Wad file
	Standard = 1, // Standard C Libraries
	Error    = 2, // Error code
};
assert_sizeof_at(FileSys, 0x4, 69);

// Flags used to specify how and where a file is opened.
flags_scoped(FileFlags) : uint32
{
	FILE_FLAG_DATADIR      = 0x0,  // File path will have "<dataDir>\\" prepended.
	FILE_FLAG_EXEDIR       = 0x1,  // File path will have "<exeDir>\\" (current dir) prepended.
	FILE_FLAG_BASEDIR      = FILE_FLAG_EXEDIR, // Same as: FILE_FLAG_EXEDIR.
	FILE_FLAG_ABSOLUTEPATH = 0x2,  // File path will be used as-is.
								   // DO NOT USE THIS FLAG FOR USER-PROVIDED CONTENT.

	FILE_FLAGS_PATHMASK    = (FILE_FLAG_DATADIR|FILE_FLAG_EXEDIR|FILE_FLAG_ABSOLUTEPATH),

	FILE_FLAG_NOSTD        = 0x10, // Exclude looking in the standard file system.
	FILE_FLAG_NOWAD        = 0x20, // Exclude looking in WAD files.
								   // Used with: FILE_FLAG_DATADIR
	FILE_FLAG_NOCD         = 0x40, // Exclude looking in the CD file system.
								   // Used with: FILE_FLAG_DATADIR, FILE_FLAG_EXEDIR (FILE_FLAG_BASEDIR)

	FILE_FLAGS_ONLYSTD     = (FILE_FLAG_NOWAD|FILE_FLAG_NOCD),  // Only look in the standard file system.
	FILE_FLAGS_ONLYWAD     = (FILE_FLAG_NOSTD|FILE_FLAG_NOCD),  // Only look in WAD files.
	FILE_FLAGS_ONLYCD      = (FILE_FLAG_NOSTD|FILE_FLAG_NOWAD), // Only look in the CD file system.

	FILE_FLAG_NOVERIFY     = 0x80, // File path will not be checked for rogue ".\\" or "..\\" path parts.
								   // DO NOT USE THIS FLAG FOR USER-PROVIDED CONTENT.
								   // Used with: FILE_FLAG_DATADIR, FILE_FLAG_EXEDIR (FILE_FLAG_BASEDIR)

	FILE_FLAG_DEFAULTPRIORITY = 0x000,
	FILE_FLAG_DATAPRIORITY    = 0x100, // Will attempt to load from the dataDir before checking WAD files. (excludes CD files)
	FILE_FLAG_WADPRIORITY     = 0x200, // Will attempt to load from WAD files before checking the dataDir.

	FILE_FLAGS_PRIORITYMASK   = (FILE_FLAG_DEFAULTPRIORITY|FILE_FLAG_DATAPRIORITY|FILE_FLAG_WADPRIORITY),

	FILE_FLAGS_DEFAULT     = (FILE_FLAG_DATADIR|FILE_FLAG_DEFAULTPRIORITY), // Default flags used when not using File_<Function>2 calls.
};
flags_scoped_end_at(FileFlags, 0x4, 106);

#pragma endregion

/**********************************************************************************
 ******** Typedefs
 **********************************************************************************/

#pragma region Typedefs

#ifndef _WAD_HANDLEVALUE_TYPEDEF_
#define _WAD_HANDLEVALUE_TYPEDEF_
typedef sint32 Wad_HandleValue;
#endif

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

///////////////////////////////////////////////////////////////////////////////////////////
// Types and structures
//		FileSys - the file system used ie. wad or normal
//		WADFILE - structure to represent a wad file
//		File    - strucrure to represent a file (of either type)
///////////////////////////////////////////////////////////////////////////////////////////

struct WADFILE
{
	/*0,4*/ sint32 hFile;			// Handle to file in the wad
	/*4,4*/ sint32 streamPos;		// Position in stream of the file.  Indexes are from 0-length-1 inclusive.
	/*8,4*/ bool32 eof;				// Has the file hit EOF.
	/*c*/
};
assert_sizeof_at(WADFILE, 0xc, 143);

struct File
{
	/*0,4*/ FileSys type;
	/*4,4*/ union {
		FILE* std; // stored as `void*` in Gods98
		WADFILE* wad;
	};
	/*8*/
};
assert_sizeof_at(File, 0x8, 155);

struct File_Globs
{
	// (the WAD base path, 0x400 bytes, is an array of its own right before fileGlobs: s_wadBasePath in Files.cpp; offsets below count from it)
	/*400,400*/ char s_GetWadName_wadedName[MAX_WAD_BASE_PATH];
	/*800,104*/ char s_VerifyFilename_full[FILE_MAXPATH];
	/*904,4*/ FILE* s_ErrorFile_f;		// (address not known)
	// [globs: start]
	/*908,104*/ char dataDir[FILE_MAXPATH];
	/*a0c,4*/ FileLoadCallback loadCallback;
	/*a10,4*/ void* loadCallbackData;
	/*a14,1*/ char cdLetter;
	// [globs: end]
	/*a15,3*/ uint8 padding1[3]; // padding not needed, but included for safety
	/*a18,4*/ bool32 basePathSet;
	/*a1c,4*/ bool32 fileLogFileAccess;		// (address not known)
	/*a20*/
};
assert_sizeof_at(File_Globs, 0x620, 175);

struct FileCheck_Globs
{
	/*000000,1f4000*/ char loadedList[FILE_DEBUG_RLISTSIZE][1024]; // MAYBE USE LINKED LIST (...maybe!???)
	/*1f4000,4*/ uint32 numInList;
	/*1f4004*/
};
assert_sizeof_at(FileCheck_Globs, 0x1f4004, 184);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @004aaf00>
extern sint32 currWadHandle; // = -1;

// <LegoRR.exe: address not established>
extern File_Globs fileGlobs;

// <LegoRR.exe: address not established>
extern FileCheck_Globs checkGlobs;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define StdFile(f) ((FILE*)((f)->std))
#define WadFile(f) ((WADFILE*)((f)->wad))

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// multiple-uses (logf_removed)
// <LegoRR.exe @00484c90>
void __cdecl File_ErrorFile(const char* msg, ...);

// <LegoRR.exe @0047f130>
void __cdecl File_Initialise(const char* programName, bool32 insistOnCD, const char* registryLocation);

// <LegoRR.exe @0047f4f0>
bool32 __cdecl File_FindDataCD(void);

// This allows the translation from File paths into Wad names.
// <LegoRR.exe @0047f590>
bool32 __cdecl File_SetBaseSearchPath(const char* basePath);

// <LegoRR.exe @0047f600>
void __cdecl File_Error(const char* msg, ...);

// Extra functions for using with Wads.
// <LegoRR.exe @0047f640>
sint32 __cdecl File_LoadWad(const char* fName);







// <LegoRR.exe @0047f660>
bool32 __cdecl File_GetCDFilePath(IN OUT char* path, const char* fname);

// C library implementation

// <LegoRR.exe @0047f6a0>
void __cdecl File_MakeDir(const char* path);







// <LegoRR.exe @0047f6e0>
File* __cdecl File_Open(const char* fName, const char* mode);




// <LegoRR.exe @0047f850>
sint32 __cdecl File_Seek(File* f, sint32 pos, SeekOrigin mode);

// <LegoRR.exe @0047f980>
sint32 __cdecl File_Read(OUT void* buffer, sint32 size, sint32 count, File* f);

// <LegoRR.exe @0047fa50>
sint32 __cdecl File_Write(const void* buffer, sint32 size, sint32 count, File* f);

// <LegoRR.exe @0047fac0>
sint32 __cdecl File_Close(File* f);




// <LegoRR.exe @0047fb10>
sint32 __cdecl File_Tell(File* f);




// <LegoRR.exe @0047fb60>
bool32 __cdecl File_Exists(const char* fName);




// <LegoRR.exe @0047fc20>
sint32 __cdecl File_GetC(File* f);

// <LegoRR.exe @0047fca0>
sint32 __cdecl File_Length(File* f);

// <LegoRR.exe @0047fce0>
char* __cdecl File_InternalFGetS(OUT char* fgetsBuffer, sint32 num, File* f);

// <LegoRR.exe @0047fd40>
char* __cdecl File_GetS(OUT char* fgetsBuffer, sint32 num, File* f);

// <LegoRR.exe @0047fdb0>
sint32 __cdecl File_PrintF(File* f, const char* msg, ...);







// <LegoRR.exe @0047fe20>
FileSys __cdecl _File_GetSystem(File* f);

// <LegoRR.exe @0047fe30>
FileSys __cdecl _File_CheckSystem(const char* fName, const char* mode);




// <LegoRR.exe @0047fea0>
bool32 __cdecl _File_OpenWad(WADFILE* wad, const char* fName);

// <LegoRR.exe @0047fed0>
File* __cdecl _File_Alloc(FileSys fType);

// <LegoRR.exe @0047ff30>
void* __cdecl _File_Malloc(uint32 size);

// <LegoRR.exe @0047ff40>
void __cdecl _File_Free(void* ptr);

// <LegoRR.exe @0047ff50>
void __cdecl _File_Dealloc(File* file);

// <LegoRR.exe @0047ffc0>
const char* __cdecl _File_GetWadName(const char* fName);

// <LegoRR.exe @00480050>
char* __cdecl File_GetLine(OUT char* buffer, uint32 size, File* file);

// <LegoRR.exe @004800a0>
void* __cdecl File_LoadBinary(const char* filename, OPTIONAL OUT uint32* sizeptr);











// <LegoRR.exe @004800c0>
void* __cdecl File_Load(const char* filename, OPTIONAL OUT uint32* sizeptr, bool32 binary);















// <LegoRR.exe @00480170>
uint32 __cdecl File_LoadBinaryHandle(const char* filename, OPTIONAL OUT uint32* sizeptr);









// <LegoRR.exe @00480220>
const char* __cdecl File_VerifyFilename(const char* filename);




// <LegoRR.exe @004802b0>
void __cdecl File_SetLoadCallback(FileLoadCallback Callback, void* data);

// <LegoRR.exe @004802d0>
void __cdecl File_CheckRedundantFiles(const char* logName);

// <LegoRR.exe @00480390>
void __cdecl File_CheckDirectory(const char* dirName);

// <LegoRR.exe @00480570>
void __cdecl File_CheckFile(const char* fileName);




VC5_SYMPAD_Y(11, 7400); // counter stand-in for the std::string File_* helpers (removed)

// <missing>
//void File_SetDataDir(const char* newDataDir);


//void File_SetExeDir(const char* newExeDir);



















#pragma endregion

}
