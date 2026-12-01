// Config.cpp : 
//

#include "Keys.h"
#include "Files.h"
#include "Errors.h"
#include "Maths.h"         // defines
#include "Memory.h"
#include "Utils.h"

#include "Config.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00506098>
Config_Globs configGlobs;
}

Gods98::Config_ListSet Gods98::configListSet = Gods98::Config_ListSet(Gods98::configGlobs);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>

void __cdecl Gods98::Config_Initialise(void)
{
	int clearCount;
	Config** listSlot;

	listSlot = configGlobs.listSet;
	for (clearCount = 0x20; clearCount != 0; clearCount = clearCount - 1) {
		*listSlot = nullptr;
		listSlot = listSlot + 1;
	}
	configGlobs.freeList = nullptr;
	configGlobs.listCount = 0;
	configGlobs.flags = Config_GlobFlags::CONFIG_GLOB_FLAG_INITIALISED;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Config_Shutdown(void)
{
	log_firstcall();

	log_firstcall();

	for (uint32 loop = 0; loop < CONFIG_MAXLISTS; loop++) {
		if (configGlobs.listSet[loop]) Gods98::Mem_Free(configGlobs.listSet[loop]);
	}
	configGlobs.freeList = nullptr;

	configGlobs.flags = Config_GlobFlags::CONFIG_GLOB_FLAG_NONE;
}

/*void __cdecl Gods98::Config_SetCharacterTable(const char* fname);
void __cdecl Gods98::Config_SetCharacterConvertFile(const char* fname);
void __cdecl Gods98::Config_ReadCharacterTable(const char* fname);
char __cdecl Gods98::Config_ConvertCharacter(char c);
void __cdecl Gods98::Config_SetLanguageDatabase(const char* langFile);
void __cdecl Gods98::Config_ReadLanguageDatabase(const char* langFile);
char* __cdecl Gods98::Config_ConvertString(const char* s, const char* sectionName, uint32* size, sint32 spaceToUnderscore);
void __cdecl Gods98::Config_DumpUnknownPhrases(const char* fname);
void* __cdecl Gods98::Config_LoadConvertedText(const char* fname, uint32* fileSize);*/

// <LegoRR.exe @00478e60>

Gods98::Config* __cdecl Gods98::Config_Load(const char* filename)
{
	uint32 fileSize, loop;
	char* s;
	char* fdata;
	Config* rootConf = nullptr;
	Config* conf;
	bool32 commentMode = false;

	if (fdata = (char*)File_LoadBinary(filename, &fileSize)) {
		conf = rootConf = Config_Create(nullptr);
		rootConf->fileData = fdata;

		for (s = rootConf->fileData, loop = 0; loop < fileSize; loop++) {
			if (*s == ';') commentMode = true;
			else if (*s == '\n') commentMode = false;
			if (commentMode || *s == '\t' || *s == '\n' || *s == '\r' || *s == ' ') *s = '\0';
			s++;
		}

		for (s = rootConf->fileData, loop = 0; loop < fileSize; loop++) {
			if (*s != '\0') {
				if (s[0] == '}' && s[1] == '\0') conf->depth--;
				else if (conf->itemName == nullptr) conf->itemName = s;
				else {
					conf->dataString = s;
					conf = Config_Create(conf);
					if (s[0] == '{' && s[1] == '\0') conf->depth++;
				}
				for (; loop < fileSize; loop++) if (*s++ == '\0') break;
			}
			else s++;
		}
	}
	return rootConf;
}

// <LegoRR.exe @00478f50>
const char* __cdecl Gods98::Config_BuildStringID(const char* s, ...)
{

	std::va_list args;
	const char* curr;

	//static char s_JoinPath_string[CONFIG_MAXSTRINGID];

	// Strcpy for the first part to overwrite the previous string.
	std::strcpy(configGlobs.s_JoinPath_string, s);

	va_start(args, s);
	while (curr = va_arg(args, const char*)) {
		std::strcat(configGlobs.s_JoinPath_string, CONFIG_SEPARATOR);
		std::strcat(configGlobs.s_JoinPath_string, curr);
	}
	va_end(args);

	return configGlobs.s_JoinPath_string;
}

/*
// <inlined>
__inline const char* Gods98::Config_GetItemName(const Config* conf)
{
	return conf->itemName;
}

// <inlined>
__inline const char* Gods98::Config_GetDataString(const Config* conf)
{
	return conf->dataString;
}
*/

// <LegoRR.exe @00478ff0>
const Gods98::Config* __cdecl Gods98::Config_FindArray(const Config* root, const char* name)
{
	log_firstcall();

	const Config* getProp;
	
	getProp = Config_FindItem(root, name);
	if ((getProp != nullptr) && (getProp->depth < getProp->linkNext->depth)) {
		return getProp->linkNext;

	}
	return nullptr;
}

// <LegoRR.exe @00479020>

const Gods98::Config* __cdecl Gods98::Config_GetNextItem(const Config* start)
{
	const Config* conf = start;
	uint32 level = start->depth;

	while (conf != nullptr && conf->depth >= level) {
		conf = conf->linkNext;
		if (conf->depth == level) return conf;
	}
	return nullptr;
}

// <LegoRR.exe @00479050>

char* Gods98::Config_GetStringValue(const Config* root, const char* stringID)
{
	const Config* conf;
	if ((conf = Config_FindItem(root, stringID)) != nullptr) {
		if (conf->dataString != nullptr) {
			char* newString = (char*)Mem_Alloc(std::strlen(conf->dataString) + 1);
			std::strcpy(newString, conf->dataString);
			return newString;
		}
	}
	return nullptr;
}

// <LegoRR.exe @004790b0>
const char* __cdecl Gods98::Config_GetTempStringValue(const Config* root, const char* stringID)
{

	const Config* conf;
	if (conf = Config_FindItem(root, stringID)) {
		return conf->dataString;
	}
	return nullptr;
}

// <LegoRR.exe @004790d0>

BoolTri __cdecl Gods98::Config_GetBoolValue(const Config* root, const char* stringID)
{
	BoolTri result = BoolTri::BOOL3_ERROR;

	char* str;
	if (str = Config_GetStringValue(root, stringID)) {
		result = Util_GetBoolFromString(str);
		Mem_Free(str);
	}
	return result;
}

// <LegoRR.exe @00479110>

real32 __cdecl Gods98::Config_GetAngle(const Config* root, const char* stringID)
{
	real32 degrees;
	const char* str = Config_GetTempStringValue(root, stringID) ? Config_GetTempStringValue(root, stringID) : "";
	if (degrees = std::atof(str)) {
		return (degrees / 360.0f) * (2.0f * M_PI); // degrees to radians
	}
	return 0.0f;
}

// <LegoRR.exe @00479170>
bool32 __cdecl Gods98::Config_GetRGBValue(const Config* root, const char* stringID, OUT real32* r, OUT real32* g, OUT real32* b)
{
	log_firstcall();

	char* argv[100];
	bool32 res = false;

	char* str;
	if (str = Config_GetStringValue(root, stringID)) {

		if (Util_Tokenise(str, argv, ":") == 3) {

			*r = std::atoi(argv[0]) / 255.0f;
			*g = std::atoi(argv[1]) / 255.0f;
			*b = std::atoi(argv[2]) / 255.0f;

			res = true;
		}

		Mem_Free(str);
	}

	return res;
}

// <LegoRR.exe @00479240>

void __cdecl Gods98::Config_Free(Config* root)
{
	Mem_Free(root->fileData);
	
	while (root) {
		Config* next = const_cast<Config*>(root->linkNext);
		Config_Remove(root);
		root = next;
	}
}

// <LegoRR.exe @00479270>

Gods98::Config* __cdecl Gods98::Config_Create(Config* prev)
{
	if (configGlobs.freeList == nullptr)
		Config_AddList();

	Config* newConfig = configGlobs.freeList;
	configGlobs.freeList = newConfig->nextFree;
	newConfig->nextFree = newConfig;

	newConfig->itemName = nullptr;
	newConfig->dataString = nullptr;
	newConfig->linkNext = nullptr;

	if (prev != nullptr) {
		prev->linkNext = newConfig;
		newConfig->linkPrev = prev;
		newConfig->depth = prev->depth;
		newConfig->fileData = nullptr;
	}
	else {
		newConfig->depth = 0;
		newConfig->linkPrev = nullptr;
	}

	return newConfig;
}

// <LegoRR.exe @004792c0>

void __cdecl Gods98::Config_Remove(Config* dead)
{

	dead->nextFree = configGlobs.freeList;
	configGlobs.freeList = dead;

}

// <LegoRR.exe @004792e0>

const Gods98::Config* __cdecl Gods98::Config_FindItem(const Config* conf, const char* stringID)
{
	const Config* foundConf = nullptr;
	char* argv[CONFIG_MAXDEPTH];
	uint32 count, currDepth;
	bool32 wildcard;
	char* tempstring = (char*)Mem_Alloc(std::strlen(stringID) + 1);

	std::strcpy(tempstring, stringID);
	count = Util_Tokenise(tempstring, argv, CONFIG_SEPARATOR);

	for (; conf != nullptr; conf = conf->linkNext) {
		if (conf->depth == count - 1) {
			wildcard = false;
			if (count == 1) {
				const char* s = conf->itemName;
				uint32 len = 0;
				while (*s != '\0' && *s != '*') { len++; s++; }
				if (*s == '*') wildcard = !::_strnicmp(argv[0], conf->itemName, len);
			}
			if (wildcard || !::_stricmp(argv[count - 1], conf->itemName)) {
				const Config* item;
				currDepth = count - 1;
				wildcard = false;
				for (item = conf; item != nullptr; item = item->linkPrev) {
					if (item->depth == currDepth - 1) {
						if (currDepth == 1) {
							const char* s = item->itemName;
							uint32 len = 0;
							while (*s != '\0' && *s != '*') { len++; s++; }
							if (*s == '*') wildcard = !::_strnicmp(argv[0], item->itemName, len);
						}
						if (wildcard || !::_stricmp(argv[currDepth - 1], item->itemName)) currDepth--;
						else break;
					}
				}
				if (currDepth == 0) {
					foundConf = conf;
					if (!wildcard) break;
				}
			}
		}
	}

	Mem_Free(tempstring);
	return foundConf;
}

// <LegoRR.exe @00479490>

void __cdecl Gods98::Config_AddList(void)
{
	Config* list;
	uint32 loop, count;

	count = 0x00000001 << configGlobs.listCount;

	if ((list = configGlobs.listSet[configGlobs.listCount] = (Config*)Mem_Alloc(sizeof(Config) * count)) != nullptr) {

		configGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = configGlobs.freeList;
		configGlobs.freeList = list;
	}
}

#pragma endregion
