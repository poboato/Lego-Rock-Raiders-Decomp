// Images.cpp : 
//

#include "../platform/ddraw.h"
#include "../platform/d3drm.h"

#include "Errors.h"
#include "Files.h"
#include "Memory.h"
#include "Dxbug.h"
#include "Main.h"
#include "Bmp.h"
#include "DirectDraw.h"
#include "Draw.h"

#include "Images.h"
VC5_SYMPAD_Y(3, 8999);
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(4, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00533908>
__declspec(selectany) Image_Globs imageGlobs = { 0 };
}

Gods98::Image_ListSet Gods98::imageListSet = Gods98::Image_ListSet(Gods98::imageGlobs);


static bool _renderEnabled = true;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0047d410>

void __cdecl Gods98::Image_Initialise(void)
{

	int clearCount;
	Image** listSlot;

	listSlot = imageGlobs.listSet;
	for (clearCount = 0x20; clearCount != 0; clearCount = clearCount - 1) {
		*listSlot = nullptr;
		listSlot = listSlot + 1;
	}

	imageGlobs.flags = Image_GlobFlags::IMAGE_GLOB_FLAG_INITIALISED;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Image_Shutdown(void)
{
	log_firstcall();

	Image_RemoveAll();

	for (uint32 loop = 0; loop < IMAGE_MAXLISTS; loop++) {
		if (imageGlobs.listSet[loop]) Gods98::Mem_Free(imageGlobs.listSet[loop]);
	}
	imageGlobs.freeList = nullptr;

	imageGlobs.flags = Image_GlobFlags::IMAGE_GLOB_FLAG_NONE;
}

// <LegoRR.exe @0047d470>

void __cdecl Gods98::Image_Remove(Image* dead)
{
	IDirectDrawSurface4* surface = dead->surface;
	IUnknown** vtbl = (IUnknown**)surface;
	IUnknown** methodPtr = (IUnknown**)*vtbl;
	((long(__stdcall*)(IUnknown*))methodPtr[2])(surface);

	dead->nextFree = imageGlobs.freeList;
	imageGlobs.freeList = dead;
}

// <LegoRR.exe @0047d490>

bool32 __cdecl Gods98::Image_CopyToDataToSurface(IDirectDrawSurface4* surface, const BMP_Image* image)
{
	DDSURFACEDESC2 desc = { 0 };
	desc.dwSize = sizeof(desc);

	if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)surface)[25])(surface, nullptr, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, nullptr) == DD_OK) {
		sint32 depth = (sint32)image->depth;
		if (depth >= 8) {
			if (depth == 8) {
				Image_8BitSourceCopy(&desc, image);
			} else if (depth != 16 && depth == 24) {
				Image_24BitSourceCopy(&desc, image);
			}
		}
		((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT))(*(void***)surface)[32])(surface, nullptr);
		return true;
	}
	return false;
}

// <LegoRR.exe @0047d520>

/// Original: palette-expands 8-bit images onto 16-bit surfaces only (other depths are rejected).
bool32 __cdecl Gods98::Image_8BitSourceCopy(const DDSURFACEDESC2* desc, const BMP_Image* image)
{
	if (desc->ddpfPixelFormat.dwRGBBitCount == 8) return false;
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 16) {
		uint16* dst = (uint16*)desc->lpSurface;
		uint32 srcPitch = image->bytes_per_line;
		const BMP_PaletteEntry* pal = image->palette;
		const uint8* src = (const uint8*)image->buffer1;
		uint32 dstPitch = (uint32)desc->lPitch >> 1;
		uint32 rMask = desc->ddpfPixelFormat.dwRBitMask;
		uint32 gMask = desc->ddpfPixelFormat.dwGBitMask;
		uint32 bMask = desc->ddpfPixelFormat.dwBBitMask;
		// Shifts declared before bit counts (calls stay r, g, b): with the r, g, b byte locals below this
		// sets VC5's stack slots, the order of the three palette loads and the OR-term order (b, r, g).
		uint32 rShift, gShift, bShift, rBits, gBits, bBits;
		rBits = Image_CountMaskBits(rMask);
		gBits = Image_CountMaskBits(gMask);
		bBits = Image_CountMaskBits(bMask);
		rShift = Image_CountMaskBitShift(rMask);
		gShift = Image_CountMaskBitShift(gMask);
		bShift = Image_CountMaskBitShift(bMask);
		for (sint32 y = 0; y < (sint32)image->height; y++) {
			for (sint32 x = 0; x < (sint32)image->width; x++) {
				// Stock re-reads *src for each component (no index local) and keeps pal on the stack.
				uint8 r = pal[*src].r;
				uint8 g = pal[*src].g;
				uint8 b = pal[*src++].b;
				*dst++ = (uint16)(((uint16)(uint8)(b >> (8 - bBits)) << bShift) |
					((uint16)(uint8)(r >> (8 - rBits)) << rShift) |
					((uint16)(uint8)(g >> (8 - gBits)) << gShift));
			}
			src += srcPitch - image->width;
			dst += dstPitch - image->width;
		}
		Image_FlipSurface(desc);
		// Falls through to the final `return true`, as in Image_24BitSourceCopy.
	}
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 24) return false;
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 32) return false;
	return true;
}
// 124 pad symbols (120 + 4): VC5 orders the three colour terms of Image_24BitSourceCopy's inner loop, the
// hoisted `8 - bits` values and the bit-count stack slots by the XOR of the front-end symbol numbers of the
// locals in each term. With 124 pads its six count/shift locals take the numbers where the declaration order
// used below gives the disc executable's order for all three.
VC5_SYMPAD_Y(124, 900160);


