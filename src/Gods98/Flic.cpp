// Flic.cpp : 
//

#include "../platform/windows.h"
#include "../platform/ddraw.h"

#include "Errors.h"
#include "Files.h"
#include "Memory.h"
#include "Main.h"
#include "DirectDraw.h"
#include "Draw.h"
#include "Images.h"

#include "Flic.h"

/**********************************************************************************
 ******** Macro Functions
 **********************************************************************************/

#pragma region Macro Functions

// Internal macro functions (these can be moved to Flic.cpp)

// (commented out in Gods98 source)
//#define FHCOL(n)  (*(fsp->fsPalette64k)+n)
#define FHCOL(n)  getFlicCol(n,fsp)

#define DoScreenConversion(fs, val) ((fs->is15bit) ? ((((val) & 0xFFE0) >> 1) | ((val) & 0x1F)) : (val))

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00483c80>

bool32 __cdecl Gods98::Flic_Setup(const char* filename, OUT Flic** pFsp, FlicUserFlags flags)
{
	IDirectDraw4* dDraw = directDrawGlobs.lpDirectDraw;

	*pFsp = (Flic*)Mem_Alloc(0x6e8);
	std::memset(*pFsp, 0, 0x6e8);

	(*pFsp)->fsDisplayMode = FlicMode::FLICMODE_HICOLOR;

	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char ext[_MAX_EXT];
	::_splitpath(filename, drive, dir, fname, ext);
	if (!Flic_LoadHeader(filename, pFsp))
		return false;

	DDSURFACEDESC2 ddsd;
	std::memset(&ddsd, 0, sizeof(ddsd));
	ddsd.dwSize = sizeof(ddsd);
	ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
	ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	uint32 xsize = (*pFsp)->fsHeader.width;
	uint32 ysize = (*pFsp)->fsHeader.height;
	ddsd.dwWidth = xsize;
	ddsd.dwHeight = ysize;
	(*pFsp)->fsXsize = xsize;
	(*pFsp)->fsYsize = ysize;

	((HRESULT (__stdcall*)(IDirectDraw4*, LPDDSURFACEDESC2, IDirectDrawSurface4**, IUnknown*))(*(void***)dDraw)[6])(dDraw, &ddsd, &(*pFsp)->fsSurface, nullptr);

	DDCOLORKEY colourKey;
	colourKey.dwColorSpaceLowValue = 0;
	colourKey.dwColorSpaceHighValue = 0;
	(*pFsp)->fsSurface->SetColorKey(DDCKEY_SRCBLT, &colourKey);

	(*pFsp)->userflags = flags;
	std::strcpy((*pFsp)->filename, filename);

	(*pFsp)->fsXc = 0;
	(*pFsp)->fsYc = 0;
	(*pFsp)->currentframe = 0;
	(*pFsp)->overallframe = 0;
	(*pFsp)->framerate = 0x190000;

	if (((*pFsp)->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
		(*pFsp)->pointerposition = 0;
		(*pFsp)->rambufferhandle = (sint8*)Mem_Alloc((*pFsp)->fsHeader.size);
		(*pFsp)->filehandle = File_Open(filename, "rb");
		File_Seek((*pFsp)->filehandle, 128, SeekOrigin::Set);
			File_Read((*pFsp)->rambufferhandle, (*pFsp)->fsHeader.size, 1, (*pFsp)->filehandle);
		File_Close((*pFsp)->filehandle);
	}
	else {
		(*pFsp)->pointerposition = 128;
		(*pFsp)->filehandle = File_Open(filename, "rb");
		if ((*pFsp)->filehandle == nullptr) {
			char buff[128];
			std::sprintf(buff, "Not Enough Memory > %s", filename);
			return false;
		}
		File_Seek((*pFsp)->filehandle, 128, SeekOrigin::Set);
	}

	(*pFsp)->fsLoadBuffer = Mem_Alloc(20000);
	return true;
}

// <LegoRR.exe @00483f00>
bool32 __cdecl Gods98::Flic_Close(Flic* fsp)
{

	if (!fsp)
		return false;

	if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
		Mem_Free(fsp->rambufferhandle);
	}
	else {
		File_Close(fsp->filehandle);
	}
	if (fsp->fsLoadBuffer) {
		Mem_Free(fsp->fsLoadBuffer);
		fsp->fsLoadBuffer = nullptr;
	}
	fsp = nullptr;
	return true;
}

