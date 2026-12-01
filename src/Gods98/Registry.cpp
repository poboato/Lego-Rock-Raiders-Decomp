// Registry.cpp : 
//

#include "../platform/windows.h"
#include "Errors.h"

#include "Registry.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <CLGen.exe @00401660>
// <LegoRR.exe @0048b330>
const char* __cdecl Gods98::Registry_GetKeyFromPath(const char* path, OUT char* str)
{

	*str = '\0';
	while (*path && *path != '\\') {
		*str = *path;
		path++;
		str++;
	}

	if (*path == '\\') path++;
	*str = '\0';

	return path;
}

// <LegoRR.exe @0048b360>
bool32 __cdecl Gods98::Registry_GetValue(const char* path,
					   const char* key, 
					   RegistryValue dataType, 
					   OUT void* data, 
					   uint32 dataSize)
{

	return Registry_GetValue_Recursive(HKEY_LOCAL_MACHINE, path, key, dataType, data, dataSize);
}

// <LegoRR.exe @0048b390>
bool32 __cdecl Gods98::Registry_GetValue_Recursive(HKEY parent,
										const char* path,
										const char* key,
										RegistryValue dataType,
										OUT void* data,
										uint32 dataSize)
{
	HKEY localKey;
	char str[100];

	const char* newPath = Registry_GetKeyFromPath(path, str);

	if (!str[0]) {
		DWORD _dataSize = dataSize;
		DWORD _dataType = 0;

		// Set the value
		switch (dataType) {
		case RegistryValue::String:
			return (::RegQueryValueExA(parent, key, 0, &_dataType, (BYTE*)data, &_dataSize) == ERROR_SUCCESS);

		case RegistryValue::Dword:
			return (::RegQueryValueExA(parent, key, 0, &_dataType, (BYTE*)data, &_dataSize) == ERROR_SUCCESS);

		default:
			return false;
		}
	}
	else {
		// Open the key and recurse
		::RegCreateKeyA(parent, str, &localKey);

		if (!localKey) return false;

		bool32 retVal = (bool32)Registry_GetValue_Recursive(localKey, newPath, key, dataType, data, dataSize);

		::RegCloseKey(localKey);

		return retVal;
	}
}

#pragma endregion
