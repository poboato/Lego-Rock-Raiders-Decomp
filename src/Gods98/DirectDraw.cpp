// DirectDraw.cpp : 
//

#include "../platform/windows.h"
#include "../platform/ddraw.h"
#include "../platform/d3drm.h"

#include "Errors.h"
#include "Files.h"
#include "Memory.h"
#include "Dxbug.h"
#include "Graphics.h"
#include "Main.h"
#include "Bmp.h"
#include "Draw.h"

#include "DirectDraw.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @0076ac80>
__declspec(selectany) DirectDraw_Globs directDrawGlobs = { 0 };
}


static uint32 _directDrawBitDepth = 0;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
IDirectDraw4* __cdecl Gods98::noinline(DirectDraw)(void)
{
	log_firstcall();

	return DirectDraw();
}

// <LegoRR.exe: no separate copy>
IDirectDrawSurface4* __cdecl Gods98::noinline(DirectDraw_bSurf)(void)
{
	log_firstcall();

	return DirectDraw_bSurf();
}

/*
// <unused>
__inline IDirectDrawSurface4* __cdecl Gods98::DirectDraw_fSurf()
{
	return directDrawGlobs.fSurf;
}

// <unused>
__inline bool32 __cdecl Gods98::DirectDraw_FullScreen()
{
	return directDrawGlobs.fullScreen;
}
*/

//__inline bool32 __cdecl DirectDraw_SetupFullScreen(lpDirectDraw_Driver driver, lpDirectDraw_Device device, lpDirectDraw_Mode mode)	{ return DirectDraw_Setup(true, driver, device, mode, 0, 0, 320, 200); }
//__inline bool32 __cdecl DirectDraw_SetupWindowed(lpDirectDraw_Device device, ULONG xPos, ULONG yPos, ULONG width, ULONG height)		{ return DirectDraw_Setup(false, nullptr, device, nullptr, xPos, yPos, width, height); }

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::DirectDraw_Initialise(HWND hWnd)
{
	log_firstcall();

	directDrawGlobs.driverCount = 0;
	directDrawGlobs.driverList  = nullptr;
	directDrawGlobs.deviceCount = 0;
	directDrawGlobs.deviceList  = nullptr;
	directDrawGlobs.modeCount   = 0;
	directDrawGlobs.modeList    = nullptr;
	directDrawGlobs.hWnd = hWnd;

	directDrawGlobs.lpDirectDraw = nullptr;
	directDrawGlobs.fSurf = directDrawGlobs.bSurf = directDrawGlobs.zSurf = nullptr;

	directDrawGlobs.lpFrontClipper = nullptr;

}

// <LegoRR.exe: no separate copy>
bool32 __cdecl Gods98::DirectDraw_EnumDrivers(OUT Graphics_Driver* list, OUT uint32* count)
{

	directDrawGlobs.driverList = list;
	// Enumerate each driver and record its GUID and description
	legacy::DirectDrawEnumerateA(DirectDraw_EnumDriverCallback, nullptr);

	*count = directDrawGlobs.driverCount;
	return true;
}

// <LegoRR.exe @0047c1f0>
BOOL __stdcall Gods98::DirectDraw_EnumDriverCallback(GUID* lpGUID, char* lpDriverDescription, char* lpDriverName, void* lpContext)
{
	directDrawGlobs.driverList[directDrawGlobs.driverCount].flags = Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_VALID;

	// Record the GUID
	if (lpGUID != nullptr) directDrawGlobs.driverList[directDrawGlobs.driverCount].guid = *lpGUID;
	else directDrawGlobs.driverList[directDrawGlobs.driverCount].flags |= Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_PRIMARY;

#pragma message ( "TODO: Find out if driver can work in a window" )
	if (lpGUID == nullptr) directDrawGlobs.driverList[directDrawGlobs.driverCount].flags |= Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_WINDOWOK;

	std::sprintf(directDrawGlobs.driverList[directDrawGlobs.driverCount].desc, "%s (%s)", lpDriverDescription, lpDriverName);

	directDrawGlobs.driverCount++;

	return true;
}

