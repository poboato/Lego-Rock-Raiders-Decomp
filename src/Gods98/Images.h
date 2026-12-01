// Images.h : 
//
/// APIS: IDirectDraw4, IDirectDrawSurface4
/// DEPENDENCIES: Bmp, DirectDraw, Files, (Dxbug, Errors, Memory)
/// DEPENDENTS: Fonts, Bubble, FrontEnd, HelpWindow, Info, Interface, Lego, Loader,
///             NERPs, Objective, ObjInfo, Panel, Pointer, Priorities, Rewards,
///             ScrollInfo, Text, ToolTip

#pragma once

#include "../common.h"
#include "colour.h"
#include "geometry.h"
#include "ListSet.hpp"

/**********************************************************************************
 ******** Forward Global Namespace Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct _D3DRMIMAGE;
typedef struct _D3DRMIMAGE D3DRMIMAGE;
struct IDirectDraw4;
struct IDirectDrawSurface4;
struct _DDSURFACEDESC2;
typedef struct _DDSURFACEDESC2 DDSURFACEDESC2;
struct tagPALETTEENTRY;
typedef struct tagPALETTEENTRY PALETTEENTRY;
typedef unsigned long COLORREF;
//struct PALETTEENTRY;
//enum D3DRENDERSTATETYPE : uint32;

#pragma endregion

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct BMP_PaletteEntry; // from `engine/drawing/Bmp.h`
struct BMP_Image;        // from `engine/drawing/Bmp.h`

enum_scoped_forward(FileFlags) : uint32;
enum_scoped_forward_end(FileFlags);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define IMAGE_MAXLISTS			32			// 2^32 - 1 possible images...

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

// used by `Image_DisplayScaled2` for
//  `IDirect3DDevice3->DrawPrimitive(D3DPT_TRIANGLESTRIP, IMAGE_VERTEXFLAGS, vertices, 4, D3DDP_DONOTLIGHT|D3DDP_WAIT)`
#define IMAGE_VERTEXFLAGS		(D3DFVF_DIFFUSE|D3DFVF_XYZRHW|D3DFVF_TEX1)

flags_scoped(Image_GlobFlags) : uint32
{
	IMAGE_GLOB_FLAG_NONE        = 0,
	IMAGE_GLOB_FLAG_INITIALISED = 0x1,
};
flags_scoped_end_at(Image_GlobFlags, 0x4, 81);

flags_scoped(ImageFlags) : uint32
{
	IMAGE_FLAG_NONE    = 0,

	IMAGE_FLAG_TRANS   = 0x2,
	IMAGE_FLAG_TEXTURE = 0x4,


	IMAGE_FLAG_FROMPALETTE = 0x80000000,
};
flags_scoped_end_at(ImageFlags, 0x4, 94);

enum class Image_TextureMode : sint32
{
	Normal            = 0,
	Subtractive       = 1,
	Additive          = 2,
	Transparent       = 3,

	Fixed_Subtractive = 4,	// Not affected by the global intensity value
	Fixed_Additive    = 5,
	Fixed_Transparent = 6,

	Count = 7,
};
assert_sizeof_at(Image_TextureMode, 0x4, 110);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct ImageVertex
{
	/*00,10*/ Vector4F position;
	/*10,4*/ uint32 colour;
	/*14,4*/ real32 tu;
	/*18,4*/ real32 tv;
	/*1c*/
};
assert_sizeof_at(ImageVertex, 0x1c, 128);

struct Image
{
	/*00,4*/ IDirectDrawSurface4* surface;
	//IDirect3DTexture2* texture;
	//D3DTEXTUREHANDLE textureHandle;
	/*04,4*/ uint32 width;
	/*08,4*/ uint32 height;
	/*0c,4*/ uint32 penZero; // Surface colour.
	/*10,4*/ uint32 pen255;  // Surface colour.
	/*14,4*/ ColourRGBAPacked penZeroRGB;
	/*18,4*/ ImageFlags flags;
	/*1c,4*/ Image *nextFree;
	/*20*/
};
assert_sizeof_at(Image, 0x20, 145);

struct Image_Globs
{
	// [globs: start]
	/*00,80*/ Image* listSet[IMAGE_MAXLISTS];		// Images list
	/*80,4*/ Image* freeList;
	/*84,4*/ uint32 listCount;						// number of lists.
	/*88,4*/ Image_GlobFlags flags;
	// [globs: end]
	/*8c*/
};
assert_sizeof_at(Image_Globs, 0x8c, 158);

using Image_ListSet = ListSet::WrapperCollection<Gods98::Image_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00533908>
extern Image_Globs imageGlobs;

extern Image_ListSet imageListSet;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions







// <LegoRR.exe @0047d410>
void __cdecl Image_Initialise(void);

// <LegoRR.exe: address not established>
void __cdecl Image_Shutdown(void);

// <LegoRR.exe @0047d470>
void __cdecl Image_Remove(Image* dead);

// <LegoRR.exe @0047d490>
bool32 __cdecl Image_CopyToDataToSurface(IDirectDrawSurface4* surface, const BMP_Image* image);

/// LEGACY: Use DirectDraw_CopySurface.
// <LegoRR.exe @0047d520>
bool32 __cdecl Image_8BitSourceCopy(const DDSURFACEDESC2* desc, const BMP_Image* image);

/// LEGACY: Use DirectDraw_CountMaskBits.
// <LegoRR.exe @0047d700>
uint32 __cdecl Image_CountMaskBits(uint32 mask);

/// LEGACY: Use DirectDraw_CountMaskBitShift.
// <LegoRR.exe @0047d720>
uint32 __cdecl Image_CountMaskBitShift(uint32 mask);

