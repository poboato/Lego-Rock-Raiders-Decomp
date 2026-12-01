// DirectDraw.h : 
//
/// APIS: IDirect3DRMDevice3,
///       IDirect3D3,
///       IDirectDraw[14], IDirectDrawClipper, IDirectDrawPalette, IDirectDrawSurface4
/// DEPENDENCIES: Bmp, Files, Main, Maths, Utils, (Dxbug, Errors, Memory)
/// DEPENDENTS: Animation, Containers, Draw, Flic, Image, Main, Movie, Init,
///             Lego, Loader, NERPs, RadarMap

#pragma once

#include "../platform/windows.h"

#include "../common.h"
#include "colour.h"
#include "geometry.h"

/**********************************************************************************
 ******** Forward Global Namespace Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct IDirectDraw;
struct IDirectDraw4;
struct IDirectDrawSurface4;
struct IDirectDrawClipper;
struct _D3DDeviceDesc;
typedef struct _D3DDeviceDesc			D3DDEVICEDESC, * LPD3DDEVICEDESC;
struct _DDSURFACEDESC2;
typedef struct _DDSURFACEDESC2			DDSURFACEDESC2, FAR* LPDDSURFACEDESC2;
struct _DDPIXELFORMAT;
typedef struct _DDPIXELFORMAT			DDPIXELFORMAT, FAR* LPDDPIXELFORMAT;

#pragma endregion

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct BMP_Image;        // from `engine/drawing/Bmp.h`
struct BMP_PaletteEntry; // from `engine/drawing/Bmp.h`

enum_scoped_forward(FileFlags) : uint32;
enum_scoped_forward_end(FileFlags);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define GRAPHICS_MAXDRIVERS				20
#define GRAPHICS_MAXDEVICES				20
#define GRAPHICS_MAXMODES				200
#define GRAPHICS_DRIVERSTRINGLEN		256
#define GRAPHICS_DEVICESTRINGLEN		256
#define GRAPHICS_MODESTRINGLEN			256

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum Graphics_DriverFlags : uint32
{
	GRAPHICS_DRIVER_FLAG_NONE			= 0,

	GRAPHICS_DRIVER_FLAG_VALID			= 0x1,
	GRAPHICS_DRIVER_FLAG_PRIMARY		= 0x10,
	GRAPHICS_DRIVER_FLAG_WINDOWOK		= 0x20,
};
flags_enum(Graphics_DriverFlags); assert_sizeof_at(Graphics_DriverFlags, 0x4, 85);

enum Graphics_DeviceFlags : uint32
{
	GRAPHICS_DEVICE_FLAG_NONE			= 0,

	GRAPHICS_DEVICE_FLAG_VALID			= 0x1,
	GRAPHICS_DEVICE_FLAG_DEPTH8			= 0x10,
	GRAPHICS_DEVICE_FLAG_DEPTH16		= 0x20,
	GRAPHICS_DEVICE_FLAG_DEPTH24		= 0x40,
	GRAPHICS_DEVICE_FLAG_DEPTH32		= 0x80,
	GRAPHICS_DEVICE_FLAG_ZBUFF8			= 0x100,
	GRAPHICS_DEVICE_FLAG_ZBUFF16		= 0x200,
	GRAPHICS_DEVICE_FLAG_ZBUFF24		= 0x400,
	GRAPHICS_DEVICE_FLAG_ZBUFF32		= 0x800,
	GRAPHICS_DEVICE_FLAG_COLOUR			= 0x1000,
	GRAPHICS_DEVICE_FLAG_HARDWARE		= 0x2000,
	GRAPHICS_DEVICE_FLAG_VIDEOTEXTURE	= 0x4000,
	GRAPHICS_DEVICE_FLAG_SYSTEMTEXTURE	= 0x8000,
};
flags_enum(Graphics_DeviceFlags); assert_sizeof_at(Graphics_DeviceFlags, 0x4, 106);

enum Graphics_ModeFlags : uint32
{
	GRAPHICS_MODE_FLAG_NONE				= 0,

	GRAPHICS_MODE_FLAG_VALID			= 0x1,
};
flags_enum(Graphics_ModeFlags); assert_sizeof_at(Graphics_ModeFlags, 0x4, 115);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Graphics_Driver
{
	/*000,10*/ GUID guid;
	/*010,100*/ char desc[GRAPHICS_DRIVERSTRINGLEN];
	/*110,4*/ Graphics_DriverFlags flags;
	/*114*/
};
assert_sizeof_at(Graphics_Driver, 0x114, 132);

struct Graphics_Device
{
	/*000,10*/ GUID guid;
	/*010,100*/ char desc[GRAPHICS_DEVICESTRINGLEN];
	/*110,4*/ Graphics_DeviceFlags flags;
	/*114*/
};
assert_sizeof_at(Graphics_Device, 0x114, 142);

