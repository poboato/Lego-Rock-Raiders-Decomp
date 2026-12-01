// Draw.cpp : 
//

#include "../platform/ddraw.h"
#include "../platform/d3drm.h"			// For Viewports.h

#include "Errors.h"
#include "Maths.h"
#include "Containers.h"
#include "Mesh.h"
#include "Viewports.h"
#include "Graphics.h"
#include "Main.h"
#include "DirectDraw.h"
#include "Images.h"

#include "Draw.h"
VC5_SYMPAD_Y(139, 900018);

// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(4, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @005407e8>
__declspec(selectany) Draw_Globs drawGlobs = { 0 };
}


static uint32 _drawAlphaBits  = 0;
static uint32 _drawAlphaMask  = 0;
static uint32 _drawRedShift   = 0;
static uint32 _drawGreenShift = 0;
static uint32 _drawBlueShift  = 0;
static uint32 _drawAlphaShift = 0;


static bool _drawBegin = false;

static Gods98::DrawEffect _drawEffect = Gods98::DrawEffect::None;


static bool _renderEnabled = true;

static bool _drawLocked = false;


static uint32 _drawWidth  = 0;

static uint32 _drawHeight = 0;


static uint32 _drawScale  = 1;


static Gods98::Image* _drawRenderTarget = nullptr;


static Point2F _drawTranslation = { 0.0f, 0.0f };


static Point2F _drawBackClipStart = { 0.0f, 0.0f };
static Point2F _drawBackClipEnd   = { 0.0f, 0.0f };

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define Draw_Pixel8Address(x, y)	static_cast<uint8*> (DirectDraw_PixelAddress(drawGlobs.buffer, drawGlobs.pitch,  8, x, y))
#define Draw_Pixel16Address(x, y)	static_cast<uint16*>(DirectDraw_PixelAddress(drawGlobs.buffer, drawGlobs.pitch, 16, x, y))
#define Draw_Pixel24Address(x, y)	static_cast<uint8*> (DirectDraw_PixelAddress(drawGlobs.buffer, drawGlobs.pitch, 24, x, y))
#define Draw_Pixel32Address(x, y)	static_cast<uint32*>(DirectDraw_PixelAddress(drawGlobs.buffer, drawGlobs.pitch, 32, x, y))


#define Draw_TryUnlockSurface(surf)		if (!_drawBegin) Draw_UnlockSurface(surf)

#define Draw_TryDrawPixel(x, y, value)	_Draw_DrawPixel(x, y, value)

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Draw_Initialise(OPTIONAL const Area2F* window)
{

	drawGlobs.flags |= Draw_GlobFlags::DRAW_GLOB_FLAG_INITIALISED;
	Draw_SetClipWindow(window);
}

// <LegoRR.exe @00485ea0>

void __cdecl Gods98::Draw_SetClipWindow(OPTIONAL const Area2F* window)
{

	IDirectDrawSurface4* surf = DirectDraw_bSurf();

	drawGlobs.clipStart.x = 0.0f;
	drawGlobs.clipStart.y = 0.0f;
	if (window) {
		if (window->x > 0.0f) drawGlobs.clipStart.x = window->x;
		if (window->y > 0.0f) drawGlobs.clipStart.y = window->y;
	}

	DDSURFACEDESC2 desc;
	memset(&desc, 0, sizeof(DDSURFACEDESC2));
	desc.dwSize = sizeof(DDSURFACEDESC2);

	if (((HRESULT (__stdcall*)(IDirectDrawSurface4*, DDSURFACEDESC2*))(*(void***)surf)[0x58 / 4])(surf, &desc) == DD_OK) {
		real32 endX = static_cast<real32>(desc.dwWidth);
		real32 endY = static_cast<real32>(desc.dwHeight);
		drawGlobs.clipEnd.x = endX;
		drawGlobs.clipEnd.y = endY;
		if (window) {
			real32 f = window->width + window->x;
			if (f < endX) drawGlobs.clipEnd.x = f;
			f = window->height + window->y;
			if (f < endY) drawGlobs.clipEnd.y = f;
		}
	}

}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Draw_GetClipWindow(OUT Area2F* window)
{

	window->x = drawGlobs.clipStart.x;
	window->y = drawGlobs.clipStart.y;
	window->width  = drawGlobs.clipEnd.x - drawGlobs.clipStart.x;
	window->height = drawGlobs.clipEnd.y - drawGlobs.clipStart.y;
}

// <LegoRR.exe @00485ff0>