// <LegoRR.exe @0047c2e0>

bool32 __cdecl Gods98::DirectDraw_EnumDevices(const Graphics_Driver* driver, OUT Graphics_Device* list, OUT uint32* count)
{

	bool32 res = false;

	directDrawGlobs.deviceCount = 0;

	/// FIXME: Passing const_cast<GUID*>(&driver->guid) instead of assigned guid local variable
	GUID* guid = nullptr;
	if (driver->flags & Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_PRIMARY) guid = nullptr;
	else guid = const_cast<GUID*>(&driver->guid);

	IDirectDraw* lpDD1;
	if (legacy::DirectDrawCreate(const_cast<GUID*>(&driver->guid), &lpDD1, nullptr) == DD_OK) {
		IDirectDraw4* lpDD;
		if (lpDD1->QueryInterface(IID_IDirectDraw4, (void**)&lpDD) == DD_OK) {

			IDirect3D3* lpD3D;
			if (lpDD->QueryInterface(IID_IDirect3D3, (void**)&lpD3D) == DD_OK) {

				directDrawGlobs.deviceList = list;
				((HRESULT (__stdcall*)(IDirect3D3*, void*, void*))(*(void***)lpD3D)[3])(lpD3D, (void*)DirectDraw_EnumDeviceCallback, nullptr);
				res = true;

				lpD3D->Release();
			} else Error_Warn(true, "Unable to obtain Direct3D3");
			lpDD->Release();
		} else Error_Warn(true, "Unable to obtain DirectDraw4");
		lpDD1->Release();
	} else Error_Warn(true, "Unable to create DirectDraw");

	*count = directDrawGlobs.deviceCount;

	return res;
}

