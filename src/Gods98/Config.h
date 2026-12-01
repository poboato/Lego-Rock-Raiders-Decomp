// Config.h : 
//
/// APIS: -
/// DEPENDENCIES: Files, Keys, Maths, Utils, (Errors, Memory)
/// DEPENDENTS: Containers, Advisor, Creature, Bubble, Building, Dependencies, Effects,
///             Encyclopedia, FrontEnd, HelpWindow, Lego, LightEffects, Objective,
///             ObjInfo, Panel, Priorities, PTL, Rewards, Stats, Upgrade, Vehicle, Weapons

#pragma once

#include "../common.h"

#include "colour.h"
#include "geometry.h"

//#include "../input/Keys.h"
#include "ListSet.hpp"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

enum Keys : uint8; // from `engine/input/Keys.h`

enum_scoped_forward(FileFlags) : uint32;
enum_scoped_forward_end(FileFlags);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define CONFIG_MAXDEPTH				100
#define CONFIG_BINARYFILEID			"GBCF"

#define CONFIG_CONVERTIONINCPC		200

#define CONFIG_MAXSTRINGID			1024

#define CONFIG_MAXLISTS				32			// 2^32 - 1 possible configs...

#define CONFIG_SEPARATOR			"::"

#define CONFIG_ILLEGALCOMMENT		"//"		// Often seen as "// ROCK FOG", this comment type is NOT SUPPORTED!

#define CONFIG_COMMENTCHAR			';'
#define CONFIG_COMMENT				";"

#define CONFIG_WILDCARDCHAR			'*'
#define CONFIG_WILDCARD				"*"

#define CONFIG_OPENBLOCKCHAR		'{'
#define CONFIG_OPENBLOCK			"{"

#define CONFIG_CLOSEBLOCKCHAR		'}'
#define CONFIG_CLOSEBLOCK			"}"

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum Config_GlobFlags : uint32
{
	CONFIG_GLOB_FLAG_NONE          = 0,

	CONFIG_GLOB_FLAG_INITIALISED   = 0x1,
	CONFIG_GLOB_FLAG_LOADINGCONFIG = 0x2,
};
flags_enum(Config_GlobFlags); assert_sizeof_at(Config_GlobFlags, 0x4, 82);

enum class Config_ReadStage : sint32
{
	PreName = 0,
	Name,
	PreData,
	Data,

	End,
};
assert_sizeof_at(Config_ReadStage, 0x4, 94);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

/// TODO: Consider name changes for `itemName`, `dataString` fields to `key`, `value`.
struct Config
{
	/*00,4*/ char* fileData; // held exclusively by root Config node, holds string used for all `itemName`, `dataString` fields.
	/*04,4*/ const char* itemName;   // (key)
	/*08,4*/ const char* dataString; // (value)
	/*0c,4*/ uint32 depth;
	/*10,4*/ uint32 itemHashCode; // (unused field)
	/*14,4*/ Config* linkNext;
	/*18,4*/ Config* linkPrev;
	/*1c,4*/ Config* nextFree; // (listSet field)
	/*20*/

};

assert_sizeof_at(Config, 0x20, 123); // the original's size (Config_AddList allocates 2^n of them)

struct Config_Globs
{
	/*000,400*/ char s_JoinPath_string[CONFIG_MAXSTRINGID]; // (not part of Globs, static array in BuildStringID func)
	/*400,80*/ Config* listSet[CONFIG_MAXLISTS];
	/*480,4*/ Config* freeList;
	/*484,4*/ uint32 listCount;
	/*488,4*/ Config_GlobFlags flags;
	/*48c*/
};
assert_sizeof_at(Config_Globs, 0x48c, 136);

using Config_ListSet = ListSet::WrapperCollection<Config_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe: address not established>
extern Config_Globs configGlobs;

extern Config_ListSet configListSet;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

#ifdef DEBUG
	#define Config_CheckInit()			if (!(configGlobs.flags & Config_GlobFlags::CONFIG_GLOB_FLAG_INITIALISED)) Error_Fatal(true, "Error: Config_Intitialise() Has Not Been Called");
#else
	#define Config_CheckInit()
#endif

// <LegoRR.exe: address not established>
void __cdecl Config_Initialise(void);

// <LegoRR.exe: address not established>
void __cdecl Config_Shutdown(void);

/*void Config_SetCharacterTable(const char* fname);
void Config_SetCharacterConvertFile(const char* fname);
void Config_ReadCharacterTable(const char* fname);
char __cdecl Config_ConvertCharacter(char c);
void __cdecl Config_SetLanguageDatabase(const char* langFile);
void __cdecl Config_ReadLanguageDatabase(const char* langFile);
char* __cdecl Config_ConvertString(const char* s, const char* sectionName, uint32* size, sint32 spaceToUnderscore);
void __cdecl Config_DumpUnknownPhrases(const char* fname);
void* __cdecl Config_LoadConvertedText(const char* fname, uint32* fileSize);*/

// <LegoRR.exe @00478e60>
Config* __cdecl Config_Load(const char* filename);




// Always use the Config_ID macro, and never call this directly.
// Null must always be passed to terminate the arguments list, which is automatically handled by Config_ID.
// Calling this again will invalidate the previous result.
// <LegoRR.exe @00478f50>
const char* __cdecl Config_BuildStringID(const char* s, ...);


const char* Config_LastStringID();











uint32 Config_GetLineNumber(const Config* conf);






const char* Config_GetFileName(OPTIONAL const Config* conf);

// <inlined>
__inline const char* Config_GetItemName(const Config* conf) { return conf->itemName; }

// <inlined>
__inline const char* Config_GetDataString(const Config* conf) { return conf->dataString; }

// <LegoRR.exe @00478ff0>
const Config* __cdecl Config_FindArray(const Config* root, const char* name);