// <LegoRR.exe @00483f60>
bool32 __cdecl Gods98::Flic_LoadHeader(const char* filename, Flic** pFsp)
{
	log_firstcall();

	char buff[128];

	File* headerhandle;
	if ((headerhandle = File_Open(filename, "rb")) == nullptr) {
		std::sprintf(buff,"Flic File Not Found %s",filename);
		Error_Warn(true, buff);
		return false;
	}

	File_Seek(headerhandle, 0, SeekOrigin::Set);

	File_Read(&(*pFsp)->fsHeader, sizeof(FLICHEADERSTRUCT), 1, headerhandle);
	if ((*pFsp)->fsHeader.size != File_Length(headerhandle)) {

		File_Close(headerhandle);

		std::sprintf(buff, "Flic File Invalid", filename);

		Error_Warn(true, buff);
		return false;
	}

	switch ((*pFsp)->fsHeader.magic) {

	case 0xaf11: break;
	case 0xaf12: break;
	case 0x9119: break;
	case 0xaf43: break;
	case 0x1234: break;
	default:
		{
			File_Close(headerhandle);
			std::sprintf(buff,"Flic File Invalid %s",filename);
			Error_Warn(true, buff);
			return false;
		}
		break;
	}
	File_Close(headerhandle);

	return true;
}

// <LegoRR.exe @00484070>

bool32 __cdecl Gods98::Flic_Animate(Flic* fsp, const Area2F* destArea, bool32 advance, bool32 trans)
{
	DDSURFACEDESC2 dds;
	HRESULT hr;
	DDBLTFX ddBltFx;
	IDirectDrawSurface4* BackBuffer = DirectDraw_bSurf();
	IDirectDrawSurface4** lpBB = &BackBuffer;
	RECT destRect = { (LONG)(uint32)destArea->x, (LONG)(uint32)destArea->y,
					  (LONG)((uint32)destArea->x + (uint32)destArea->width), (LONG)((uint32)destArea->y + (uint32)destArea->height) };
	RECT* dest = &destRect;
	FlicError flicRetVal = FlicError::FLICNOERROR;

	ZeroMemory(&dds, sizeof(dds));
	dds.dwSize = sizeof(dds);
	hr = ((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, LPDDSURFACEDESC2, DWORD, HANDLE))(*(void***)fsp->fsSurface)[25])(fsp->fsSurface, nullptr, &dds, DDLOCK_WAIT, nullptr);
	fsp->fsSPtr = dds.lpSurface;
	fsp->fsPitch = dds.lPitch;
	fsp->is15bit = 0x3E0 == dds.ddpfPixelFormat.dwGBitMask;

	if (0 == fsp->currentframe) advance = true;

	if (advance)
	{
		if (((fsp->userflags) & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY)
			flicRetVal = Flic_Memory(fsp);
		else
			flicRetVal = Flic_Load(fsp);
	}

	hr = fsp->fsSurface->Unlock(nullptr);

	ZeroMemory(&ddBltFx, sizeof(DDBLTFX));
	ddBltFx.dwSize = sizeof(DDBLTFX);
	ddBltFx.dwFillColor = 0xff00;

	hr = ((HRESULT (__stdcall*)(IDirectDrawSurface4*, LPRECT, IDirectDrawSurface4*, LPRECT, DWORD, LPDDBLTFX))(*(void***)(*lpBB))[5])((*lpBB), dest, fsp->fsSurface, nullptr, DDBLT_WAIT | (trans ? DDBLT_KEYSRC : 0), &ddBltFx);

	return (bool32)(flicRetVal == FlicError::FLICNOERROR);
}

// <LegoRR.exe @004841d0>
Gods98::FlicError __cdecl Gods98::Flic_Memory(Flic* fsp)
{
	log_firstcall();

	FlicError flicRetVal = FlicError::FLICNOERROR;

		Flic_FindChunk(fsp);

	if (fsp->currentframe == 0) {
		fsp->ringframe = fsp->pointerposition;
	}

	fsp->currentframe++;
	fsp->overallframe++;

	if ((fsp->userflags & FlicUserFlags::FLICLOOPING) == FlicUserFlags::FLICLOOPINGON) {

		if (fsp->currentframe == (fsp->fsHeader.frames + 1)) {

			fsp->pointerposition = fsp->ringframe;
			fsp->currentframe = 1;
		}
	}
	else {

		if (fsp->currentframe == (fsp->fsHeader.frames + 1)) {

			flicRetVal = FlicError::FLICFINISHED;
		}
	}
	
	return flicRetVal;
}

