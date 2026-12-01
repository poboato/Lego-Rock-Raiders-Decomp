// Utils.h : 
//
/// APIS: -
/// DEPENDENCIES: -, (Memory)
/// DEPENDENTS: ...

#pragma once

#include "../common.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define UTIL_DEFSTRINGLEN		512
#define UTIL_LARGENUMBER		6293815		// For Util_HashString()
#define UTIL_MAXSTRINGLENGTH	256

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

//typedef char* Util_StringMatrix[4][4];




// <CLGen.exe @00401440>
// <LegoRR.exe @00477440>
uint32 __cdecl Util_Tokenise(IN OUT char* str, OUT char** argv, const char* sep);





// <LegoRR.exe @004774b0>
uint32 __cdecl Util_WSTokenise(IN OUT char* str, OUT char** argv);





// (char* ::_strdup(const char*))
// <LegoRR.exe @00477550>
char* __cdecl Util_StrCpy(const char* str);

// <LegoRR.exe @00477590>
char* __cdecl Util_RemoveUnderscores(const char* str, ...);

// <LegoRR.exe @00477610>
char* __cdecl Util_StrIStr(char* str1, const char* str2);
// const implementation
// <LegoRR.exe @00477610>
inline const char* __cdecl Util_StrIStr(const char* str1, const char* str2)
{
	return Util_StrIStr(const_cast<char*>(str1), str2);
}

// <LegoRR.exe @00477670>
uint32 __cdecl Util_HashString(const char* str, bool32 bIgnoreBlanks, bool32 upperCase);




// <LegoRR.exe @00477710>
BoolTri __cdecl Util_GetBoolFromString(const char* str);

/*VOID __cdecl Util_MultiplyStringMatrix(Util_StringMatrix r, Util_StringMatrix a, Util_StringMatrix b);
VOID __cdecl Util_PrintStringMatrix(Util_StringMatrix r);
VOID __cdecl Util_TransposeStringMatrix(Util_StringMatrix m);
VOID __cdecl Util_FreeStringMatrix(Util_StringMatrix m);*/

#pragma endregion

}
