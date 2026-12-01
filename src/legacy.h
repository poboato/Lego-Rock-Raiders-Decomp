// legacy.h : Header file for access to legacy standard library functions in
//            LegoRR native code.
//

#pragma once

#include "common.h"

namespace legacy
{; // !<---

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct FILE;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// Global variable for random number generation.

// moved to: `engine/core/Maths.h`
// <LegoRR.exe @004afcc8>
//extern uint32 & g_rand;

// These globals are used with inlined isspace, isdigit, is*, _isctype functions

// (unused)
// <LegoRR.exe @004afd68>
extern uint16* (&g_pctype);

// (unused)
// <LegoRR.exe: address not established>
extern uint16* (&g_pwctype);

// <LegoRR.exe @004afd72>
extern uint16 (&g_wctype)[256];

// <LegoRR.exe @004aff74>
extern sint32 & g_pcharwidth;

#pragma endregion

/**********************************************************************************
 ******** PRNG Functions
 **********************************************************************************/

#pragma region PRNG Functions

// Random functions must retain their original PRNG implementation.

// Counter compensation for the C runtime wrappers this file no longer has (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(81, 7701); VC5_SYMPAD_Y(66, 7702);
inline int vc5_endpad_a0() { return 0; } inline int vc5_endpad_a1() { return vc5_endpad_a0(); }
inline int vc5_endpad_b0() { return 0; } inline int vc5_endpad_b1() { return vc5_endpad_b0(); }












#pragma endregion

/**********************************************************************************
 ******** I/O Functions
 **********************************************************************************/

#pragma region I/O Functions

// void std::free(void*);
// VC5 C runtime
__inline void free(void* ptr)
{
	::free(ptr);
}

// void std::qsort(void*, size_t, size_t, int (*)(const void*, const void*));
// <LegoRR.exe: address not established>
/// The exe's own MSVC qsort. Use it where the original sorts, so that elements
/// comparing equal end up in the same order as in the original game.
__inline void qsort(void* base, uint32 num, uint32 width, int (__cdecl* compare)(const void*, const void*))
{
	::qsort(base, num, width, compare);
}

// void* std::malloc(size_t);
// VC5 C runtime
__inline void* malloc(uint32 size)
{
	return ::malloc(size);
}

// void* std::realloc(void*, size_t);
// VC5 C runtime
__inline void* realloc(void* ptr, uint32 new_size)
{
	return ::realloc(ptr, new_size);
}























































































































#pragma endregion

}