struct Graphics_Mode
{
	/*000,4*/ uint32 width;
	/*004,4*/ uint32 height;
	/*008,4*/ uint32 bitDepth;
	/*00c,100*/ char desc[GRAPHICS_MODESTRINGLEN];
	/*10c,4*/ Graphics_ModeFlags flags;
	/*110*/
};
assert_sizeof_at(Graphics_Mode, 0x110, 154);

struct DirectDraw_Globs
{
	// [globs: start]
	/*00,4*/ HWND hWnd;
	/*04,4*/ IDirectDraw4* lpDirectDraw;
	/*08,4*/ IDirectDrawSurface4* fSurf;
	/*0c,4*/ IDirectDrawSurface4* bSurf;
	/*10,4*/ IDirectDrawSurface4* zSurf;			// (unused)
	/*14,4*/ IDirectDrawClipper* lpFrontClipper;
	/*18,4*/ IDirectDrawClipper* lpBackClipper;
	/*1c,4*/ Graphics_Driver* driverList;
	/*20,4*/ Graphics_Driver* selectedDriver;		// (unused)
	/*24,4*/ Graphics_Device* deviceList;
	/*28,4*/ Graphics_Device* selectedDevice;		// (unused)
	/*2c,4*/ Graphics_Mode* modeList;
	/*30,4*/ uint32 driverCount;
	/*34,4*/ uint32 deviceCount;
	/*38,4*/ uint32 modeCount;
	/*3c,4*/ bool32 fullScreen;
	/*40,4*/ uint32 width;
	/*44,4*/ uint32 height;
	// [globs: end]
	/*48*/
};
assert_sizeof_at(DirectDraw_Globs, 0x48, 181);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @0076ac80>
extern DirectDraw_Globs directDrawGlobs;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: address not established>
IDirectDraw4* __cdecl noinline(DirectDraw)(void);
__inline IDirectDraw4* DirectDraw(void) { return directDrawGlobs.lpDirectDraw; }

// <LegoRR.exe: address not established>
IDirectDrawSurface4* __cdecl noinline(DirectDraw_bSurf)(void);
__inline IDirectDrawSurface4* DirectDraw_bSurf(void) { return directDrawGlobs.bSurf; }

// <unused>
__inline IDirectDrawSurface4* DirectDraw_fSurf(void) { return directDrawGlobs.fSurf; }

// <unused>
__inline bool32 DirectDraw_FullScreen(void) { return directDrawGlobs.fullScreen; }

// <LegoRR.exe: address not established>
void __cdecl DirectDraw_Initialise(HWND hWnd);

// <LegoRR.exe: address not established>
bool32 __cdecl DirectDraw_EnumDrivers(OUT Graphics_Driver* list, OUT uint32* count);

// <LegoRR.exe @0047c1f0>
BOOL __stdcall DirectDraw_EnumDriverCallback(GUID* lpGUID, char* lpDriverDescription, char* lpDriverName, void* lpContext);

// <LegoRR.exe @0047c2e0>
bool32 __cdecl DirectDraw_EnumDevices(const Graphics_Driver* driver, OUT Graphics_Device* list, OUT uint32* count);

// <LegoRR.exe @0047c380>
HRESULT __stdcall DirectDraw_EnumDeviceCallback(GUID* lpGuid, char* lpDeviceDescription,
												char* lpDeviceName, D3DDEVICEDESC* lpHWDesc,
												D3DDEVICEDESC* lpHELDesc, void* lpContext);

// <LegoRR.exe @0047c4b0>
bool32 __cdecl DirectDraw_EnumModes(const Graphics_Driver* driver, bool32 fullScreen, OUT Graphics_Mode* list, OUT uint32* count);

// <LegoRR.exe @0047c550>
HRESULT __stdcall DirectDraw_EnumModeCallback(DDSURFACEDESC2* lpDDSurfaceDesc, void* lpContext);

// <LegoRR.exe @0047c610>
bool32 __cdecl DirectDraw_Setup(bool32 fullscreen, const Graphics_Driver* driver, const Graphics_Device* device,
								const Graphics_Mode* mode, uint32 xPos, uint32 yPos, uint32 width, uint32 height);

// <LegoRR.exe @0047c8d0>
void __cdecl DirectDraw_Flip(void);

// <LegoRR.exe @0047c8f0>
bool32 __cdecl DirectDraw_SaveBMP(IDirectDrawSurface4* surface, const char* fname);




// <LegoRR.exe @0047cc20>
void __cdecl DirectDraw_ReturnFrontBuffer(void);

// <LegoRR.exe @0047cc50>
void __cdecl DirectDraw_BlitBuffers(void);

// <LegoRR.exe @0047ccf0>
void __cdecl DirectDraw_Shutdown(void);