void __cdecl Gods98::Draw_LineListEx(const Point2F* fromList, const Point2F* toList, uint32 count, real32 r, real32 g, real32 b, DrawEffect effect)
{
	IDirectDrawSurface4* surf = DirectDraw_bSurf();

	if (Draw_LockSurface(surf, effect)) {
		uint32 colour = Draw_GetColour(r, g, b);
		for (uint32 loop = 0; loop < count; loop++) {
			const Point2F* from = &fromList[loop];
			const Point2F* to = &toList[loop];
			Draw_LineActual((sint32)from->x, (sint32)from->y, (sint32)to->x, (sint32)to->y, colour);
		}
		Draw_UnlockSurface(surf);
	}
}

// <LegoRR.exe @00486090>
void __cdecl Gods98::Draw_RectListEx(const Area2F* rectList, uint32 count, real32 r, real32 g, real32 b, DrawEffect effect)
{
	log_firstcall();

	IDirectDrawSurface4* surf = DirectDraw_bSurf();

	if (Draw_LockSurface(surf, effect)) {

		const uint32 colour = Draw_GetColour(r, g, b);

		for (uint32 loop = 0; loop < count; loop++) {
			Area2F rect = rectList[loop];

			Point2F end = {
				rect.x + rect.width,
				rect.y + rect.height
			};

			if (rect.x < drawGlobs.clipStart.x) rect.x = drawGlobs.clipStart.x;
			if (rect.y < drawGlobs.clipStart.y) rect.y = drawGlobs.clipStart.y;
			if (end.x >= drawGlobs.clipEnd.x) end.x = (drawGlobs.clipEnd.x - 1);
			if (end.y >= drawGlobs.clipEnd.y) end.y = (drawGlobs.clipEnd.y - 1);

			const sint32 ex = static_cast<sint32>(end.x);
			const sint32 ey = static_cast<sint32>(end.y);
			for (sint32 y = static_cast<sint32>(rect.y); y < ey; y++) {
				for (sint32 x = static_cast<sint32>(rect.x); x < ex; x++) {

					drawGlobs.drawPixelFunc(x, y, colour);

				}
			}
		}

		Draw_UnlockSurface(surf);

	}
}

// <LegoRR.exe @00486210>

void __cdecl Gods98::Draw_RectList2Ex(const Draw_Rect* rectList, uint32 count, DrawEffect effect)
{
	IDirectDrawSurface4* surf = DirectDraw_bSurf();

	if (Draw_LockSurface(surf, effect)) {

		for (uint32 loop = 0; loop < count; loop++) {

			Area2F rect = rectList[loop].rect;

			const uint32 colour = Draw_GetColour(rectList[loop].r, rectList[loop].g, rectList[loop].b);

			Point2F end = {
				rect.x + rect.width,
				rect.y + rect.height
			};

			if (rect.x < drawGlobs.clipStart.x) rect.x = drawGlobs.clipStart.x;
			if (rect.y < drawGlobs.clipStart.y) rect.y = drawGlobs.clipStart.y;
			if (end.x >= drawGlobs.clipEnd.x) end.x = (drawGlobs.clipEnd.x - 1);
			if (end.y >= drawGlobs.clipEnd.y) end.y = (drawGlobs.clipEnd.y - 1);

			const sint32 ex = static_cast<sint32>(end.x);
			const sint32 ey = static_cast<sint32>(end.y);
			for (sint32 y = static_cast<sint32>(rect.y); y < ey; y++) {
				for (sint32 x = static_cast<sint32>(rect.x); x < ex; x++) {
					drawGlobs.drawPixelFunc(x, y, colour);
				}
			}
		}
		Draw_UnlockSurface(surf);
	}
}

// <LegoRR.exe @00486390>

void __cdecl Gods98::Draw_DotCircle(const Point2F* pos, uint32 radius, uint32 dots, real32 r, real32 g, real32 b, DrawEffect effect)
{
	IDirectDrawSurface4* surf = directDrawGlobs.bSurf;

	const real32 step = (real32)(2.0f * M_PI) / (real32)dots;

	if (Draw_LockSurface(surf, effect)) {

		const uint32 colour = Draw_GetColour(r, g, b);

		for (uint32 loop = 0; loop < dots; loop++) {
			const real32 angle = (real32)loop * step;
			const uint32 x = static_cast<uint32>((real32)sin(angle) * (real32)radius + pos->x);
			const uint32 y = static_cast<uint32>((real32)cos(angle) * (real32)radius + pos->y);
			if ((real32)x >= drawGlobs.clipStart.x && (real32)y >= drawGlobs.clipStart.y &&
				(real32)x < drawGlobs.clipEnd.x && (real32)y < drawGlobs.clipEnd.y) {
				drawGlobs.drawPixelFunc(x, y, colour);
			}
		}
		Draw_UnlockSurface(surf);
	}
}

