// Utils.cpp : 
//

#include "Errors.h"
#include "Memory.h"

#include "Utils.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <CLGen.exe @00401440>
// <LegoRR.exe @00477440>
uint32 __cdecl Gods98::Util_Tokenise(IN OUT char* str, OUT char** argv, const char* sep)
{

	char* s = str;
	uint32 count;
	uint32 sepLen = std::strlen(sep);

	if (*s == '\0') {
		return 0;
	}

	count = 1;
	argv[0] = s;
	if (*s != '\0') {
		char** next = argv + 1;
		do {
			if (std::strncmp(sep, s, sepLen) == 0) {
				*s = '\0';
				*next = s + sepLen;
				count++;
				next++;
			}
		} while (*++s != '\0');
	}
	return count;

}

// <LegoRR.exe @004774b0>
uint32 __cdecl Gods98::Util_WSTokenise(IN OUT char* str, OUT char** argv)
{

	uchar8* s = (uchar8*)str;
	if (*s == '\0') {
		return 0;
	}
	else {
		uint32 count = 1;
		*argv = (char*)s;
		if (*s != '\0') {
			char** next = argv + 1;
			do {
				if (legacy::g_pcharwidth > 1 ? _isctype(*s, 0x8) : ((uint8)legacy::g_pctype[*s] & 0x8)) {
					*s = '\0';
					do {
						s++;
					} while (legacy::g_pcharwidth > 1 ? _isctype(*s, 0x8) : ((uint8)legacy::g_pctype[*s] & 0x8));
					*next = (char*)s;
					count++;
					next++;
				}
				else {
					s++;
				}
			} while (*s != '\0');
		}
		return count;
	}

}

// (char* ::_strdup(const char*))
// <LegoRR.exe @00477550>
char* __cdecl Gods98::Util_StrCpy(const char* str)
{

	char* newString = (char*)Mem_Alloc(std::strlen(str) + 1);
	std::strcpy(newString, str);
	return newString;
}

// <LegoRR.exe @00477590>
char* __cdecl Gods98::Util_RemoveUnderscores(const char* str, ...)
{
	log_firstcall();

	// string passed through vsprintf
	char completeString[UTIL_MAXSTRINGLENGTH];

	// output formatted string with ('_' -> ' ') and ('\\n' -> '\n')
	// There is no circumstance where initialization is required,
	//  buffer is always null-terminated, and only read after this action.
	char buffer[UTIL_MAXSTRINGLENGTH];// = { 0 }; // dummy init

	std::va_list args;

	va_start(args, str);
	uint32 len = std::vsprintf(completeString, str, args);
	Error_FatalF(len > UTIL_MAXSTRINGLENGTH, "String too big for 'Util_RemoveUnderscores'.", str);
	va_end(args);

	char* t = buffer;

	for (const char* s = completeString; *s != '\0'; t++, s++) {

		if (*s == '\\' && s[1] == 'n') {
			*t = '\n';
			s++;
		}
		else if (*s == '_')
			*t = ' ';
		else
			*t = *s;
	}
	*t = '\0';

	return Util_StrCpy(buffer);
}

// <LegoRR.exe @00477610>

char* __cdecl Gods98::Util_StrIStr(char* str1, const char* str2)
{
	uint32 len1 = std::strlen(str1);
	uint32 len2 = std::strlen(str2);

	if (len1 != 0 && len2 != 0) {
		for (uint32 i = 0; i < len1; i++, str1++) {
			if (::_strnicmp(str1, str2, len2) == 0) {
				return str1;
			}
		}
	}

	return nullptr;
}

// const implementation
// <LegoRR.exe: address not established>
//const char* __cdecl Gods98::Util_StrIStr(const char* str1, const char* str2)
//{
//	return Util_StrIStr(const_cast<char*>(str1), str2);
//}

// <LegoRR.exe @00477670>

uint32 __cdecl Gods98::Util_HashString(const char* str, bool32 bIgnoreBlanks, bool32 upperCase)
{
	uint32 sum = 0;
	uint32 multiple = UTIL_LARGENUMBER;
	uint32 index = 1;
	uchar8 uc; // declared at function scope, as stock 0x00477670 allocates it

	while (*str != '\0') {
		if (bIgnoreBlanks) {
			// isspace() as the CRT macro expands it (multibyte check, then the _pctype table)
			while (legacy::g_pcharwidth > 1 ? _isctype((uchar8)*str, 0x8) : ((uint8)legacy::g_pctype[(uchar8)*str] & 0x8)) str++;
		}

		uc = (uchar8)(*str++);
		if (upperCase) uc = std::toupper(uc);

		sum += index++ * multiple * uc;
		multiple *= UTIL_LARGENUMBER;
	}
	return sum;
}

// <LegoRR.exe @00477710>

BoolTri __cdecl Gods98::Util_GetBoolFromString(const char* str)
{
	if (::_stricmp(str, "YES") == 0)
		return BoolTri::BOOL3_TRUE;
	else if (::_stricmp(str, "TRUE") == 0)
		return BoolTri::BOOL3_TRUE;
	else if (::_stricmp(str, "ON") == 0)
		return BoolTri::BOOL3_TRUE;
	else if (::_stricmp(str, "NO") == 0)
		return BoolTri::BOOL3_FALSE;
	else if (::_stricmp(str, "FALSE") == 0)
		return BoolTri::BOOL3_FALSE;
	else if (::_stricmp(str, "OFF") == 0)
		return BoolTri::BOOL3_FALSE;

	return BoolTri::BOOL3_ERROR;
}

/*VOID __cdecl Util_MultiplyStringMatrix(Util_StringMatrix r, Util_StringMatrix a, Util_StringMatrix b);
VOID __cdecl Util_PrintStringMatrix(Util_StringMatrix r);
VOID __cdecl Util_TransposeStringMatrix(Util_StringMatrix m);
VOID __cdecl Util_FreeStringMatrix(Util_StringMatrix m);*/

#pragma endregion