// <LegoRR.exe @00484260>
Gods98::FlicError __cdecl Gods98::Flic_Load(Flic* fsp)
{
	log_firstcall();

	FlicError flicRetVal = FlicError::FLICNOERROR;

	sint16* source = (sint16*)fsp->fsLoadBuffer;
	
	if (fsp->currentframe == 0) {
		fsp->ringframe = fsp->pointerposition;
	}

		File_Read(source, 16, 1, fsp->filehandle);
		Flic_FindChunk(fsp);

	fsp->currentframe++;
	fsp->overallframe++;
	
	if ((fsp->userflags & FlicUserFlags::FLICLOOPING) == FlicUserFlags::FLICLOOPINGON) {

		if (fsp->currentframe > fsp->fsHeader.frames) {

			File_Seek(fsp->filehandle, fsp->ringframe, SeekOrigin::Set);
			fsp->pointerposition = fsp->ringframe;
			// Currently I don't think this has any meaningful effect other than
			//  forcing streamed flics to advance on the first frame after looping.
			// Maybe change to fsp->currentframe = 1;??
			fsp->currentframe = 0;
		}
	}
	else {

		if (fsp->currentframe > fsp->fsHeader.frames) {

			flicRetVal = FlicError::FLICFINISHED;
		}
	}
	
	return flicRetVal;
}

// <LegoRR.exe @00484320>

Gods98::FlicError __cdecl Gods98::Flic_FindChunk(Flic* fsp)
{

	sint32 storepointer;
	sint32 originalpointer;
	uint8* source;

	if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) source = (uint8*)fsp->rambufferhandle;
	else source = (uint8*)fsp->fsLoadBuffer;
	originalpointer = fsp->pointerposition;

    if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
		source += fsp->pointerposition;
        storepointer = *(sint32*)source;

		bool32 flag = false;
        while (!flag && (fsp->pointerposition < fsp->fsHeader.size)) {
			uint16 chunktype = *((uint16*)source + 2);
            switch (chunktype) {
			case 0xf1fa:
				Flic_FrameChunk(fsp);
				flag = true; // end loop
				break;
					
			case 0x4b4c:
				Flic_LoadPointers(fsp);
				fsp->pointerposition += *(sint32*)source;
				source += *(sint32*)source;
				storepointer += *(sint32*)source;
				break;

			case 0x000b:
				Flic_LoadPalette64(fsp);
				fsp->pointerposition += *(sint32*)source;
				source += *(sint32*)source;
				storepointer += *(sint32*)source;
				break;
					
			default:
				fsp->pointerposition += *(sint32*)source;
				source += *(sint32*)source;
				storepointer += *(sint32*)source;
				break;
			}
        }
    }
    else {
        storepointer = *(sint32*)source;

		bool32 flag = false;
        while (!flag && (fsp->pointerposition < fsp->fsHeader.size)) {
			uint16 chunktype = *((uint16*)source + 2);
            switch (chunktype) {
            case 0xf1fa:
				Flic_FrameChunk(fsp);
				flag = true; // end loop
				break;

			case 0x4b4c:
				Flic_LoadPointers(fsp);
				fsp->pointerposition += *(sint32*)source;
                File_Seek(fsp->filehandle, fsp->pointerposition, SeekOrigin::Set);
				source = (uint8*)fsp->fsLoadBuffer;
                File_Read(source, 16, 1, fsp->filehandle);
				storepointer += *(sint32*)source;
				break;

			case 0x000b:
				Flic_LoadPalette64(fsp);
				fsp->pointerposition += *(sint32*)source;
                File_Seek(fsp->filehandle, fsp->pointerposition, SeekOrigin::Set);
				source = (uint8*)fsp->fsLoadBuffer;
                File_Read(source, 16, 1, fsp->filehandle);
                storepointer += *(sint32*)source;
				break;

            default:
				fsp->pointerposition += *(sint32*)source;      //this bit must load in the next
                File_Seek(fsp->filehandle, fsp->pointerposition, SeekOrigin::Set);
				source = (uint8*)fsp->fsLoadBuffer;
                File_Read(source, 16, 1, fsp->filehandle);
                storepointer += *(sint32*)source;
                break;
            }
        }
    }

    fsp->pointerposition = storepointer + originalpointer;
    return FlicError::FLICNOERROR;
}

