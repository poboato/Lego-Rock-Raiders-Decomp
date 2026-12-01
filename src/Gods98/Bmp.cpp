// Bmp.cpp : 
//

#include "Errors.h"
#include "Memory.h"

#include "Bmp.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00489c30>

void __cdecl Gods98::BMP_Parse(const void* data, uint32 fileSize, OUT BMP_Image* image)
{
	const BMP_Header* header = static_cast<const BMP_Header*>(data);

	if (header->info.bits_per_pixel == 8) {
		sint32 colourCount = header->info.colours;
		if (colourCount == 0) colourCount = 256;

		BMP_PaletteEntry* palette = static_cast<BMP_PaletteEntry*>(Mem_Alloc(sizeof(BMP_PaletteEntry) * 256));
		std::memset(palette, 0, sizeof(BMP_PaletteEntry) * 256);
		std::memcpy(palette, static_cast<const uint8*>(data) + sizeof(BMP_Header), colourCount * sizeof(BMP_PaletteEntry));

		image->rgb = false;
		image->red_mask = 0xfc;
		image->green_mask = 0xfc;
		image->blue_mask = 0xfc;
		image->alpha_mask = 0xfc;
		image->palette_size = colourCount;
		for (sint32 i = 0; i < colourCount; i++) {
			uint8 swap = palette[i].r;
			palette[i].r = palette[i].b;
			palette[i].b = swap;
		}
		image->palette = palette;
	}
	else {
		image->rgb = true;
		image->palette_size = 0;
		image->palette = nullptr;
	}

	image->width = header->info.width;
	image->height = header->info.height;
	uint32 depth = header->info.bits_per_pixel;
	image->depth = depth;

	sint32 byteDepth;
	switch (depth) {
	case 8:
		byteDepth = 1;
		break;
	default:
		byteDepth = 0;
		break;
	case 15:
	case 16:
		byteDepth = 2;
		break;
	case 24:
		byteDepth = 3;
		break;
	case 32:
		byteDepth = 4;
	}
	image->bytes_per_line = (byteDepth * image->width + 3) & 0xfffffffc;

	image->buffer1 = static_cast<uint8*>(const_cast<void*>(data)) + header->file.img_offset;
	image->buffer2 = nullptr;

	image->aspectx = image->aspecty = 1;
}

// <LegoRR.exe @00489d70>
void __cdecl Gods98::BMP_Cleanup(BMP_Image* image)
{
	log_firstcall();

	if (image->palette) {
		Mem_Free(image->palette);

	}
}

#pragma endregion