// <LegoRR.exe @004864d0>

uint32 __cdecl Gods98::Draw_GetColour(real32 r, real32 g, real32 b)
{
	uint32 result = 0;

	if (drawGlobs.bpp != 8) {
		uint32 rv = (uint32)(r * 255.0);
		uint32 gv = (uint32)(g * 255.0);
		uint32 bv = (uint32)(b * 255.0);
		result = ((rv >> (8 - drawGlobs.redBits)) << (drawGlobs.greenBits + drawGlobs.blueBits)) |
			((gv >> (8 - drawGlobs.greenBits)) << drawGlobs.blueBits) |
			(bv >> (8 - drawGlobs.blueBits));
	}
	return result;
}

// <LegoRR.exe @00486550>

bool32 __cdecl Gods98::Draw_LockSurface(IDirectDrawSurface4* surf, DrawEffect effect)
{
	DDSURFACEDESC2 desc;
	uint32 loop;

	std::memset(&desc, 0, sizeof(DDSURFACEDESC2));
	desc.dwSize = sizeof(DDSURFACEDESC2);

	if (surf->Lock(nullptr, &desc, DDLOCK_WAIT, nullptr) == DD_OK) {

		drawGlobs.buffer = desc.lpSurface;
		drawGlobs.pitch = desc.lPitch;
		drawGlobs.redMask = desc.ddpfPixelFormat.dwRBitMask;
		drawGlobs.greenMask = desc.ddpfPixelFormat.dwGBitMask;
		drawGlobs.blueMask = desc.ddpfPixelFormat.dwBBitMask;
		drawGlobs.bpp = desc.ddpfPixelFormat.dwRGBBitCount;

		drawGlobs.redBits = drawGlobs.greenBits = drawGlobs.blueBits = 0;
		for (loop = 0; loop < drawGlobs.bpp; loop++) {
			if ((1 << loop) & drawGlobs.redMask) drawGlobs.redBits++;
			if ((1 << loop) & drawGlobs.greenMask) drawGlobs.greenBits++;
			if ((1 << loop) & drawGlobs.blueMask) drawGlobs.blueBits++;
		}

		if (Draw_SetDrawPixelFunc(effect)) return true;

		Draw_UnlockSurface(surf);
	}

	return false;
}

// <LegoRR.exe @00486650>

void __cdecl Gods98::Draw_UnlockSurface(IDirectDrawSurface4* surf)
{
	surf->Unlock(nullptr);
	drawGlobs.buffer = nullptr;
	drawGlobs.pitch = 0;
	drawGlobs.redMask = 0;
	drawGlobs.greenMask = 0;
	drawGlobs.blueMask = 0;
	drawGlobs.drawPixelFunc = nullptr;
	drawGlobs.bpp = 0;
}

// <LegoRR.exe @00486690>

bool32 __cdecl Gods98::Draw_SetDrawPixelFunc(DrawEffect effect)
{

	if (drawGlobs.bpp == 8) {
		drawGlobs.drawPixelFunc = Draw_Pixel8;
		return true;
	}
	if (drawGlobs.bpp == 16) {
		if (effect == DrawEffect::XOR) {
			drawGlobs.drawPixelFunc = Draw_Pixel16XOR;
			return true;
		}
		if (effect == DrawEffect::HalfTrans) {
			drawGlobs.drawPixelFunc = Draw_Pixel16HalfTrans;
			return true;
		}
		drawGlobs.drawPixelFunc = Draw_Pixel16;
		return true;
	}
	if (drawGlobs.bpp == 24) {
		drawGlobs.drawPixelFunc = Draw_Pixel24;
		return true;
	}
	if (drawGlobs.bpp == 32) {
		drawGlobs.drawPixelFunc = Draw_Pixel32;
		return true;
	}
	drawGlobs.drawPixelFunc = nullptr;
	return false;

}

// Bresenham's algorithm (line drawing)
// see: <http://www.brackeen.com/vga/shapes.html#shapes3.0>
// also see: <https://github.com/trigger-segfault/AsciiArtist/blob/75c75467d4f5fa2da02c1ba9712deb16529bbbde/PowerConsoleLib/PowerConsole/Drawing/Graphics.cpp#L459-L499>
// <LegoRR.exe @00486720>