// <LegoRR.exe @004844b0>
bool32 __cdecl Gods98::Flic_FrameChunk(Flic* fsp)
{
	sint8 chunkcount;
    sint8* source;
	char buff[128];

    if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
        source = fsp->rambufferhandle;
        source += (fsp->pointerposition);
        chunkcount = *((sint8*)source + 6);
        source += 16;
        fsp->pointerposition += 16;
        while ((chunkcount > 0) && (fsp->pointerposition < fsp->fsHeader.size)) {
			fsp->fsSource = source;
            Flic_DoChunk(fsp);
            fsp->pointerposition += *(sint32*)source;
            source = (sint8*)source + *(sint32*)source;
            chunkcount--;
        }
    }
    else {
		source = (sint8*)fsp->fsLoadBuffer;
        chunkcount = *((sint8*)source + 6);
		sint32 flicmaxchunk = ((*(sint32*)source) - 16);
        if (flicmaxchunk > fsp->fsLoadBufferSize) {

            if (fsp->fsLoadBuffer)
				Mem_Free(fsp->fsLoadBuffer);

            fsp->fsLoadBufferSize = flicmaxchunk;
            fsp->fsLoadBuffer = Mem_Alloc(fsp->fsLoadBufferSize);
            if (!fsp->fsLoadBuffer) {
                std::sprintf(buff,"Flic Not Enough Memory");
				Error_Warn(true, buff);
				return false;
            }
            source = (sint8*)fsp->fsLoadBuffer;
        }

        File_Read(source, flicmaxchunk, 1, fsp->filehandle);
        fsp->pointerposition += 16;
        while ((chunkcount > 0) && (fsp->pointerposition < fsp->fsHeader.size)) {
			fsp->fsSource = source;
            Flic_DoChunk(fsp);
            fsp->pointerposition += *(sint32*)source;
            source = (sint8*)source + *(sint32*)source;
            chunkcount--;
        }
    }
    return true ;
}

// <LegoRR.exe @00484610>

