// Memory.h : 
//
/// APIS: -
/// DEPENDENCIES: -, (Errors)
/// DEPENDENTS: Files

#pragma once

#include "../common.h"
#include "../legacy.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define MEMORY_MAXHANDLES					2000

#define MEMORY_HANDLE_INVALID				(static_cast<Gods98::Mem_HandleValue>(-1))

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

flags_scoped(Mem_GlobFlags) : uint32
{
	MEMORY_GLOB_FLAG_NONE = 0,
};
flags_scoped_end_at(Mem_GlobFlags, 0x4, 38);

flags_scoped(Mem_HandleFlags) : uint32
{
	MEMORY_HANDLE_FLAG_NONE = 0,

	MEMORY_HANDLE_FLAG_USED = 0x1,
};
flags_scoped_end_at(Mem_HandleFlags, 0x4, 47);

#pragma endregion

/**********************************************************************************
 ******** Typedefs
 **********************************************************************************/

#pragma region Typedefs

typedef uint32 Mem_HandleValue;

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Mem_Handle
{
	/// FIX: stored as LPVOID*, rather than LPVOID
	/*0,4*/ void* addr;
	/*4,4*/ Mem_HandleFlags flags;
	/*8*/
};
assert_sizeof_at(Mem_Handle, 0x8, 74);

struct Mem_Globs
{
	/*0000,3e80*/ Mem_Handle handleList[MEMORY_MAXHANDLES];
	/*3e80,4*/ Mem_GlobFlags flags;  // (unused)
	/*3e84*/
};
assert_sizeof_at(Mem_Globs, 0x3e84, 83);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00544a20>
extern Mem_Globs memGlobs;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

#define Mem_StopAtID(i)			(i)
#define Mem_StopAtAddress(i)	(i)
#define Mem_DebugTrash(a,v,s)

// void* std::malloc(size_t);
// <LegoRR.exe: address not established>
__inline void * Mem_Alloc(uint32 size)
{
	return legacy::malloc(size);
	//return ((void* (__cdecl*)(uint32))0x0048de90)(size);
}

// void std::free(void*);
// <LegoRR.exe: address not established>
__inline void Mem_Free(void * addr)
{
	legacy::free(addr);
	//((void(__cdecl*)(void*))0x0048de40)(addr);
}

// void* std::realloc(void*, size_t);
// <LegoRR.exe: address not established>
__inline void * Mem_ReAlloc(void * addr, uint32 size)
{
	return legacy::realloc(addr, size);
	//return ((void*(__cdecl*)(void*, uint32))0x0048df40)(addr, size);
}

// <LegoRR.exe @004893f0>
void __cdecl Mem_Initialise(void);

// <missing>
void __cdecl Mem_Shutdown(bool32 freeAll);

// <LegoRR.exe @00489410>
Mem_HandleValue __cdecl Mem_AllocHandle(uint32 size);

// <LegoRR.exe @00489460>
void __cdecl Mem_FreeHandle(Mem_HandleValue handle);

// <LegoRR.exe @004894a0>
void * __cdecl Mem_AddressHandle(Mem_HandleValue handle);

#pragma endregion

}