// <LegoRR.exe @0047d700>
uint32 __cdecl Gods98::Image_CountMaskBits(uint32 mask)
{

	uint32 count = 0;
	uint32 i = 0;
	do {
		if ((mask & (1 << i)) != 0) {
			count++;
		}
		i++;
	} while (i < 32);
	return count;

}

// <LegoRR.exe @0047d720>

uint32 __cdecl Gods98::Image_CountMaskBitShift(uint32 mask)
{
	for (uint32 k = 0; k < (sizeof(mask) * 8); k++) {
		if (mask & (1 << k)) return k;
	}
	return 0xffffffffU;
}

// <LegoRR.exe @0047d740>

void __cdecl Gods98::Image_FlipSurface(const DDSURFACEDESC2* desc)
{
	uint8* a = (uint8*)desc->lpSurface;
	sint32 half = (sint32)desc->lPitch / 2;
	uint32 size = half * 2;
	uint8* b = a + (desc->dwHeight - 1) * half * 2;
	uint8* buffer = (uint8*)Mem_Alloc(size);
	uint32 i;
	for (i = 0; i < (desc->dwHeight >> 1); i++) {
		memcpy(buffer, a, size);
		memcpy(a, b, size);
		memcpy(b, buffer, size);
		a += size;
		b -= half * 2;
	}
	Mem_Free(buffer);
}

// <LegoRR.exe @0047d800>

/// Original: converts 24-bit BGR images onto 16-bit surfaces only (other depths are rejected).
bool32 __cdecl Gods98::Image_24BitSourceCopy(const DDSURFACEDESC2* desc, const BMP_Image* image)
{
	if (desc->ddpfPixelFormat.dwRGBBitCount == 8) return false;
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 16) {
		uint16* dst = (uint16*)desc->lpSurface;
		uint32 srcPitch = image->bytes_per_line;
		const uint8* src = (const uint8*)image->buffer1;
		uint32 dstPitch = (uint32)desc->lPitch >> 1;
		uint32 rMask = desc->ddpfPixelFormat.dwRBitMask;
		uint32 gMask = desc->ddpfPixelFormat.dwGBitMask;
		uint32 bMask = desc->ddpfPixelFormat.dwBBitMask;
		// Counts declared r, g, b and shifts g, b, r (calls stay r, g, b): with the pads above this gives
		// VC5's stack slots, hoist order and inner-loop term order (48 of the 720 orders do).
		uint32 rBits, gBits, bBits, gShift, bShift, rShift;
		rBits = Image_CountMaskBits(rMask);
		gBits = Image_CountMaskBits(gMask);
		bBits = Image_CountMaskBits(bMask);
		rShift = Image_CountMaskBitShift(rMask);
		gShift = Image_CountMaskBitShift(gMask);
		bShift = Image_CountMaskBitShift(bMask);
		for (sint32 y = 0; y < (sint32)image->height; y++) {
			for (sint32 x = 0; x < (sint32)image->width; x++) {
				// Stock reads the three bytes with post-increments (b, g, r).
				uint8 b = *src++;
				uint8 g = *src++;
				uint8 r = *src++;
				*dst++ = (uint16)(((uint16)(uint8)(g >> (8 - gBits)) << gShift) |
					((uint16)(uint8)(b >> (8 - bBits)) << bShift) |
					((uint16)(uint8)(r >> (8 - rBits)) << rShift));
			}
			src += srcPitch - (image->width * 3);
			dst += dstPitch - image->width;
		}
		Image_FlipSurface(desc);
		// Falls through to the final `return true` (stock keeps the 24/32-bit returns as separate blocks).
	}
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 24) return false;
	else if (desc->ddpfPixelFormat.dwRGBBitCount == 32) return false;
	return true;
}
// The locals and pads added above shift VC5's symbol counter; 16 here brings the pads around
// Image_24BitSourceCopy to 140 (124 + 16 = 76 + one cycle of 64), which keeps Image_DisplayScaled and
// Image_DDColorMatch on their matching phase.
VC5_SYMPAD_Y(16, 335);