Gods98::FlicError __cdecl Gods98::Flic_DoChunk(Flic* fsp)
{
	bool32 __cdecl vcm_00484b90(Flic* fsp);                // Flic_Palette64 (folded into 0x484e50)
	bool32 __cdecl NERPFunc__True(Flic* fsp);              // Flic_DeltaByte (folded into 0x484e50)
	bool32 __cdecl Creature_GetCarryNullFrames(Flic* fsp); // Flic_Black (folded into 0x484e50)
	sint32 __cdecl vcm_00456210(Flic* fsp);                // Flic_Unpack (folded into 0x4564d0)

	FlicError ret = FlicError::FLICNOERROR;

	switch (*((sint16*)fsp->fsSource + 2)) {
	case 0x0004:
		Flic_Palette256(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x0007:
		Flic_DeltaWord(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x000b:
		vcm_00484b90(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x000c:
		NERPFunc__True(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x000d:
		Creature_GetCarryNullFrames(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x000f:
		Flic_BrunDepack(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x0010:
		Flic_Copy(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x0019:
		Flic_BrunDepack(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x001b:
		Flic_DeltaWord(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	case 0x5344:
		ret = FlicError::FLICFINISHED;
		break;
	case 0x5555:
		vcm_00456210(fsp);
		ret = FlicError::FLICFINISHED;
		break;
	default:
		break;
	}
	return ret;
}

// Function to load pointers for each frame of flic
// <LegoRR.exe @00484720>
Gods98::FlicError __cdecl Gods98::Flic_LoadPointers(Flic* fsp)
{

	sint32 flicmaxchunk;
    sint8 chunkcount;
    void *source;
	char buff[256];

    if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
        source = fsp->rambufferhandle;
        source = (sint8*)source + fsp->pointerposition;
    }
    else {
        source = (fsp->fsLoadBuffer);
        flicmaxchunk = *(sint32*)source;
        if (flicmaxchunk>fsp->fsLoadBufferSize) {

            if (fsp->fsLoadBuffer)
				Mem_Free(fsp->fsLoadBuffer);

            fsp->fsLoadBufferSize = flicmaxchunk;
            fsp->fsLoadBuffer = Mem_Alloc(fsp->fsLoadBufferSize);
            if (!fsp->fsLoadBuffer) {

                std::sprintf(buff, "Flic Not Enough Memory");
				Error_Warn(true, buff);
				return FlicError::FLICNOERROR; // returned as (FlicError)false;
            }
            source = fsp->fsLoadBuffer;
        }

        File_Seek(fsp->filehandle, fsp->pointerposition, SeekOrigin::Set);
        File_Read(source,flicmaxchunk, 1, fsp->filehandle);
    }

	/// FIXME GODS98: This is not initialized for `FLICRESIDE == FLICMEMORY`!!!!
	chunkcount = (flicmaxchunk / 8);
	source = (sint8*)source + 6;

//	fsp->fsPointer = std::malloc(flicmaxchunk);

	return FlicError::FLICNOERROR ;
}

// Function to load an 8 bit palette
// <LegoRR.exe @004847d0>
Gods98::FlicError __cdecl Gods98::Flic_LoadPalette64(Flic* fsp)
{

	sint32 flicmaxchunk;
    sint8* source;
	char buff[128];		  		  	

    if ((fsp->userflags & FlicUserFlags::FLICRESIDE) == FlicUserFlags::FLICMEMORY) {
        source = fsp->rambufferhandle;
        source = (sint8*)source + fsp->pointerposition;
    }
    else {
        source = (sint8*)fsp->fsLoadBuffer;
        flicmaxchunk = *(sint32*)source;
        if (flicmaxchunk > fsp->fsLoadBufferSize) {

            if (fsp->fsLoadBuffer)
				Mem_Free(fsp->fsLoadBuffer);

            fsp->fsLoadBufferSize = flicmaxchunk;
            fsp->fsLoadBuffer = Mem_Alloc(fsp->fsLoadBufferSize);
            if (!fsp->fsLoadBuffer) {
                std::sprintf(buff, "Flic Not Enough Memory");
                Error_Warn(true, buff);
				return FlicError::FLICFINISHED; // returned as (FlicError)true;
            }
            source = (sint8*)fsp->fsLoadBuffer;
        }

        File_Seek(fsp->filehandle, fsp->pointerposition, SeekOrigin::Set);
        File_Read(source,flicmaxchunk, 1, fsp->filehandle);
    }

    return FlicError::FLICNOERROR;
}

// <LegoRR.exe @00484880>

bool32 __cdecl Gods98::Flic_Copy(Flic* fsp)
{
	void __cdecl vcm_00484c90(Flic* fsp); // FlicCopyHiColorFlic (folded into 0x484f50)

	if (fsp->fsBitPlanes == 16) {
		vcm_00484c90(fsp);
		return true;
	}

	if (fsp->fsDisplayMode == FlicMode::FLICMODE_BYTEPERPIXEL) {
		File_ErrorFile((char*)fsp); // FlicCopyBytePerPixel (folded)
	}
	if (fsp->fsDisplayMode == FlicMode::FLICMODE_HICOLOR) {
		File_ErrorFile((char*)fsp); // FlicCopyHiColor (folded)
	}

	return true;
}

/*
// return true;
// <shared internal> (see: <LegoRR.exe @00484e50>)
__inline bool32 Gods98::FlicBRunDepackBytePerPixel(Flic* fsp) { return true; }
*/

// <LegoRR.exe @004848d0>

bool32 __cdecl Gods98::FlicBRunDepackHiColor(Flic* fsp)
{
	uint8* src, wrd;
	uint16* dst;
	uint16 cnt, width, height, line;

	src = (uint8*)fsp->fsSource;
	src += 6;

	height = (uint16)fsp->fsYsize;
	line = 0;
	src++;
	while (line < height)
	{
		width = (uint16)fsp->fsXsize;
		dst = (uint16*)(fsp->fsSPtr) + (fsp->fsPitch / 2) * line;

		while (width > 0)
		{
			cnt = *src++;

			if (cnt < 128)
			{
				width -= cnt;
				wrd = *src++;
				while (cnt)
				{
					*dst++ = FHCOL(wrd);
					cnt--;
				}
			}
			else
			{
				cnt = 256 - cnt;
				width -= cnt;
				while (cnt)
				{
					wrd = *src++;
					*dst++ = FHCOL(wrd);
					cnt--;
				}
			}
		}
		line++;
		src++;

	}

	return true;
}

// <LegoRR.exe @004849d0>

/// Original: 16-bit sizes, DoScreenConversion inlined per pixel.
bool32 __cdecl Gods98::FlicBRunDepackHiColorFlic32k(Flic* fsp)
{
	sint32 height = (sint16)fsp->fsYsize;
	uint8* src = (uint8*)fsp->fsSource + 7;
	// Declared after src so VC5 gives line the dead fsp parameter slot, as stock does.
	uint16 line = 0;
	while (line < height) {
		sint16 width = (sint16)fsp->fsXsize;
		uint16* dst = (uint16*)fsp->fsSPtr + (fsp->fsPitch >> 1) * line;
		while (width > 0) {
			uint16 cnt = *src++;
			if (cnt < 128) {
				width -= cnt;
				// Read straight from the source: a uint16 temp makes VC5 split the low bits with a byte move.
				uint16 wrd = ((*(uint16*)src & 0xffe0) << 1) | (*(uint16*)src & 0x1f);
				src += 2;
				// Test-then-count-down loop (stock); `while (cnt--)` adds a -1/+1 pair.
				while (cnt) {
					*dst++ = DoScreenConversion(fsp, wrd);
					cnt--;
				}
			}
			else {
				cnt = 256 - cnt;
				width -= cnt;
				while (cnt) {
					uint16 wrd = ((*(uint16*)src & 0xffe0) << 1) | (*(uint16*)src & 0x1f);
					src += 2;
					*dst++ = DoScreenConversion(fsp, wrd);
					cnt--;
				}
			}
		}
		src++;
		line++;
	}
	return true;
}

/*
// return true;
// <shared internal> (see: <LegoRR.exe @00484e50>)
__inline bool32 Gods98::FlicBRunDepackHiColorFlic(Flic* fsp) { return true; }

// return 0;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline sint32 Gods98::UnpackM2(void* input, void* output) { return 0; }
*/

// <LegoRR.exe @00484b20>

bool32 __cdecl Gods98::Flic_BrunDepack(Flic* fsp)
{
	bool32 __cdecl vcm_00484b90(Flic* fsp); // FlicBRunDepackBytePerPixel / FlicBRunDepackHiColorFlic (folded)

	if (fsp->fsHeader.depth == 8) {
		if (fsp->fsDisplayMode == FlicMode::FLICMODE_BYTEPERPIXEL) {
			vcm_00484b90(fsp);
		}
		if (fsp->fsDisplayMode == FlicMode::FLICMODE_HICOLOR) {
			FlicBRunDepackHiColor(fsp);
			return true;
		}
	}
	else if (fsp->fsHeader.depth == 16) {
		if (fsp->fsHeader.magic == 0xaf43) {
			FlicBRunDepackHiColorFlic32k(fsp);
			return true;
		}
		vcm_00484b90(fsp);
	}
	return true;
}

/*
// return true;
// <shared internal> (see: <LegoRR.exe @00484e50>)
__inline bool32 Gods98::Flic_Black(Flic* fsp) { return true; }

// return true;
// <shared internal> (see: <LegoRR.exe @00484e50>)
__inline bool32 Gods98::Flic_DeltaByte(Flic* fsp) { return true; }

// return true;
// <shared internal> (see: <LegoRR.exe @00484e50>)
__inline bool32 Gods98::Flic_Palette64(Flic* fsp) { return true; }

// (shared, internal)
// DON'T HOOK THIS, it's internal only(?)
// <LegoRR.exe: address not established>
//bool32 __cdecl Gods98::Flic_NERPFunc__True(sint32* stack); // return 1;
*/

VC5_SYMPAD_Y(53, 900764);

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(27, 1447);
void __cdecl Gods98::FlicCreateHiColorTable(Flic* fsp)
{
	uint8* src = (uint8*)fsp->fsPalette256;
	uint16* dst = fsp->fsPalette64k;
	sint32 i;
	uint16 col;
	uint16 wrd;

	for (i = 0; i < 256; i++) {
		wrd = src[0];
		wrd >>= 1;
		wrd <<= 11;
		col = wrd;

		wrd = src[1];
		wrd <<= 5;
		col |= wrd;

		wrd = src[2];
		wrd >>= 1;
		col |= wrd;

		*dst++ = col;

		src += 3;
	}
	fsp->fsPalette64k[0] = 0x00;
}

// <LegoRR.exe @00484c00>

bool32 __cdecl Gods98::Flic_Palette256(Flic* fsp)
{
	uint8* src = (uint8*)fsp->fsSource;
	src += 6;

	uint16 cnt = *(uint16*)src;
	src += 2;

	uint8* dst = (uint8*)fsp->fsPalette256;

	while (cnt) {
		uint16 indx = *src++;
		dst += (indx * 3);
		uint16 ccnt = *src++;

		if (!ccnt) {
			cnt = 1;
			ccnt = 256;
			dst = (uint8*)fsp->fsPalette256;
		}
		ccnt *= 3;
		while (ccnt) {
			uint8 col = *src++;
			col >>= 2;
			*dst++ = col;
			ccnt--;
		}
		cnt--;
	}

	if (fsp->fsDisplayMode == FlicMode::FLICMODE_HICOLOR) {
	    FlicCreateHiColorTable(fsp);
	}

	return true;
}

/*
// return 0;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline sint32 Gods98::Flic_Unpack(Flic* fsp) { return 0; }

// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicCopyHiColor(Flic* fsp) { return; }

// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicCopyBytePerPixel(Flic* fsp) { return; }

// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicCopyHiColorFlic(Flic* fsp) { return; }

// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicDeltaWordBytePerPixel(Flic* fsp) { return; }

// (shared, internal)
// DON'T HOOK THIS, it's internal only(?)
// <LegoRR.exe: address not established>
//void __cdecl Gods98::Flic_logf_removed(const char* msg, ...); // return;
*/

// <LegoRR.exe @00484ca0>

void __cdecl Gods98::FlicDeltaWordHiColor(Flic* fsp)
{
	uint8* src = (uint8*)fsp->fsSource;
	src += 6;

	uint8 w1, w2;
	uint16 lineAcc = 0;
	uint16 cnt = *(uint16*)src;
	src += 2;
	while (cnt) {
		uint8* dst = (uint8*)fsp->fsSPtr + (lineAcc * fsp->fsPitch);

		uint16 ctrl = *(uint16*)src;
		uint16 ctrlv = (ctrl >> 12) & 0xc;
		if (ctrlv == 0xc) {
			src += 2;
			lineAcc = lineAcc - ctrl;
		}
		else if (ctrlv == 0x4) {
			return;
		}
		else {
			bool16 mflag = 0;
			uint8 mfval;
			if (ctrlv == 0x8) {
				mfval = *src;
				src += 2;
				mflag = 1;
			}
			uint16 mcnt = *(uint16*)src;
			src += 2;
			if (mcnt) {
				uint32 m = mcnt;
				do {
					uint16 offs = *src++;
					uint16 cpy = *src++;
					dst += offs * 2;
					if (cpy & 0x80) {
						uint16 c = (uint16)(0x100 - cpy);
						w1 = *src++;
						w2 = *src++;
						if (c) {
							uint32 n = c;
							do {
								*(uint16*)dst = getFlicCol(w1, fsp);
								dst += 2;
								*(uint16*)dst = getFlicCol(w2, fsp);
								dst += 2;
							} while (--n);
						}
					}
					else {
						if (cpy) {
							uint32 n = cpy;
							do {
								w1 = *src++;
								w2 = *src++;
								*(uint16*)dst = getFlicCol(w1, fsp);
								dst += 2;
								*(uint16*)dst = getFlicCol(w2, fsp);
								dst += 2;
							} while (--n);
						}
					}
				} while (--m);
			}
			if (mflag) {
				*(uint16*)dst = getFlicCol(mfval, fsp);
			}
			cnt--;
			lineAcc = lineAcc + 1;
		}
	}
}

/*
// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicDeltaWordHiColorDZ(Flic* fsp) { return; }
*/

// <LegoRR.exe @00484e50>

/// Original stock decoder: 16-bit destination pixels and inline 15-bit conversion.
void __cdecl Gods98::FlicDeltaWordHiColorFlic32k(Flic* fsp)
{
	uint8* src = (uint8*)fsp->fsSource + 6;
	uint16 cnt = *(uint16*)src;
	src += 2;
	// Declared here (not first) so VC5 gives line the dead fsp parameter slot, as stock does.
	uint16 line = 0;
	while (cnt) {
		// Byte pitch: stock multiplies line by fsPitch and adds fsSPtr.
		uint16* dst = (uint16*)((uint8*)fsp->fsSPtr + line * fsp->fsPitch);
		uint16 ctrl = *(uint16*)src;
		ctrl >>= 12;
		ctrl &= 0xc;
		if (ctrl == 0xc) {
			uint16 wrd = *(uint16*)src;
			src += 2;
			wrd = (65536 - wrd);
			line += wrd;
		}
		else if (ctrl == 0x4) {
			return;
		}
		else {
			bool16 mflag = false;
			uint16 mfval;
			if (ctrl == 0x8) {
				mfval = DoScreenConversion(fsp, *(uint16*)src);
				src += 2;
				mflag = true;
			}
			uint16 mcnt = *(uint16*)src;
			src += 2;
			while (mcnt) {
				dst += *src++;
				uint16 cpy = *src++;
				if (cpy & 0x80) {
					// Read straight from the source: a uint16 temp makes VC5 split the low bits with a byte move.
					uint16 wrd = ((*(uint16*)src & 0xffe0) << 1) | (*(uint16*)src & 0x1f);
					src += 2;
					cpy = (256 - cpy);
					while (cpy) {
						*dst++ = DoScreenConversion(fsp, wrd);
						cpy--;
					}
				}
				else {
					while (cpy) {
						uint16 wrd = ((*(uint16*)src & 0xffe0) << 1) | (*(uint16*)src & 0x1f);
						src += 2;
						*dst++ = DoScreenConversion(fsp, wrd);
						cpy--;
					}
				}
				mcnt--;
			}
			if (mflag) *(uint8*)dst = (uint8)mfval;
			line++;
			cnt--;
		}
	}
}

/*
// return;
// <shared internal> (see: <LegoRR.exe @00484f50>)
__inline void Gods98::FlicDeltaWordHiColorFlic(Flic* fsp) { return; }
*/

// <LegoRR.exe @00485030>

bool32 __cdecl Gods98::Flic_DeltaWord(Flic* fsp)
{
	void __cdecl vcm_00484c90(Flic* fsp); // FlicDeltaWordHiColorDZ (folded into 0x484f50)

	if (fsp->fsHeader.depth == 8) {
		if (fsp->fsDisplayMode == FlicMode::FLICMODE_BYTEPERPIXEL) {
			File_ErrorFile((char*)fsp); // FlicDeltaWordBytePerPixel (folded)
		}
		if (fsp->fsDisplayMode == FlicMode::FLICMODE_HICOLOR) {
			FlicDeltaWordHiColor(fsp);
			return true;
		}
	}
	else if (fsp->fsHeader.depth == 16) {
		if (fsp->fsHeader.magic == 0x1234) {
			vcm_00484c90(fsp);
			return true;
		}
		if (fsp->fsHeader.magic == 0xaf43) {
			FlicDeltaWordHiColorFlic32k(fsp);
			return true;
		}
		File_ErrorFile((char*)fsp); // FlicDeltaWordHiColorFlic (folded)
	}
	return true;
}

// <LegoRR.exe @004850c0>
uint16 __cdecl Gods98::getFlicCol(uint8 n, const Flic* fsp)
{

	const uint16* ctab = fsp->fsPalette64k;

	uint16 ret = ctab[n];

	return ret;
}

// (shared) "AnimClone_IsLws__Flic_GetWidth"
// THIS FUNCTION MUST BE HOOKED ON AN INDIVIDUAL BASIS
// There are 5 calls made to this:
//  type:Flic (Flic_GetWidth)  -> FUN_004120e0  <@004120f7>
//                                      Panel_Draw  <@0045ab17>
//                                      Pointer_DrawPointer  <@0045cfc8>
//  type:FlocksData (Flocks_???)     -> LegoObject_Flocks_UpdateObject  <@0044bfc3>
//  type:AnimClone (AnimClone_IsLws) -> Container_FormatPartName  <@00473f60>
// <called @004120f7, 0045ab17, 0045cfc8>
// <LegoRR.exe @004897d0>
uint32 __cdecl Gods98::Flic_GetWidth(const Flic* fsp)
{
	log_firstcall();

	return static_cast<uint32>(fsp->fsXsize);
}

// <LegoRR.exe @004850e0>
uint32 __cdecl Gods98::Flic_GetHeight(const Flic* fsp)
{

	return static_cast<uint32>(fsp->fsYsize);
}

#pragma endregion