// <LegoRR.exe @00479020>
const Config* __cdecl Config_GetNextItem(const Config* start);

// <LegoRR.exe @00479050>
char* Config_GetStringValue(const Config* root, const char* stringID);

// <LegoRR.exe @004790b0>
const char* __cdecl Config_GetTempStringValue(const Config* root, const char* stringID);

// <LegoRR.exe @004790d0>
BoolTri __cdecl Config_GetBoolValue(const Config* root, const char* stringID);

// <LegoRR.exe @00479110>
real32 __cdecl Config_GetAngle(const Config* root, const char* stringID);

// <LegoRR.exe @00479170>
bool32 __cdecl Config_GetRGBValue(const Config* root, const char* stringID, OUT real32* r, OUT real32* g, OUT real32* b);




// <missing>
bool32 __cdecl Config_GetCoord(const Config* root, const char* stringID, OUT real32* x, OUT real32* y, OPTIONAL OUT real32* z);
































// <LegoRR.exe @00479240>
void __cdecl Config_Free(Config* root);





// <LegoRR.exe @00479270>
Config* __cdecl Config_Create(Config* prev);

// <LegoRR.exe @004792c0>
void __cdecl Config_Remove(Config* dead);







// <LegoRR.exe @004792e0>
const Config* __cdecl Config_FindItem(const Config* conf, const char* stringID);

/// LEGACY:
// <LegoRR.exe @00479490>
void __cdecl Config_AddList(void);













// The original's macros: the stock exe calls Config_GetTempStringValue twice and atoi/atof inline.
#define Config_GetIntValue(c,s)		std::atoi(Gods98::Config_GetTempStringValue((c),(s))?Gods98::Config_GetTempStringValue((c),(s)):"")
#define Config_GetRealValue(c,s)	(real32)std::atof(Gods98::Config_GetTempStringValue((c),(s))?Gods98::Config_GetTempStringValue((c),(s)):"")

#define Config_Get3DCoord(c,s,v)	Gods98::Config_GetCoord((c),(s),&((v)->x),&((v)->y),&((v)->z))
#define Config_Get2DCoord(c,s,x,y)	Gods98::Config_GetCoord((c),(s),(x),(y),nullptr)

// Returns true only if the value is found, and is a valid TRUE constant.
#define Config_GetBoolOrFalse(c,s)	(Gods98::Config_GetBoolValue((c),(s)) == BoolTri::BOOL3_TRUE)
// Returns false only if the value is found, and IS a valid FALSE constant.
#define Config_GetBoolOrTrue(c,s)	(Gods98::Config_GetBoolValue((c),(s)) != BoolTri::BOOL3_FALSE)


#define Config_ID(s, ...) Gods98::Config_BuildStringID(s, __VA_ARGS__, nullptr)

// Error reporting for the passed config item.

#define Config_DebugItem(conf, s)				Error_DebugF2("%s (%i): %s",   Gods98::Config_GetFileName((conf)), Gods98::Config_GetLineNumber((conf)), (s))
#define Config_InfoItem(conf, s)				Error_InfoF2( "%s (%i): %s\n", Gods98::Config_GetFileName((conf)), Gods98::Config_GetLineNumber((conf)), (s))
#define Config_WarnItem(b, conf, s)				Error_WarnF2( (b), "%s (%i): Warning: %s\n", Gods98::Config_GetFileName((conf)), Gods98::Config_GetLineNumber((conf)), (s))
#define Config_FatalItem(b, conf, s)			Error_FatalF2((b), "%s (%i): Fatal: %s\n",   Gods98::Config_GetFileName((conf)), Gods98::Config_GetLineNumber((conf)), (s))

#define Config_DebugItemF(conf, s, ...)			Config_DebugItem((conf), Gods98::Error_Format((s), __VA_ARGS__))
#define Config_InfoItemF(conf, s, ...)			Config_InfoItem( (conf), Gods98::Error_Format((s), __VA_ARGS__))
#define Config_WarnItemF(b, conf, s, ...)		Config_WarnItem( (b), (conf), Gods98::Error_Format((s), __VA_ARGS__))
#define Config_FatalItemF(b, conf, s, ...)		Config_FatalItem((b), (conf), Gods98::Error_Format((s), __VA_ARGS__))

// Error reporting for the last config item looked up with Config_BuildStringID / Config_ID.

// Defaults to root when last item wasn't found.
#define _Config_LastStringIDItem(root)			(Gods98::Config_FindItem((root), Gods98::Config_LastStringID()) \
													? Gods98::Config_FindItem((root), Gods98::Config_LastStringID()) \
													: (root))

#define Config_DebugLast(root, s)				Config_DebugItem(_Config_LastStringIDItem((root)), (s))
#define Config_InfoLast(root, s)				Config_InfoItem( _Config_LastStringIDItem((root)), (s))
#define Config_WarnLast(b, root, s)				Config_WarnItem( (b), _Config_LastStringIDItem((root)), (s))
#define Config_FatalLast(b, root, s)			Config_FatalItem((b), _Config_LastStringIDItem((root)), (s))

#define Config_DebugLastF(root, s, ...)			Config_DebugItemF(_Config_LastStringIDItem((root)), (s), __VA_ARGS__)
#define Config_InfoLastF(root, s, ...)			Config_InfoItemF( _Config_LastStringIDItem((root)), (s), __VA_ARGS__)
#define Config_WarnLastF(b, root, s, ...)		Config_WarnItemF( (b), _Config_LastStringIDItem((root)), (s), __VA_ARGS__)
#define Config_FatalLastF(b, root, s, ...)		Config_FatalItemF((b), _Config_LastStringIDItem((root)), (s), __VA_ARGS__)

#pragma endregion

}