// <LegoRR.exe @0047c380>
HRESULT __stdcall Gods98::DirectDraw_EnumDeviceCallback(GUID* lpGuid, char* lpDeviceDescription,
														char* lpDeviceName, D3DDEVICEDESC* lpHWDesc,
														D3DDEVICEDESC* lpHELDesc, void* lpContext)
{
	Graphics_Device* dev = &directDrawGlobs.deviceList[directDrawGlobs.deviceCount];
	D3DDEVICEDESC* desc;

	dev->flags = Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_VALID;
	if (lpHWDesc->dcmColorModel != 0){
		dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_HARDWARE;
		desc = lpHWDesc;
	} else desc = lpHELDesc;

	if (desc->dwFlags & D3DDD_COLORMODEL) if (desc->dcmColorModel == D3DCOLOR_RGB) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_COLOUR;
	if (desc->dwFlags & D3DDD_DEVICERENDERBITDEPTH){
		if (desc->dwDeviceRenderBitDepth & DDBD_8) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_DEPTH8;
		if (desc->dwDeviceRenderBitDepth & DDBD_16) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_DEPTH16;
		if (desc->dwDeviceRenderBitDepth & DDBD_24) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_DEPTH24;
		if (desc->dwDeviceRenderBitDepth & DDBD_32) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_DEPTH32;
	}

	if (desc->dwFlags & D3DDD_DEVCAPS){
		if (desc->dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_VIDEOTEXTURE;
		else if (desc->dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY) dev->flags |= Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_SYSTEMTEXTURE;
	}

	dev->guid = *lpGuid;
	std::sprintf(dev->desc, "%s (%s)", lpDeviceName, lpDeviceDescription);

	directDrawGlobs.deviceCount++;

	return D3DENUMRET_OK;
}

// <LegoRR.exe @0047c550>

HRESULT __stdcall Gods98::DirectDraw_EnumModeCallback(DDSURFACEDESC2* lpDDSurfaceDesc, void* lpContext)
{
	Graphics_Mode* mode = &directDrawGlobs.modeList[directDrawGlobs.modeCount];
	
	mode->flags = Graphics_ModeFlags::GRAPHICS_MODE_FLAG_VALID;
	mode->width = lpDDSurfaceDesc->dwWidth;
	mode->height = lpDDSurfaceDesc->dwHeight;
	mode->bitDepth = lpDDSurfaceDesc->ddpfPixelFormat.dwRGBBitCount;

	if (*(int *)lpContext != 0) {
		std::sprintf(mode->desc, "%ix%i (%i bit)", lpDDSurfaceDesc->dwWidth, lpDDSurfaceDesc->dwHeight, lpDDSurfaceDesc->ddpfPixelFormat.dwRGBBitCount);
	} else {
		std::sprintf(mode->desc, "%ix%i", lpDDSurfaceDesc->dwWidth, lpDDSurfaceDesc->dwHeight);
	}

	if ((*(int *)lpContext == 0) && (directDrawGlobs.modeCount != 0)) {
		uint32 windowsBitDepth = Graphics_GetWindowsBitDepth();
		if (mode->bitDepth != windowsBitDepth) {
			mode->flags = mode->flags & ~Graphics_ModeFlags::GRAPHICS_MODE_FLAG_VALID;
			return 1;
		}
	}
	directDrawGlobs.modeCount = directDrawGlobs.modeCount + 1;
	return 1;
}

// <LegoRR.exe @0047c610>

bool32 __cdecl Gods98::DirectDraw_Setup(bool32 fullscreen, const Graphics_Driver* driver, const Graphics_Device* device,
										const Graphics_Mode* mode, uint32 xPos, uint32 yPos, uint32 width, uint32 height)
{
	GUID* guid = nullptr;
	uint32 bpp = 16;
	IDirectDraw* ddraw1;
	HRESULT r;

	if (driver != nullptr && !(driver->flags & Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_VALID)) {
		driver = nullptr;
	}
	if (device != nullptr && !(device->flags & Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_VALID)) {
		device = nullptr;
	}
	if (mode != nullptr) {
		if (!(mode->flags & Graphics_ModeFlags::GRAPHICS_MODE_FLAG_VALID)) {
			mode = nullptr;
		}
		if (mode != nullptr) {
			width = mode->width;
			height = mode->height;
			bpp = mode->bitDepth;
		}
	}

	directDrawGlobs.width = width;
	directDrawGlobs.height = height;
	directDrawGlobs.fullScreen = fullscreen;
	if (driver != nullptr) {
		guid = (driver->flags & Graphics_DriverFlags::GRAPHICS_DRIVER_FLAG_PRIMARY) ? nullptr : const_cast<GUID*>(&driver->guid);
	}

	Main_SetupDisplay(fullscreen, xPos, yPos, width, height);

	if (legacy::DirectDrawCreate(guid, &ddraw1, nullptr) == DD_OK) {
		if (ddraw1->QueryInterface(IID_IDirectDraw4, (void**)&directDrawGlobs.lpDirectDraw) == DD_OK) {
			if (directDrawGlobs.lpDirectDraw->SetCooperativeLevel(directDrawGlobs.hWnd, fullscreen ? (DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN) : DDSCL_NORMAL) == DD_OK) {
				if (fullscreen) r = directDrawGlobs.lpDirectDraw->SetDisplayMode(width, height, bpp, 0, 0);
				else r = DD_OK;

				if (r == DD_OK) {
					DDSURFACEDESC2 desc;
					int i;
					DWORD* p = (DWORD*)&desc;
					for (i = 0x1f; i != 0; i--) {
						*p++ = 0;
					}
					desc.dwSize = sizeof(desc);
					desc.dwFlags = DDSD_CAPS;
					desc.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_PRIMARYSURFACE;
					if (fullscreen) {
						desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
						desc.dwBackBufferCount = 1;
						desc.ddsCaps.dwCaps = DDSCAPS_3DDEVICE | DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
					}

					if (directDrawGlobs.lpDirectDraw->CreateSurface(&desc, &directDrawGlobs.fSurf, nullptr) == DD_OK) {
						if (!fullscreen) {
							desc.ddsCaps.dwCaps &= ~DDSCAPS_PRIMARYSURFACE;
							desc.ddsCaps.dwCaps |= DDSCAPS_OFFSCREENPLAIN;
							desc.dwFlags |= (DDSD_HEIGHT | DDSD_WIDTH);
							desc.dwWidth = width;
							desc.dwHeight = height;
							r = ((HRESULT (__stdcall*)(IDirectDraw4*, LPDDSURFACEDESC2, LPDIRECTDRAWSURFACE4*, IUnknown*))(*(void***)directDrawGlobs.lpDirectDraw)[6])(directDrawGlobs.lpDirectDraw, &desc, &directDrawGlobs.bSurf, nullptr);
						} else {
							DDSCAPS2 caps;
							std::memset(&caps, 0, sizeof(caps));
							caps.dwCaps = DDSCAPS_BACKBUFFER;
							r = ((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPDDSCAPS2, LPDIRECTDRAWSURFACE4*))(*(void***)directDrawGlobs.fSurf)[12])(directDrawGlobs.fSurf, &caps, &directDrawGlobs.bSurf);
						}

						if (r == DD_OK) {
							if (DirectDraw_CreateClipper(fullscreen, width, height) &&
								Graphics_SetupDirect3D(device, ddraw1, directDrawGlobs.bSurf, fullscreen)) {
								ddraw1->Release();
								if (fullscreen) ::ShowCursor(FALSE);
								return true;
							}
							directDrawGlobs.bSurf->Release();
							directDrawGlobs.bSurf = nullptr;
						}
						directDrawGlobs.fSurf->Release();
						directDrawGlobs.fSurf = nullptr;
					}
				}
			}
			directDrawGlobs.lpDirectDraw->Release();
			directDrawGlobs.lpDirectDraw = nullptr;
		}
		ddraw1->Release();
	}
	return false;
}