/// LEGACY: Use DirectDraw_FlipSurface.
// <LegoRR.exe @0047d740>
void __cdecl Image_FlipSurface(const DDSURFACEDESC2* desc);

/// LEGACY: Use DirectDraw_CopySurface.
// <LegoRR.exe @0047d800>
bool32 __cdecl Image_24BitSourceCopy(const DDSURFACEDESC2* desc, const BMP_Image* image);

// <LegoRR.exe @0047d9d0>
Image* __cdecl Image_LoadBMPScaled(const char* fileName, uint32 width, uint32 height);













// <LegoRR.exe @0047db90>
ColourRGBAPacked __cdecl Image_RGB2CR(uint8 r, uint8 g, uint8 b);







// <LegoRR.exe @0047dbc0>
void __cdecl Image_SetPenZeroTrans(Image* image);

// <LegoRR.exe @0047dbf0>
void __cdecl Image_SetupTrans(Image* image, real32 lowr, real32 lowg, real32 lowb, real32 highr, real32 highg, real32 highb);


void Image_SetupTrans2(Image* image, real32 lowr, real32 lowg, real32 lowb, real32 highr, real32 highg, real32 highb, bool truncateTo16Bit);

// <LegoRR.exe @0047dcb0>
void __cdecl Image_DisplayScaled(Image* image, OPTIONAL const Area2F* src, OPTIONAL const Point2F* destPos, OPTIONAL const Point2F* destSize);


void Image_DisplayScaled2(Image* image, OPTIONAL const Area2F* src, OPTIONAL const Point2F* destPos,
						  OPTIONAL const Point2F* destSize, sint32 drawScale, bool forceRender = false);

// <LegoRR.exe @0047de60>
void* __cdecl Image_LockSurface(Image* image, OUT uint32* pitch, OUT uint32* bpp);

// <LegoRR.exe @0047ded0>
void __cdecl Image_UnlockSurface(Image* image);

/// LEGACY: Previously named Image_GetPen255. Converts Palette Entry 255 to big endian. Don't use.
// <LegoRR.exe @0047def0>
uint32 __cdecl Image_GetPen255BigEndian(Image* image);

/// LEGACY: Previously named Image_GetPixelMask. Converts pixel mask to big endian. Don't use.
// <LegoRR.exe @0047df50>
uint32 __cdecl Image_GetPixelMaskBigEndian(Image* image);










// Returns pixel as it is stored in the surface.
// <LegoRR.exe @0047dfa0>
bool32 __cdecl Image_GetPixel(Image* image, uint32 x, uint32 y, OUT uint32* colour);





// <LegoRR.exe @0047e050>
Image* __cdecl Image_Create(IDirectDrawSurface4* surface, uint32 width, uint32 height, ColourRGBAPacked penZero, ColourRGBAPacked pen255);

/// LEGACY:
// <LegoRR.exe @0047e0c0>
void __cdecl Image_AddList(void);

// <LegoRR.exe @0047e130>
void __cdecl Image_RemoveAll(void);

// <LegoRR.exe @0047e190>
uint32 __cdecl Image_DDColorMatch(IDirectDrawSurface4* surface, ColourRGBAPacked cr);

// <LegoRR.exe @0047e2d0>
void __cdecl Image_CR2RGB(ColourRGBAPacked cr, OPTIONAL OUT uint8* r, OPTIONAL OUT uint8* g, OPTIONAL OUT uint8* b);




// <LegoRR.exe @0047e300>
void __cdecl Image_GetScreenshot(OUT Image* image, uint32 xsize, uint32 ysize);

// <LegoRR.exe @0047e3e0>
void __cdecl Image_InitFromSurface(Image* newImage, IDirectDrawSurface4* surface, uint32 width, uint32 height,
								   ColourRGBAPacked penZero, ColourRGBAPacked pen255);

// <LegoRR.exe @0047e440>
bool32 __cdecl Image_SaveBMP(Image* image, const char* fname);




// <missing>
//void __cdecl Image_GetPenZero(const Image* image, OPTIONAL OUT real32* r, OPTIONAL OUT real32* g, OPTIONAL OUT real32* b);







/*Image* __cdecl Image_LoadBMPTexture(const char* filename);


void __cdecl Image_DisplayScaled2(Image* image, const Area2F* src, const Point2F* destPos, const Point2F* destSize, Image_TextureMode textureMode, real32 level, const Point2F* uvs);
void __cdecl Image_DisplayScaled(Image* image, const Area2F* src, const Point2F* destPos, const Point2F* destSize);
void* __cdecl Image_LockSurface(Image* image, uint32* pitch, uint32* bpp);
void __cdecl Image_UnlockSurface(Image* image);


uint32 __cdecl Image_RGB2CR(unsigned char r, unsigned char g, unsigned char b);

*/

#ifdef DEBUG
	#define Image_CheckInit()			if (!(imageGlobs.flags & Gods98::Image_GlobFlags::IMAGE_GLOB_FLAG_INITIALISED)) Gods98::Error_Fatal(true, "Error: Image_Intitialise() Has Not Been Called");
#else
	#define Image_CheckInit()
#endif

#define Image_LoadBMP(n)					Image_LoadBMPScaled((n),0,0)
#define Image_Display(p,l)					Image_DisplayScaled((p),nullptr,(l),nullptr)

#define Image_SetupTransBlack(p)			Image_SetupTrans((p),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f)

#define Image_SetupTransBlack2(p,trunc16)	Image_SetupTrans2((p),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,(trunc16))

// <inlined>
__inline sint32 Image_GetWidth(const Image* p) { return p->width; }

// <inlined>
__inline sint32 Image_GetHeight(const Image* p) { return p->height; }

#pragma endregion

}