// <LegoRR.exe @0047d9d0>

Gods98::Image* __cdecl Gods98::Image_LoadBMPScaled(const char* fileName, uint32 width, uint32 height)
{
	BMP_Image image = { 0 };
	DDSURFACEDESC2 ddsd = { 0 };
	uint32 size = 0;
	IDirectDrawSurface4* surface = nullptr;
	ColourRGBAPacked penZero, pen255;
	void* buffer;
	char path[1024];
	Image* newImage;

	penZero = pen255 = Image_RGB2CR(0, 0, 0);

	if (buffer = File_LoadBinary(fileName, &size)) {
		BMP_Parse(buffer, size, &image);
		if (!image.rgb) penZero = Image_RGB2CR(image.palette[0].r, image.palette[0].g, image.palette[0].b);
		if (!image.rgb) pen255 = Image_RGB2CR(image.palette[255].r, image.palette[255].g, image.palette[255].b);

		std::sprintf(path, "Data\\%s", fileName);

		std::memset(&ddsd, 0, sizeof(ddsd));
		ddsd.dwWidth = image.width;
		ddsd.dwHeight = image.height;
		ddsd.dwSize = sizeof(ddsd);
		ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
		ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;

		if (((HRESULT (__stdcall*)(IDirectDraw4*, LPDDSURFACEDESC2, LPDIRECTDRAWSURFACE4*, IUnknown*))(*(void***)DirectDraw())[6])(DirectDraw(), &ddsd, &surface, nullptr) == DD_OK) {
			if (Image_CopyToDataToSurface(surface, &image)) {
				if (newImage = Image_Create(surface, image.width, image.height, penZero, pen255)) {
					BMP_Cleanup(&image);
					Mem_Free(buffer);
					return newImage;
				}
			}
		}

		if (surface) ((ULONG (__stdcall*)(IDirectDrawSurface4*))(*(void***)surface)[2])(surface);
		BMP_Cleanup(&image);
		Mem_Free(buffer);
	}
	return nullptr;
}

// <LegoRR.exe @0047db90>

ColourRGBAPacked __cdecl Gods98::Image_RGB2CR(uint8 red, uint8 green, uint8 blue)
{
	ColourRGBAPacked c;
	c.r = red;
	c.g = green;
	c.b = blue;
	c.a = 0;
	return c;
}

// <LegoRR.exe @0047dbc0>
void __cdecl Gods98::Image_SetPenZeroTrans(Image* image)
{

	DDCOLORKEY colorKey;
	colorKey.dwColorSpaceLowValue = image->penZero;
	colorKey.dwColorSpaceHighValue = colorKey.dwColorSpaceLowValue;
	image->surface->SetColorKey(DDCKEY_SRCBLT, &colorKey);
	image->flags = (ImageFlags)(image->flags | 0x2);

}

// <LegoRR.exe @0047dbf0>
void __cdecl Gods98::Image_SetupTrans(Image* image, real32 lowr, real32 lowg, real32 lowb, real32 highr, real32 highg, real32 highb)
{

	DDCOLORKEY colorKey;
	ColourRGBAPacked rgbLow = Image_RGB2CR((uint8)(lowr * 255.0f), (uint8)(lowg * 255.0f), (uint8)(lowb * 255.0f));
	ColourRGBAPacked rgbHigh = Image_RGB2CR((uint8)(highr * 255.0f), (uint8)(highg * 255.0f), (uint8)(highb * 255.0f));
	colorKey.dwColorSpaceLowValue = Image_DDColorMatch(image->surface, rgbLow);
	colorKey.dwColorSpaceHighValue = Image_DDColorMatch(image->surface, rgbHigh);
	image->surface->SetColorKey(DDCKEY_SRCBLT, &colorKey);
	image->flags = (ImageFlags)(image->flags | 0x2);

}