void __cdecl Gods98::Draw_LineActual(sint32 x1, sint32 y1, sint32 x2, sint32 y2, uint32 colour)
{
	sint32 deltax, deltay, numpixels;
	sint32 d, dinc1, dinc2;
	sint32 x, xinc1, xinc2;
	sint32 y, yinc1, yinc2;
	sint32 loop;

	deltax = std::abs(x2 - x1);
	deltay = std::abs(y2 - y1);
	if (deltax >= deltay) {
		numpixels = deltax + 1;
		d = 2 * deltay - deltax;
		dinc1 = deltay << 1;
		dinc2 = (deltay - deltax) << 1;
		xinc1 = 1;
		xinc2 = 1;
		yinc1 = 0;
		yinc2 = 1;
	} else {
		numpixels = deltay + 1;
		d = (2 * deltax) - deltay;
		dinc1 = deltax << 1;
		dinc2 = (deltax - deltay) << 1;
		xinc1 = 0;
		xinc2 = 1;
		yinc1 = 1;
		yinc2 = 1;
	}

	if (x1 > x2) {
		xinc1 = -xinc1;
		xinc2 = -xinc2;
	}
	if (y1 > y2) {
		yinc1 = -yinc1;
		yinc2 = -yinc2;
	}
	x = x1;
	y = y1;

	for (loop = 1; loop <= numpixels; loop++) {

		if (x >= drawGlobs.clipStart.x && y >= drawGlobs.clipStart.y && x < drawGlobs.clipEnd.x && y < drawGlobs.clipEnd.y) {
			drawGlobs.drawPixelFunc(x, y, colour);
		}

		if (d < 0) {
			d = d + dinc1;
			x = x + xinc1;
			y = y + yinc1;
		} else {
			d = d + dinc2;
			x = x + xinc2;
			y = y + yinc2;
		}
	}
}

// <LegoRR.exe @00486880>
void __cdecl Gods98::Draw_Pixel8(sint32 x, sint32 y, uint32 value)
{
	uint8* addr = Draw_Pixel8Address(x, y);
	*addr = static_cast<uint8>(value);
}

// <LegoRR.exe @004868a0>
void __cdecl Gods98::Draw_Pixel16(sint32 x, sint32 y, uint32 value)
{
	uint16* addr = Draw_Pixel16Address(x, y);
	*addr = static_cast<uint16>(value);
}

// <LegoRR.exe @004868d0>
void __cdecl Gods98::Draw_Pixel16XOR(sint32 x, sint32 y, uint32 value)
{
	uint16* addr = Draw_Pixel16Address(x, y);
	*addr ^= static_cast<uint16>(value);
}

// <LegoRR.exe @00486900>
void __cdecl Gods98::Draw_Pixel16HalfTrans(sint32 x, sint32 y, uint32 value)
{
	uint16* addr = Draw_Pixel16Address(x, y);

	// The original 5-6-5 formula. Stock 0x00486900 is this code after VC5 distributes the shifts
	// ((x >> 12) << 11 becomes (x >> 1) & 0x7800, (x >> 6) << 5 becomes (x >> 1) & 0x7fe0).
	// Declared r, g, b but computed b, r, g: the statement order (not the operand order, the OR order or the
	// symbol position) decides which of pixel>>1 and value>>1 VC5 keeps in ax.
	uint16 r, g, b;
	b = (((*addr & (uint16) drawGlobs.blueMask) >> 1) + (((uint16) value & (uint16) drawGlobs.blueMask) >> 1)) & (uint16) drawGlobs.blueMask;
	r = (((*addr >> 12) + ((uint16) value >> 12)) << 11) & (uint16) drawGlobs.redMask;
	g = ((((*addr & (uint16) drawGlobs.greenMask) >> 6) + (((uint16) value & (uint16) drawGlobs.greenMask) >> 6)) << 5) & (uint16) drawGlobs.greenMask;

	*addr = (r|g|b);

}

VC5_SYMPAD_Y(240, 1205); // VC5 picks the stock address materialisation only with this symbol-table state
// <LegoRR.exe @004869a0>

void __cdecl Gods98::Draw_Pixel24(sint32 x, sint32 y, uint32 value)
{
	// Original behaviour: one 32-bit read-modify-write that keeps the pixel's first byte
	// and writes the three colour bytes into the three bytes after it (one byte late).
	uint32* addr = (uint32*)&((uint8*)drawGlobs.buffer)[(y * drawGlobs.pitch) + (x * 3)];
	*addr = (*addr & 0x000000ff) | (value << 8);
}

// <LegoRR.exe @004869d0>
void __cdecl Gods98::Draw_Pixel32(sint32 x, sint32 y, uint32 value)
{

	*(uint32 *)((int)drawGlobs.buffer + x * 4 + y * drawGlobs.pitch) = value;

}

#pragma endregion