// Adjust the texture usage for cards that don't like 8 bit textures...
// <LegoRR.exe @0047cd50>
void __cdecl DirectDraw_AdjustTextureUsage(IN OUT uint32* textureUsage);

// <LegoRR.exe @0047cdd0>
bool32 __cdecl DirectDraw_GetAvailTextureMem(OUT uint32* total, OUT uint32* avail);

/// LEGACY: Use DirectDraw_ClearRGB or DirectDraw_ClearRGBF.
// <LegoRR.exe @0047ce20>
void __cdecl DirectDraw_Clear(OPTIONAL const Area2F* window, ColourBGRAPacked bgrColour);
















// <LegoRR.exe @0047cee0>
bool32 __cdecl DirectDraw_CreateClipper(bool32 fullscreen, uint32 width, uint32 height);

/// LEGACY: Use DirectDraw_CopySurface.
// Original Name: DirectDraw_Blt8To16
// <LegoRR.exe @0047d000>
void __cdecl DirectDraw_Blt8ToSurface(IDirectDrawSurface4* target, IDirectDrawSurface4* source, const BMP_PaletteEntry* palette);


void DirectDraw_FlipSurface(void* buffer, uint32 height, uint32 pitch);


void DirectDraw_FlipSurface(const BMP_Image* image);


void DirectDraw_FlipSurface(const DDSURFACEDESC2* desc);


bool DirectDraw_CopySurface(const BMP_Image* dstImage, const BMP_Image* srcImage, bool flip);


bool DirectDraw_CopySurface(const BMP_Image* dstImage, const DDSURFACEDESC2* srcDesc, bool flip, OPTIONAL const BMP_PaletteEntry* srcPalette = nullptr);


bool DirectDraw_CopySurface(const DDSURFACEDESC2* dstDesc, const BMP_Image* srcImage, bool flip);


bool DirectDraw_CopySurface(const DDSURFACEDESC2* dstDesc, const DDSURFACEDESC2* srcDesc, bool flip, OPTIONAL const BMP_PaletteEntry* srcPalette = nullptr);


bool DirectDraw_CopySurface(IDirectDrawSurface4* dstSurf, IDirectDrawSurface4* srcSurf, bool flip, OPTIONAL const BMP_PaletteEntry* srcPalette = nullptr);




/// LEGACY: Use DirectDraw_ToColourFromRGB.
// <LegoRR.exe @0047d2d0>
uint32 __cdecl DirectDraw_GetColour(IDirectDrawSurface4* surf, ColourBGRAPacked bgrColour);
















// <LegoRR.exe @0047d3f0>
uint32 __cdecl DirectDraw_CountMaskBits(uint32 mask);













constexpr uint32 DirectDraw_BitToByteDepth(uint32 bitDepth)
{
	return (bitDepth + 7) / 8;
}


constexpr uint32 DirectDraw_BitCountToMask(uint32 bitCount, uint32 bitShift = 0)
{
	// Note: Left shifting as many bits as the type size is undefined behaviour.
	if (bitShift >= (sizeof(uint32) * 8)) return 0;
	return (((bitCount >= (sizeof(uint32) * 8)) ? 0u : (1u << bitCount)) - 1) << bitShift;
}


constexpr uint32 DirectDraw_ShiftChannelByte(uint8 value, uint32 bitCount, uint32 bitShift)
{
	// Note: Left shifting as many bits as the type size is undefined behaviour.
	if (bitShift >= (sizeof(uint32) * 8)) return 0;
	return ((value >> (8 - bitCount)) << bitShift);
}


constexpr uint8 DirectDraw_UnshiftChannelByte(uint32 value, uint32 bitCount, uint32 bitShift)
{
	return (((value >> bitShift) & DirectDraw_BitCountToMask(bitCount)) << (8 - bitCount));
}


constexpr void* DirectDraw_PixelAddress(void* buffer, uint32 pitch, uint32 bitDepth, uint32 x, uint32 y)
{
	return (static_cast<uint8*>(buffer) + (y * pitch) + (x * DirectDraw_BitToByteDepth(bitDepth)));
}


constexpr const void* DirectDraw_PixelAddress(const void* buffer, uint32 pitch, uint32 bitDepth, uint32 x, uint32 y)
{
	return DirectDraw_PixelAddress(const_cast<void*>(buffer), pitch, bitDepth, x, y);
}

// <inlined>
inline bool32 DirectDraw_SetupFullScreen(const Graphics_Driver* driver, const Graphics_Device* device, const Graphics_Mode* mode)
{
	return DirectDraw_Setup(true, driver, device, mode, 0, 0, 320, 200);
}

// <inlined>
inline bool32 DirectDraw_SetupWindowed(const Graphics_Device* device, uint32 xPos, uint32 yPos, uint32 width, uint32 height)
{
	return DirectDraw_Setup(false, nullptr, device, nullptr, xPos, yPos, width, height);
}

#pragma endregion

}