// <LegoRR.exe @0047dcb0>

void __cdecl Gods98::Image_DisplayScaled(Image* image, OPTIONAL const Area2F* src,
										 OPTIONAL const Point2F* destPos, OPTIONAL const Point2F* destSize)
{
	RECT srcRect;
	RECT destRect;
	real32 h;

	if (src != NULL) {
		srcRect.left = (sint32)std::floor(src->x);
		srcRect.top = (sint32)std::floor(src->y);
		srcRect.right = (sint32)std::floor(src->width + src->x);
		srcRect.bottom = (sint32)std::floor(src->height + src->y);
	}
	if (destPos != NULL) {
		destRect.left = (sint32)std::floor(destPos->x);
		destRect.top = (sint32)std::floor(destPos->y);
		if (destSize != NULL) {
			destRect.right = (sint32)std::floor(destPos->x + destSize->x);
			h = destSize->y;
		}
		else if (src != NULL) {
			destRect.right = (sint32)std::floor(src->width + destPos->x);
			h = src->height;
		}
		else {
			destRect.right = (sint32)std::floor((real32)image->width + destPos->x);
			h = (real32)image->height;
		}
		destRect.bottom = (sint32)std::floor(h + destPos->y);
	}

	typedef HRESULT (__stdcall* BltFn)(IDirectDrawSurface4*, LPRECT, LPDIRECTDRAWSURFACE4, LPRECT, DWORD, LPDDBLTFX);
	if (image->flags & ImageFlags::IMAGE_FLAG_TRANS) ((BltFn)(*(void***)DirectDraw_bSurf())[5])(DirectDraw_bSurf(), destPos ? &destRect : NULL, image->surface, src ? &srcRect : NULL, DDBLT_WAIT|DDBLT_KEYSRC, NULL);
	else ((BltFn)(*(void***)DirectDraw_bSurf())[5])(DirectDraw_bSurf(), destPos ? &destRect : NULL, image->surface, src ? &srcRect : NULL, DDBLT_WAIT, NULL);
}

// <LegoRR.exe @0047de60>

void* __cdecl Gods98::Image_LockSurface(Image* image, OUT uint32* pitch, OUT uint32* bpp)
{
	DDSURFACEDESC2 desc;
	std::memset(&desc, 0, sizeof(DDSURFACEDESC2));
	desc.dwSize = sizeof(DDSURFACEDESC2);

	if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)image->surface)[25])(image->surface, nullptr, &desc, DDLOCK_WAIT, nullptr) == DD_OK) {
		*pitch = desc.lPitch;
		*bpp = desc.ddpfPixelFormat.dwRGBBitCount;
		return desc.lpSurface;
	}

	return nullptr;
}

// <LegoRR.exe @0047ded0>
void __cdecl Gods98::Image_UnlockSurface(Image* image)
{

	image->surface->Unlock(nullptr);
}

// <LegoRR.exe @0047def0>

uint32 __cdecl Gods98::Image_GetPen255BigEndian(Image* image)
{
	log_firstcall();

	uint32 pen = 0;
	DDPIXELFORMAT pf;
	std::memset(&pf, 0, sizeof(DDPIXELFORMAT));
	pf.dwSize = sizeof(DDPIXELFORMAT);

	// The original calls through the COM vtable explicitly (C-style lpVtbl call).
	typedef HRESULT (__stdcall *GetPixelFormatFn)(IDirectDrawSurface4*, DDPIXELFORMAT*);
	HRESULT hr = ((GetPixelFormatFn)(*(void***)image->surface)[21])(image->surface, &pf);
	if (hr == DD_OK) {
		uint8* s = (uint8*)&pen;
		const uint8* t = (uint8*)&image->pen255;
		s[0] = t[3];
		s[1] = t[2];
		s[2] = t[1];
		s[3] = t[0];
		return pen;
	}

	return hr;
}

// <LegoRR.exe @0047df50>