// <LegoRR.exe @0047c8d0>

void __cdecl Gods98::DirectDraw_Flip(void)
{
	if (directDrawGlobs.fullScreen) {
		directDrawGlobs.fSurf->Flip(nullptr, DDFLIP_WAIT);
		return;
	}
	DirectDraw_BlitBuffers();
}

VC5_SYMPAD_Y(18, 564);
// <LegoRR.exe @0047c8f0>

bool32 __cdecl Gods98::DirectDraw_SaveBMP(IDirectDrawSurface4* surface, const char* fname)
{
	DDSURFACEDESC2 desc;
	File* f;
	uint8* buffer;
	uint32 x, y, i, lineLen, size, pixel, bpp;
	uint32 rBits = 0, gBits = 0, bBits = 0, gbBits;
	bool32 result = false;
	BMP_Header header = { 0 };

	if (f = File_Open(fname, "wb")) {
		std::memset(&desc, 0, sizeof(DDSURFACEDESC2));
		desc.dwSize = sizeof(DDSURFACEDESC2);
		if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)surface)[25])(surface, nullptr, &desc, DDLOCK_WAIT, nullptr) == DD_OK) {
			lineLen = desc.dwWidth * 3;
			lineLen = ((lineLen % 4) ? 4 : 0) + (lineLen / 4) * 4;
			size = lineLen * desc.dwHeight;
			if (buffer = (uint8*)std::malloc(size)) {
				std::memset(buffer, 0, size);
				bpp = desc.ddpfPixelFormat.dwRGBBitCount / 8;

				for (i = 0; i < 32; i++) if ((desc.ddpfPixelFormat.dwRBitMask >> i) & 1) rBits++;
				for (i = 0; i < 32; i++) if ((desc.ddpfPixelFormat.dwGBitMask >> i) & 1) gBits++;
				for (i = 0; i < 32; i++) if ((desc.ddpfPixelFormat.dwBBitMask >> i) & 1) bBits++;
				gbBits = bBits + gBits;

				for (y = 0; y < desc.dwHeight; y++) {
					for (x = 0; x < desc.dwWidth; x++) {
						pixel = *(uint32*)((uint8*)desc.lpSurface + (y * desc.lPitch) + (x * bpp));
						buffer[((desc.dwHeight - y) - 1) * lineLen + (x * 3) + 2] = (uint8)(pixel >> gbBits) << (8 - rBits);
						buffer[((desc.dwHeight - y) - 1) * lineLen + (x * 3) + 1] = (uint8)(pixel >> bBits) << (8 - gBits);
						buffer[((desc.dwHeight - y) - 1) * lineLen + (x * 3) + 0] = (uint8)pixel << (8 - bBits);
					}
				}
				result = true;
			}
			((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT))(*(void***)surface)[32])(surface, nullptr);

			header.file.bmp_str[0] = 'B';
			header.file.bmp_str[1] = 'M';
			header.file.file_size = size + sizeof(BMP_Header);
			header.file.img_offset = sizeof(BMP_Header);
			header.info.img_header_size = sizeof(BMP_InfoHeader);
			header.info.width = desc.dwWidth;
			header.info.height = desc.dwHeight;
			header.info.planes = 1;
			header.info.bits_per_pixel = 24;
			header.info.compression = 0;
			header.info.comp_img_size = 0;
			header.info.horz_res = 1;
			header.info.vert_res = 1;
			header.info.colours = 0;
			header.info.important_colours = 0;

			if (result) {
				File_Write(&header, sizeof(BMP_Header), 1, f);
				File_Write(buffer, size, 1, f);
			}
			std::free(buffer);
		}
		File_Close(f);
	}
	return result;
}

