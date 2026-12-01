// Fonts.cpp : 
//

#include "Errors.h"
#include "Memory.h"
#include "DirectDraw.h"
#include "Images.h"

#include "Fonts.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00506528>
Font_Globs fontGlobs;
}

Gods98::Font_ListSet Gods98::fontListSet = Gods98::Font_ListSet(Gods98::fontGlobs);


static bool _renderEnabled = true;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
uint32 __cdecl Gods98::noinline(Font_GetStringWidth)(const Font* font, const char* msg, ...)
{
	log_firstcall();

	uint32 width;
	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, &width, nullptr, msg, args);
	va_end(args);
	return width;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::noinline(Font_GetStringInfo)(const Font* font, OPTIONAL OUT uint32* width,
								OPTIONAL OUT uint32* lineCount, const char* msg, ...)
{
	log_firstcall();

	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, width, lineCount, msg, args);
	va_end(args);
}

// <LegoRR.exe @00479ee0>
Gods98::Font* __cdecl Gods98::Font_Load(const char* fname)
{

	// Stock body (older Gods98): big-endian pen/mask helpers, signed cell division, per-pixel
	// width pull-back reading 4 bytes at pitch*y + x*(bpp/8).
	Font* font;
	Image* image;
	// buffer is declared before loc: for `buffer[loc]` with no displacement VC5 takes the
	// later-declared variable as the SIB base (stock has [loc+buffer], not [buffer+loc]).
	uint8* buffer;
	uint32 x, y, xBack, loc, dw, width, height, pitch, bpp, mask, pen255;
	Area2F* pos;

	if (image = Image_LoadBMP(fname)) {
		if (font = Font_Create(image)) {
			Image_SetPenZeroTrans(image);
			width = (sint32)image->width / FONT_GRIDWIDTH;
			height = (sint32)image->height / FONT_GRIDHEIGHT;
			pen255 = Image_GetPen255BigEndian(image);
			mask = Image_GetPixelMaskBigEndian(image);
			if (buffer = (uint8*)Image_LockSurface(image, &pitch, &bpp)) {
				for (y = 0; y < FONT_GRIDHEIGHT; y++) {
					for (x = 0; x < FONT_GRIDWIDTH; x++) {
						pos = &font->posSet[x][y];
						pos->x = (real32)(width * x);
						pos->y = (real32)(height * y);
						pos->width = (real32)width;
						pos->height = (real32)height;
						for (xBack = width - 1; xBack != 0; xBack--) {
							loc = pitch * (uint32)pos->y;
							loc += (uint32)(pos->x + xBack) * (bpp / 8);
							dw = buffer[loc] << 24;
							dw |= buffer[loc + 1] << 16;
							dw |= buffer[loc + 2] << 8;
							dw |= buffer[loc + 3];
							if ((dw & mask) == pen255) pos->width--;
							else break;
						}
					}
				}
				font->fontHeight = (uint32)font->posSet[0][0].height;
				font->tabWidth = (uint32)font->posSet[0][0].width * 8;
				Image_UnlockSurface(image);
				return font;
			}
			Font_Remove(font);
		}
		Image_Remove(image);
	}
	return nullptr;

}

// <LegoRR.exe @0047a150>
void __cdecl Gods98::Font_VGetStringInfo(const Font* font, OPTIONAL OUT uint32* width,
								OPTIONAL OUT uint32* lineCount, const char* msg, std::va_list args)
{

	uint32 w = Font_VPrintF2(font, 0, 0, false, lineCount, msg, args);
	if (width) *width = w;
}

// <LegoRR.exe @0047a180>
uint32 __cdecl Gods98::Font_PrintF(const Font* font, sint32 x, sint32 y, const char* msg, ...)
{

	std::va_list args;
	uint32 width;

	va_start(args, msg);
	width = Font_VPrintF2(font, x, y, true, nullptr, msg, args);
	va_end(args);

	return width;
}

// <LegoRR.exe @0047a1b0>
uint32 __cdecl Gods98::Font_VPrintF(const Font* font, sint32 x, sint32 y, const char* msg, std::va_list args)
{

	return Font_VPrintF2(font, x, y, true, nullptr, msg, args);
}

// <LegoRR.exe @0047a1e0>