uint32 __cdecl Gods98::Image_GetPixelMaskBigEndian(Image* image)
{
	log_firstcall();

	DDPIXELFORMAT pf;
	std::memset(&pf, 0, sizeof(DDPIXELFORMAT));
	pf.dwSize = sizeof(DDPIXELFORMAT);

	// The original calls through the COM vtable explicitly (C-style lpVtbl call), which VC5 schedules differently.
	typedef HRESULT (__stdcall *GetPixelFormatFn)(IDirectDrawSurface4*, DDPIXELFORMAT*);
	if (((GetPixelFormatFn)(*(void***)image->surface)[21])(image->surface, &pf) == DD_OK) {
		return 0xffffffff << (32 - pf.dwRGBBitCount);
	}
	return 0;
}

// <LegoRR.exe @0047dfa0>

bool32 __cdecl Gods98::Image_GetPixel(Image* image, uint32 x, uint32 y, OUT uint32* colour)
{
	DDSURFACEDESC2 desc;
	std::memset(&desc, 0, sizeof(DDSURFACEDESC2));
	desc.dwSize = sizeof(DDSURFACEDESC2);

	if (x < image->width && y < image->height) {
		if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)image->surface)[25])(image->surface, nullptr, &desc, DDLOCK_WAIT|DDLOCK_READONLY, nullptr) == DD_OK) {
			uint32 bpp = desc.ddpfPixelFormat.dwRGBBitCount;

			*colour = *(uint32*)((uint8*)desc.lpSurface + (y * desc.lPitch) + (x * (bpp / 8))) >> (32 - bpp);

			((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT))(*(void***)image->surface)[32])(image->surface, nullptr);
			return true;
		}
	}

	return false;
}

// <LegoRR.exe @0047e050>

Gods98::Image* __cdecl Gods98::Image_Create(IDirectDrawSurface4* surface, uint32 width, uint32 height,
											ColourRGBAPacked penZero, ColourRGBAPacked pen255)
{
	if (imageGlobs.freeList == nullptr)
		Image_AddList();

	Image* newImage = imageGlobs.freeList;
	imageGlobs.freeList = newImage->nextFree;
	newImage->nextFree = newImage;

	newImage->flags = ImageFlags::IMAGE_FLAG_NONE;
	newImage->width = width;
	newImage->height = height;
	newImage->surface = surface;
	newImage->penZeroRGB = penZero;
	newImage->penZero = Image_DDColorMatch(surface, penZero);
	newImage->pen255 = Image_DDColorMatch(surface, pen255);

	return newImage;
}

// <LegoRR.exe @0047e0c0>

void __cdecl Gods98::Image_AddList(void)
{
	Image* list;
	uint32 loop, count;

	count = 0x00000001 << imageGlobs.listCount;

	if ((list = imageGlobs.listSet[imageGlobs.listCount] = (Image*)Mem_Alloc(sizeof(Image) * count)) != nullptr) {

		imageGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = imageGlobs.freeList;
		imageGlobs.freeList = list;
	}
}

// <LegoRR.exe @0047e130>

void __cdecl Gods98::Image_RemoveAll(void)
{
	uint32 list, count, loop;
	Image* item;

	for (list = 0; list < imageGlobs.listCount; list++) {
		if (imageGlobs.listSet[list]) {
			count = 0x00000001 << list;
			for (loop = 0; loop < count; loop++) {
				if (item = &imageGlobs.listSet[list][loop]) {
					if (item->nextFree == item) {
						Image_Remove(item);
					}
				}
			}
		}
	}
}

// (The 2-symbol pad that used to sit here is no longer needed: the pads after the vanilla
// Image_8BitSourceCopy body leave Image_DDColorMatch on its matching symbol window.)
// <LegoRR.exe @0047e190>

uint32 __cdecl Gods98::Image_DDColorMatch(IDirectDrawSurface4* surface, ColourRGBAPacked cr)
{
	uint32 gBitCount, rBitCount, bBitCount, gBitShift, rBitShift, bBitShift;
	uint32 rMask, gMask, bMask;
	uint8 r, g, b;
	DDSURFACEDESC2 ddsd = { 0 };
	uint32 dw = 0;

	ddsd.dwSize = sizeof(ddsd);

	Image_CR2RGB(cr, &r, &g, &b);

	if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)surface)[25])(surface, nullptr, &ddsd, DDLOCK_WAIT, nullptr) == DD_OK) {
		rMask = ddsd.ddpfPixelFormat.dwRBitMask;
		gMask = ddsd.ddpfPixelFormat.dwGBitMask;
		bMask = ddsd.ddpfPixelFormat.dwBBitMask;
		rBitCount = Image_CountMaskBits(rMask);
		gBitCount = Image_CountMaskBits(gMask);
		bBitCount = Image_CountMaskBits(bMask);
		rBitShift = Image_CountMaskBitShift(rMask);
		gBitShift = Image_CountMaskBitShift(gMask);
		bBitShift = Image_CountMaskBitShift(bMask);

		dw = ((r >> (8 - rBitCount)) << rBitShift) | ((g >> (8 - gBitCount)) << gBitShift) | ((b >> (8 - bBitCount)) << bBitShift);

		if (ddsd.ddpfPixelFormat.dwRGBBitCount < 32) dw &= (1 << ddsd.ddpfPixelFormat.dwRGBBitCount) - 1;

		((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT))(*(void***)surface)[32])(surface, nullptr);
	}

	return dw;
}