// <LegoRR.exe @0047cc20>
void __cdecl Gods98::DirectDraw_ReturnFrontBuffer(void)
{
	log_firstcall();

	if (directDrawGlobs.fullScreen) {

		directDrawGlobs.bSurf->Blt(nullptr, directDrawGlobs.fSurf, nullptr, DDBLT_WAIT, nullptr);

	}
}

// <LegoRR.exe @0047cc50>

void __cdecl Gods98::DirectDraw_BlitBuffers(void)
{
	POINT ptClient;
	RECT dstRect;
	RECT srcRect;

	dstRect.right = directDrawGlobs.width;
	ptClient.y = 0;
	ptClient.x = 0;
	dstRect.left = 0;
	dstRect.top = 0;
	dstRect.bottom = directDrawGlobs.height;
	::ClientToScreen(directDrawGlobs.hWnd, &ptClient);
	::OffsetRect(&dstRect, ptClient.x, ptClient.y);
	srcRect.left = 0;
	srcRect.top = 0;
	srcRect.right = directDrawGlobs.width;
	srcRect.bottom = directDrawGlobs.height;
	((HRESULT (__stdcall*)(IDirectDrawSurface4*, RECT*, IDirectDrawSurface4*, RECT*, DWORD, void*))(*(void***)directDrawGlobs.fSurf)[5])(directDrawGlobs.fSurf, &dstRect, directDrawGlobs.bSurf, &srcRect, 0x1000000, nullptr);
}

// <LegoRR.exe @0047ccf0>
void __cdecl Gods98::DirectDraw_Shutdown(void)
{

	if (directDrawGlobs.fSurf) directDrawGlobs.fSurf->Release();
	if (directDrawGlobs.lpFrontClipper) directDrawGlobs.lpFrontClipper->Release();
	if (directDrawGlobs.lpBackClipper) directDrawGlobs.lpBackClipper->Release();
	if (directDrawGlobs.lpDirectDraw) {
		if (directDrawGlobs.fullScreen) directDrawGlobs.lpDirectDraw->RestoreDisplayMode();
		if (directDrawGlobs.lpDirectDraw) directDrawGlobs.lpDirectDraw->Release();
	}
}

