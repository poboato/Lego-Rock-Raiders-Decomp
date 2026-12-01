// Memory.cpp : 
//

#include "Errors.h"

#include "Memory.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00544a20>
Mem_Globs memGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

namespace LegoRR {
void* __cdecl Mem_AllocStock(uint32 size);
}

// <LegoRR.exe @004021e0>
void* __cdecl LegoRR::Mem_AllocStock(uint32 size)
{
	return Gods98::Mem_Alloc(size);
}

/*__inline void* __cdecl Mem_Alloc(unsigned long size) { return std::malloc(size); }
__inline void* __cdecl Mem_ReAlloc(void* addr, unsigned long size) { return std::realloc(addr, size); }
__inline void __cdecl Mem_Free(void* addr) { std::free(addr); }*/

// <LegoRR.exe @004893f0>
void __cdecl Gods98::Mem_Initialise(void)
{

	for (Mem_HandleValue loop = 0; loop < MEMORY_MAXHANDLES; loop++) {
		memGlobs.handleList[loop].addr = nullptr;
		memGlobs.handleList[loop].flags = Mem_HandleFlags::MEMORY_HANDLE_FLAG_NONE;
	}
}

// <LegoRR.exe @00489410>
Gods98::Mem_HandleValue __cdecl Gods98::Mem_AllocHandle(uint32 size)
{

	for (Mem_HandleValue loop = 0; loop < MEMORY_MAXHANDLES; loop++){
		if (!(memGlobs.handleList[loop].flags & Mem_HandleFlags::MEMORY_HANDLE_FLAG_USED)){

			memGlobs.handleList[loop].addr = Mem_Alloc(size);

			memGlobs.handleList[loop].flags |= Mem_HandleFlags::MEMORY_HANDLE_FLAG_USED;
			return (Mem_HandleValue)loop;
		}
	}

	Error_Fatal(true, "Run out of memory handles");
	return MEMORY_HANDLE_INVALID /*-1*/;
}

// <LegoRR.exe @00489460>
void __cdecl Gods98::Mem_FreeHandle(Mem_HandleValue handle)
{

	if (handle >= 0 && handle < MEMORY_MAXHANDLES) {
		if (memGlobs.handleList[handle].flags & Mem_HandleFlags::MEMORY_HANDLE_FLAG_USED) {
			Mem_Free(memGlobs.handleList[handle].addr);
			memGlobs.handleList[handle].addr = nullptr;
			memGlobs.handleList[handle].flags = Mem_HandleFlags::MEMORY_HANDLE_FLAG_NONE;
		}
		else Error_Warn(true, "Handle has already been freed");
	}
	else Error_Warn(true, "Handle is out of range");
}

// <LegoRR.exe @004894a0>
void * __cdecl Gods98::Mem_AddressHandle(Mem_HandleValue handle)
{

	if (handle >= 0 && handle < MEMORY_MAXHANDLES) {
		if (memGlobs.handleList[handle].flags & Mem_HandleFlags::MEMORY_HANDLE_FLAG_USED) {

			return memGlobs.handleList[handle].addr;

		}
		else Error_Warn(true, "Handle has already been freed");
	}
	else Error_Warn(true, "Handle is out of range");

	return nullptr;
}

#pragma endregion