// <LegoRR.exe @0047e2d0>

void __cdecl Gods98::Image_CR2RGB(ColourRGBAPacked cr, OPTIONAL OUT uint8* r, OPTIONAL OUT uint8* g, OPTIONAL OUT uint8* b)
{
	if (r) *r = cr.r;
	if (g) *g = cr.g;
	if (b) *b = cr.b;
}

// <LegoRR.exe @0047e300>

void __cdecl Gods98::Image_GetScreenshot(OUT Image* image, uint32 xsize, uint32 ysize)
{
	HRESULT hr;
	IDirectDrawSurface4* surf;
	RECT dest;
	DDSURFACEDESC2 desc;

	std::memset(&desc, 0, sizeof(DDSURFACEDESC2));
	desc.dwSize = sizeof(DDSURFACEDESC2);
	desc.dwWidth = xsize;
	desc.dwHeight = ysize;
	desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	desc.dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_CAPS;

	if ((hr = ((HRESULT (__stdcall*)(IDirectDraw4*, LPDDSURFACEDESC2, LPDIRECTDRAWSURFACE4*, IUnknown*))(*(void***)DirectDraw())[6])(DirectDraw(), &desc, &surf, nullptr)) != DD_OK) {
#line 1140 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Images.c"
		SET_DDERROR(hr);
		return;
	}

	dest.left = 0;
	dest.top = 0;
	dest.right = xsize;
	dest.bottom = ysize;
	((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDIRECTDRAWSURFACE4, LPRECT, DWORD, LPDDBLTFX))(*(void***)surf)[5])(surf, &dest, DirectDraw_bSurf(), nullptr, 0, nullptr);

	((void (__cdecl*)(Image*, IDirectDrawSurface4*, uint32, uint32, uint32, uint32))Image_InitFromSurface)(image, surf, xsize, ysize, 0, 0);
}
#line 1187 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Images.c"
// <LegoRR.exe @0047e3e0>
void __cdecl Gods98::Image_InitFromSurface(Image* newImage, IDirectDrawSurface4* surface,
								uint32 width, uint32 height, ColourRGBAPacked penZero, ColourRGBAPacked pen255)
{

	if (imageGlobs.freeList == nullptr) Image_AddList();

	newImage->width = width;
	newImage->nextFree = newImage;
	newImage->flags = ImageFlags::IMAGE_FLAG_NONE;
	newImage->height = height;
	newImage->surface = surface;
	newImage->penZeroRGB = penZero;
	newImage->penZero = Image_DDColorMatch(surface, penZero);
	newImage->pen255 = Image_DDColorMatch(surface, pen255);
#line 1217 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Images.c"
}

// <LegoRR.exe @0047e440>
bool32 __cdecl Gods98::Image_SaveBMP(Image* image, const char* fname)
{

	return DirectDraw_SaveBMP(image->surface, fname);
#line 1227 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Images.c"
}

// <missing>
/*void __cdecl Gods98::Image_GetPenZero(const Image* image, OPTIONAL OUT real32* r, OPTIONAL OUT real32* g, OPTIONAL OUT real32* b)
{
	log_firstcall();

	/// FIX GODS98: Include masking for red channel
	if (r) *r = (real32)((image->penZeroRGB >> 16) & 0xff) / 255.0f;
	if (g) *g = (real32)((image->penZeroRGB >>  8) & 0xff) / 255.0f;
	if (b) *b = (real32)((image->penZeroRGB)       & 0xff) / 255.0f;
}*/

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @004aaeb5>
__declspec(selectany) unsigned char unused_004aaeb5[27] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0xff };
}