// Adjust the texture usage for cards that don't like 8 bit textures...
// <LegoRR.exe @0047cd50>

void __cdecl Gods98::DirectDraw_AdjustTextureUsage(IN OUT uint32* textureUsage)
{
	// Adjust the texture usage for cards that don't like 8 bit textures...

	DDPIXELFORMAT pixelFormat;

	std::memset(&pixelFormat, 0, sizeof(pixelFormat));
	pixelFormat.dwSize = sizeof(DDPIXELFORMAT);

	if (((HRESULT (__stdcall*)(IDirect3DRMDevice3*, DWORD, DWORD, DDPIXELFORMAT*))(*(void***)lpDevice())[39])(lpDevice(), DDBD_8, D3DRMFPTF_PALETTIZED, &pixelFormat) != D3DRM_OK) {

		std::memset(&pixelFormat, 0, sizeof(pixelFormat));
		pixelFormat.dwSize = sizeof(DDPIXELFORMAT);

		if (((HRESULT (__stdcall*)(IDirect3DRMDevice3*, DWORD, DWORD, DDPIXELFORMAT*))(*(void***)lpDevice())[39])(lpDevice(), DDBD_16, 0, &pixelFormat) == D3DRM_OK) {
			// multiply by BYTES-per-pixel
			*textureUsage *= (pixelFormat.dwRGBBitCount / 8);
		}
	}
}

// <LegoRR.exe @0047cdd0>

bool32 __cdecl Gods98::DirectDraw_GetAvailTextureMem(OUT uint32* total, OUT uint32* avail)
{
	DDSCAPS2 ddsc;

	std::memset(&ddsc, 0, sizeof(ddsc));
	ddsc.dwCaps = DDSCAPS_TEXTURE;

	*total = 0;
	*avail = 0;

	return (directDrawGlobs.lpDirectDraw->GetAvailableVidMem(&ddsc, (LPDWORD)total, (LPDWORD)avail) == DD_OK);
}

// <LegoRR.exe @0047ce20>

void __cdecl Gods98::DirectDraw_Clear(OPTIONAL const Area2F* window, ColourBGRAPacked bgrColour)
{
	typedef HRESULT (__stdcall* BltFn)(IDirectDrawSurface4*, RECT*, IDirectDrawSurface4*, RECT*, DWORD, DDBLTFX*);
	DDBLTFX bltFX;
	RECT rect;

	std::memset(&bltFX, 0, sizeof(DDBLTFX));
	bltFX.dwSize = sizeof(DDBLTFX);
	bltFX.dwFillColor = DirectDraw_GetColour(DirectDraw_bSurf(), bgrColour);

	if (window) {
		rect.left = (sint32)window->x;
		rect.top = (sint32)window->y;
		rect.right = (sint32)(window->width + window->x);
		rect.bottom = (sint32)(window->height + window->y);
		((BltFn)(*(void***)DirectDraw_bSurf())[5])(DirectDraw_bSurf(), &rect, nullptr, nullptr, DDBLT_COLORFILL|DDBLT_WAIT, &bltFX);
	}
	else {
		((BltFn)(*(void***)DirectDraw_bSurf())[5])(DirectDraw_bSurf(), nullptr, nullptr, nullptr, DDBLT_COLORFILL|DDBLT_WAIT, &bltFX);
	}
}

