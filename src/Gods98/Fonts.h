// Fonts.h : 
//
/// APIS: -
/// DEPENDENCIES: Images, (Errors, Memory)
/// DEPENDENTS: Main, TextWindow, Credits, FrontEnd, HelpWindow, Lego, LegoObject
///             Loader, Objective, Panel, Rewards, ToolTip

#pragma once

#include "../common.h"
#include "geometry.h"
#include "ListSet.hpp"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct Font;
struct Image; // from `engine/drawing/Images.h`

#pragma endregion

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef void (__cdecl* Font_RunThroughListsCallback)(Font* font, void* data);

#pragma endregion
	
/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define FONT_MAXLISTS			32			// 2^32 - 1 possible fonts...

#define FONT_LASTCHARACTER		202			// Last character in the font image.

#define FONT_GRIDWIDTH			10
#define FONT_GRIDHEIGHT			19
#define FONT_MAXSTRINGLEN		1024
#define FONT_MAXIMAGEPERSTRING	10

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

flags_scoped(Font_GlobFlags) : uint32
{
	FONT_GLOB_FLAG_NONE			= 0,
	FONT_GLOB_FLAG_INITIALISED	= 0x1,
};
flags_scoped_end_at(Font_GlobFlags, 0x4, 68);

flags_scoped(FontFlags) : uint32
{
	FONT_FLAG_NONE			= 0, // (unused)

	FONT_FLAG_WINDOWSET		= 0x2, // (unused)
	FONT_FLAG_WINDOWWRAPPED	= 0x4, // (unused)
};
flags_scoped_end_at(FontFlags, 0x4, 78);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Font
{
	/*000,4*/ Image* image;
	/*000,be0*/ Area2F posSet[FONT_GRIDWIDTH][FONT_GRIDHEIGHT];
	/*be4,4*/ uint32 fontHeight;
	/*be8,4*/ uint32 tabWidth;
	/*bec,4*/ FontFlags flags;
	/*bf0,4*/ Font* nextFree;
	/*bf4*/
};
assert_sizeof_at(Font, 0xbf4, 98);

struct Font_Globs
{
	/*00,80*/ Font* listSet[FONT_MAXLISTS];		// Fonts list
	/*80,4*/ Font* freeList;
	/*84,4*/ uint32 listCount;						// number of lists.
	/*88,4*/ Font_GlobFlags flags;
	/*8c*/
};
assert_sizeof_at(Font_Globs, 0x8c, 109);

using Font_ListSet = ListSet::WrapperCollection<Gods98::Font_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00506528>
extern Font_Globs fontGlobs;

extern Font_ListSet fontListSet;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#ifdef DEBUG
	#define Font_CheckInit()			if (!(fontGlobs.flags & Font_GlobFlags::FONT_GLOB_FLAG_INITIALISED)) Error_Fatal(true, "Error: Font_Intitialise() Has Not Been Called");
#else
	#define Font_CheckInit()
#endif

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions













// <LegoRR.exe: address not established>
uint32 __cdecl noinline(Font_GetStringWidth)(const Font* font, const char* msg, ...);

// <LegoRR.exe: address not established>
void __cdecl noinline(Font_GetStringInfo)(const Font* font, OPTIONAL OUT uint32* width,
								OPTIONAL OUT uint32* lineCount, const char* msg, ...);

// <LegoRR.exe @00479ee0>
Font* __cdecl Font_Load(const char* fname);

// <LegoRR.exe @0047a150>
void __cdecl Font_VGetStringInfo(const Font* font, OPTIONAL OUT uint32* width,
								OPTIONAL OUT uint32* lineCount, const char* msg, std::va_list args);

// <LegoRR.exe @0047a180>
uint32 __cdecl Font_PrintF(const Font* font, sint32 x, sint32 y, const char* msg, ...);

// <LegoRR.exe @0047a1b0>
uint32 __cdecl Font_VPrintF(const Font* font, sint32 x, sint32 y, const char* msg, std::va_list args);

// <LegoRR.exe @0047a1e0>
uint32 __cdecl Font_VPrintF2(const Font* font, sint32 x, sint32 y, bool32 render,
									OPTIONAL OUT uint32* lineCount, const char* msg, std::va_list args);

// <LegoRR.exe @0047a470>
uint32 __cdecl Font_OutputChar(const Font* font, sint32 x, sint32 y, char c, bool32 render);

// <LegoRR.exe @0047a520>
uint32 __cdecl Font_GetCharWidth(const Font* font, char c);

// <LegoRR.exe @0047a540>
uint32 __cdecl Font_GetHeight(const Font* font);

// <LegoRR.exe @0047a550>
void __cdecl Font_Remove(Font* dead);

// <LegoRR.exe @0047a580>
Font* __cdecl Font_Create(Image* image);

// <LegoRR.exe @0047a5c0>
void __cdecl Font_AddList(void);














__inline uint32 Font_GetStringWidth(const Font* font, const char* msg, ...) {
	uint32 width;
	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, &width, nullptr, msg, args);
	va_end(args);
	return width;
}

// <missing or inlined>
__inline uint32 Font_GetLineCount(const Font* font, const char* msg, ...) {
	uint32 lineCount;
	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, nullptr, &lineCount, msg, args);
	va_end(args);
	return lineCount;
}


__inline void Font_GetStringInfo(const Font* font, OPTIONAL OUT uint32* width,
	OPTIONAL OUT uint32* lineCount, const char* msg, ...) {
	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, width, lineCount, msg, args);
	va_end(args);
}

#define Font_PrintFCenter(font, x, y, ...)	\
	Font_PrintF((font), (x) - (Gods98::Font_GetStringWidth((font), __VA_ARGS__) / 2), (y), __VA_ARGS__)

#define Font_VPrintFCenter(font, x, y, msg, args)	\
	Font_VPrintF((font), (x) - (Gods98::Font_GetStringWidth((font), (msg), (args)) / 2), (y), (msg), (args))

#pragma endregion

}