uint32 __cdecl Gods98::Font_VPrintF2(const Font* font, sint32 x, sint32 y, bool32 render,
									OPTIONAL OUT uint32* lineCount, const char* msg, std::va_list args)
{
	char line[FONT_MAXSTRINGLEN], fmtLine[FONT_MAXSTRINGLEN];
	const char* s;
	char* t;
	uint32 i;
	Point2F pos;

	uint32 yIncrease = font->fontHeight;
	uint32 lines = 1;
	uint32 xPos = 0, xMax = 0;

	for (t = fmtLine, s = msg; *s != '\0'; s++, t++) {
		if (*s == '%' && s[1] == 'b') {
			*t++ = '@';	*t++ = '[';	*t++ = '0';	*t++ = 'x';	*t++ = '%';
			*t++ = '0';	*t++ = '.';	*t++ = '8';	*t++ = 'x';	*t = ']';
			s++;
		}
		else *t = *s;
	}
	*t = '\0';

	uint32 width = std::vsprintf(line, fmtLine, args);

	for (i = 0; i < width; i++) {
		if (line[i] == '\n') {
			if (xPos > xMax) xMax = xPos;
			y += yIncrease;
			yIncrease = font->fontHeight;
			xPos = 0;
			lines++;
		}
		else if (line[i] == '\t') {
			xPos += font->tabWidth - (xPos % font->tabWidth);
		}
		else if (i < width - 12 && line[i] == '@' && line[i+1] == '[' && line[i+2] == '0' && line[i+3] == 'x' && line[i+12] == ']') {
			Image* image = nullptr;
			for (uint32 j = 0; j < 8; j++) {
				image = (Image*)((uint32)image |
					(((uchar8)line[i+4+j] - ((legacy::g_pcharwidth > 1 ? _isctype((uchar8)line[i+4+j], 0x4) : ((uint8)legacy::g_pctype[(uchar8)line[i+4+j]] & 0x4)) ? '0' : ('a'-10))) << (28 - (j * 4))));
			}

			if (image != nullptr) {
				pos.x = (real32)(xPos + x);
				pos.y = (real32)y;
				xPos += image->width;
				if (image->height > yIncrease) yIncrease = image->height;
				Image_DisplayScaled(image, nullptr, &pos, nullptr);
			}
			i += 12;
		}
		else {
			xPos += Font_OutputChar(font, xPos + x, y, line[i], render);
		}
	}

	if (lineCount != nullptr) *lineCount = lines;
	return (xPos > xMax) ? xPos : xMax;
}

// <LegoRR.exe @0047a470>

uint32 __cdecl Gods98::Font_OutputChar(const Font* font, sint32 x, sint32 y, char c, bool32 render)
{
    Point2F pos;
    uint32 gy;
    uint32 gx;
    
    c -= 0x20;
    
    pos.x = (real32)x;
    pos.y = (real32)y;
    
    gy = (uchar8)c / 10;
    gx = (uchar8)c % 10;
    
    if (gy < 0x13) {
        if (render) {
            Image_DisplayScaled(font->image, &font->posSet[gx][gy], &pos, NULL);
        }
        return (uint32)font->posSet[gx][gy].width;
    }
    
    return 0;
}

// <LegoRR.exe @0047a520>
uint32 __cdecl Gods98::Font_GetCharWidth(const Font* font, char c)
{

	return Font_OutputChar(font, 0, 0, c, false);
}

// <LegoRR.exe @0047a540>
uint32 __cdecl Gods98::Font_GetHeight(const Font* font)
{

	return font->fontHeight;
}

// <LegoRR.exe @0047a550>
void __cdecl Gods98::Font_Remove(Font* dead)
{
	log_firstcall();

	Image_Remove(dead->image);

	dead->nextFree = fontGlobs.freeList;
	fontGlobs.freeList = dead;

}

// <LegoRR.exe @0047a580>
Gods98::Font* __cdecl Gods98::Font_Create(Image* image)
{
	log_firstcall();

	if (fontGlobs.freeList == nullptr) {
		Font_AddList();
	}

	Font* newFont = fontGlobs.freeList;
	// Unlike the other list modules, the address of the entry's own link is taken through the
	// free-list head before the head is advanced. VC5 cannot fold it back into newFont after the
	// head changes, so it keeps the address in a register across the inlined memset, as the
	// original does (`lea esi,[edx+0xbf0]` ... `mov [esi],edx`).
	Font** link = &fontGlobs.freeList->nextFree;
	fontGlobs.freeList = newFont->nextFree;
	std::memset(newFont, 0, sizeof(Font));
	*link = newFont;
	newFont->image = image;
	return newFont;

}

// <LegoRR.exe @0047a5c0>

void __cdecl Gods98::Font_AddList(void)
{
	Font* list;
	uint32 loop, count;

	count = 0x00000001 << fontGlobs.listCount;

	if ((list = fontGlobs.listSet[fontGlobs.listCount] = (Font*)Mem_Alloc(sizeof(Font) * count)) != nullptr) {

		fontGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = fontGlobs.freeList;
		fontGlobs.freeList = list;
	}
}

/*
// <missing or inlined>
__inline uint32 __cdecl Gods98::Font_GetLineCount(Font* font, const char* msg, ...)
{
	uint32 lineCount;
	std::va_list args;
	va_start(args, msg);
	Font_VGetStringInfo(font, nullptr, &lineCount, msg, args);
	va_end(args);
	return lineCount;
}
*/

#pragma endregion