// <LegoRR.exe @0047cee0>
bool32 __cdecl Gods98::DirectDraw_CreateClipper(bool32 fullscreen, uint32 width, uint32 height)
{
	if (directDrawGlobs.lpDirectDraw->CreateClipper(0, &directDrawGlobs.lpBackClipper, nullptr) == DD_OK){

		HRGN handle = ::CreateRectRgn(0, 0, width, height);
		uint32 size = ::GetRegionData(handle, 0, nullptr);
		RGNDATA* region = (RGNDATA*)Mem_Alloc(size);
		::GetRegionData(handle, size, region);

		if (directDrawGlobs.lpBackClipper->SetClipList(region, 0) == DD_OK){
			
			Mem_Free(region);

			if (directDrawGlobs.bSurf->SetClipper(directDrawGlobs.lpBackClipper) == DD_OK){
				if (!fullscreen) {
					// Create the window clipper
					if (directDrawGlobs.lpDirectDraw->CreateClipper(0, &directDrawGlobs.lpFrontClipper, nullptr) == DD_OK){
						// Associate the clipper with the window (obtain window sizes).
						if (directDrawGlobs.lpFrontClipper->SetHWnd(0, directDrawGlobs.hWnd) == DD_OK){
							if (directDrawGlobs.fSurf->SetClipper(directDrawGlobs.lpFrontClipper) == DD_OK){
								
								return true;
								
							} else Error_Warn(true, "Cannot attach clipper to front buffer");
						} else Error_Warn(true, "Cannot initialise clipper from hWnd");
					} else Error_Warn(true, "Cannot create front clipper");
				} else {
					// Fullscreen, we can skip the rest above
					return true;
				}
				
			} else Error_Warn(true, "Cannot attach clipper to back buffer");
			directDrawGlobs.lpBackClipper->Release();
			directDrawGlobs.lpBackClipper = nullptr;
		} else Error_Warn(true, "Cannot set clip list");
		Mem_Free(region);

	}

	return false;
}

// <LegoRR.exe @0047d000>

void __cdecl Gods98::DirectDraw_Blt8ToSurface(IDirectDrawSurface4* target, IDirectDrawSurface4* source, const BMP_PaletteEntry* palette)
{
	// Original Gods98 8-bit to 16-bit blit (stock 0x0047d000), reconstructed from the disassembly.
	// COM calls go through the vtable slots (C lpVtbl calls in the original).
	#define DD_VT(p) (*(void***)(p))
	DDSURFACEDESC2 descSource, descTarget;
	uint32 rBitCount, gBitCount, bBitCount;
	uint32 x, y, fourPixels, val;
	sint32 i;
	sint32 shift;
	uint32 j;
	uint8 index, r, g, b;
	uint32 rShift, gShift, bShift;

	std::memset(&descTarget, 0, sizeof(DDSURFACEDESC2));
	std::memset(&descSource, 0, sizeof(DDSURFACEDESC2));
	descTarget.dwSize = sizeof(DDSURFACEDESC2);
	descSource.dwSize = sizeof(DDSURFACEDESC2);

	if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, RECT*, DDSURFACEDESC2*, DWORD, HANDLE))DD_VT(source)[25])(source, nullptr, &descSource, DDLOCK_WAIT, nullptr) == DD_OK) {
		if (descSource.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, RECT*, DDSURFACEDESC2*, DWORD, HANDLE))DD_VT(target)[25])(target, nullptr, &descTarget, DDLOCK_WAIT, nullptr) == DD_OK) {
				if (descTarget.ddpfPixelFormat.dwRGBBitCount == 16 && descTarget.dwWidth == descSource.dwWidth && descTarget.dwHeight == descSource.dwHeight) {

					for (i = 0, rBitCount = 0; i < 32; i++) if ((descTarget.ddpfPixelFormat.dwRBitMask >> i) & 1) rBitCount++;
					for (i = 0, gBitCount = 0; i < 32; i++) if ((descTarget.ddpfPixelFormat.dwGBitMask >> i) & 1) gBitCount++;
					for (i = 0, bBitCount = 0; i < 32; i++) if ((descTarget.ddpfPixelFormat.dwBBitMask >> i) & 1) bBitCount++;

					for (y = 0; y < descSource.dwHeight; y++) {
						for (x = 0; x < descSource.dwWidth; x += 4) {
							rShift = 8 - rBitCount;
							gShift = 8 - gBitCount;
							bShift = 8 - bBitCount;
							fourPixels = *(uint32*)((uint8*)descSource.lpSurface + (y * descSource.lPitch) + x);
							for (shift = 24, j = 3; shift >= 0; j--, shift -= 8) { // shift stepped last: its sub sets the flags for the >= 0 test (jns)
								index = (uint8)(fourPixels >> shift);
								r = palette[index].r >> rShift;
								g = palette[index].g >> gShift;
								b = palette[index].b >> bShift;
								if (j & 1) {
									val = ((r << (gBitCount + bBitCount)) | (g << bBitCount) | b) << 16;
								}
								else {
									val |= (r << (gBitCount + bBitCount)) | (g << bBitCount) | b;
									*(uint32*)((uint8*)descTarget.lpSurface + (y * descTarget.lPitch) + ((x + ((j >> 1) & 1) * 2) * 2)) = val;
								}
							}
						}
					}
				}
				((HRESULT (__stdcall*)(IDirectDrawSurface4*, RECT*))DD_VT(target)[32])(target, nullptr);
			}
		}
		((HRESULT (__stdcall*)(IDirectDrawSurface4*, RECT*))DD_VT(source)[32])(source, nullptr);
	}
	#undef DD_VT
}

// <LegoRR.exe @0047d2d0>

uint32 __cdecl Gods98::DirectDraw_GetColour(IDirectDrawSurface4* surf, ColourBGRAPacked bgrColour)
{
	uint32 r = (bgrColour.bgraColour & 0xff0000) >> 16;
	uint32 g = (bgrColour.bgraColour & 0x00ff00) >> 8;
	uint32 b = (bgrColour.bgraColour & 0x0000ff);
	DDPIXELFORMAT pf;
	IDirectDrawPalette* pal;
	PALETTEENTRY entries[256];
	uint32 i;

	std::memset(&pf, 0, sizeof(DDPIXELFORMAT));
	pf.dwSize = sizeof(DDPIXELFORMAT);

	((HRESULT (__stdcall*)(IDirectDrawSurface4*, DDPIXELFORMAT*))(*(void***)surf)[21])(surf, &pf);

	if (pf.dwFlags & DDPF_RGB) {
		uint32 rBitCount = DirectDraw_CountMaskBits(pf.dwRBitMask);
		uint32 gBitCount = DirectDraw_CountMaskBits(pf.dwGBitMask);
		uint32 bBitCount = DirectDraw_CountMaskBits(pf.dwBBitMask);

		return ((r >> (8 - rBitCount)) << (gBitCount + bBitCount)) |
			   ((g >> (8 - gBitCount)) << bBitCount) |
			   (b >> (8 - bBitCount));
	}
	else {
		((HRESULT (__stdcall*)(IDirectDrawSurface4*, IDirectDrawPalette**))(*(void***)surf)[20])(surf, &pal);
		((HRESULT (__stdcall*)(IDirectDrawPalette*, DWORD, DWORD, DWORD, PALETTEENTRY*))(*(void***)pal)[4])(pal, 0, 0, 256, entries);
		for (i = 0; i < 256; i++) {
			if (entries[i].peRed == r && entries[i].peGreen == g && entries[i].peBlue == b) return i;
		}
	}
	return 0;
}

// <LegoRR.exe @0047d3f0>

uint32 __cdecl Gods98::DirectDraw_CountMaskBits(uint32 mask)
{

	uint32 count = 0;
	while (mask != 0) {
		mask = mask & (mask - 1);
		count++;
	}
	return count;

}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @0076acc8>
__declspec(selectany) char unused_0076acc8[24] = { 0 };
}
