// Animation.cpp : Definitions file for the C++ G98CAnimation implementation and C wrapper.
//

#include "../platform/timeapi.h"
#include "../platform/vfw.h"

#include "Bmp.h"
#include "DirectDraw.h"
#include "Draw.h"
#include "Errors.h"
#include "Files.h"
#include "Main.h"

#include "Animation.hpp"
#include "Animation.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00533998>
__declspec(selectany) Animation_Globs animationGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Class Functions
 **********************************************************************************/

#pragma region G98CSurface class definition

// <LegoRR.exe @0047e480>
/// COMPILER-GENERATED: MSVC scalar deleting destructor of `virtual ~G98CSurface()`;
/// the C++ compiler emits it from the class definition, so it has no hand-written body.
// G98CSurface* Gods98::G98CSurface::deletor(uint8 flag)
// {
// 	this->~G98CSurface();
// 	if (flag & 0x1) {
// 		std::free(this);
// 		// (FUN_0045ddb0(void* ptr))
// 		//game::LevelStruct3C_Free_Unwind((LevelStruct_3c *)this) /*<LegoRR.exe @0045ddb0>*/;
// 	}
// 	return this;
// }

// <LegoRR.exe: no separate copy>
Gods98::G98CSurface::~G98CSurface()
{
	IDirectDrawSurface4** surf = &this->m_surf;
	if (*surf != nullptr) {
		(*surf)->Release();
		*surf = nullptr;
	}
	IDirectDrawPalette** palette = &this->m_palette;
	if (*palette != nullptr) {
		(*palette)->Release();
		*palette = nullptr;
	}
}

// <LegoRR.exe: no separate copy>
Gods98::G98CSurface::G98CSurface(sint32 width, sint32 height, sint32 bpp, bool vram, bool fullScreen /*unused*/)
	: m_clipper(nullptr), m_surf(nullptr), m_squashToEdge(false), m_15bit(false)
{
	//this->vftable = &G98CSurface___vftable /*<LegoRR.exe @0049f9a0>*/;
	this->m_surfaceInited = false;
	this->PreInit(fullScreen);
	if (this->Init(width, height, bpp, vram))
		m_surfaceInited = true;
}

// <LegoRR.exe: no separate copy>
bool Gods98::G98CSurface::Init(sint32 width, sint32 height, sint32 bpp, bool vram)
{
	this->m_desc.dwFlags |=
		(width  == 0 ? 0 : DDSD_WIDTH)  | 
		(height == 0 ? 0 : DDSD_HEIGHT) | 
		 DDSD_CAPS;

	this->m_bpp = bpp;
	if (width  != 0) this->m_desc.dwWidth  = width;
	if (height != 0) this->m_desc.dwHeight = height;
	if (!width && !height) {
		// We want the whole front buffer if no size specced.
		this->m_desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
	}
	else {
		this->m_desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
		if (vram)
			this->m_desc.ddsCaps.dwCaps |= DDSCAPS_VIDEOMEMORY;
		else
			this->m_desc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
	}

	if (bpp != 0) {
		this->m_desc.dwFlags |= DDSD_PIXELFORMAT;
		this->m_desc.ddpfPixelFormat.dwSize = sizeof(this->m_desc.ddpfPixelFormat);
		this->m_desc.ddpfPixelFormat.dwRGBBitCount = (bpp == 15) ? 16 : bpp;
		if (bpp == 24) { // 24-bpp
			this->m_desc.ddpfPixelFormat.dwRBitMask = 0xff0000;
			this->m_desc.ddpfPixelFormat.dwGBitMask = 0x00ff00;
			this->m_desc.ddpfPixelFormat.dwBBitMask = 0x0000ff;
			this->m_desc.ddpfPixelFormat.dwFlags = DDPF_RGB;
		}
		else if (bpp == 16) { // 16-bpp (proper)
			this->m_desc.ddpfPixelFormat.dwRBitMask = 0xf800; // 0b1111100000000000
			this->m_desc.ddpfPixelFormat.dwGBitMask = 0x07e0; // 0b0000011111100000
			this->m_desc.ddpfPixelFormat.dwBBitMask = 0x001f; // 0b0000000000011111
			this->m_desc.ddpfPixelFormat.dwFlags = DDPF_RGB;
		}
		else if (bpp == 15) { // 15-bpp (treated as 16-bpp)
			this->m_desc.ddpfPixelFormat.dwRBitMask = 0x7c00; // 0b0111110000000000
			this->m_desc.ddpfPixelFormat.dwGBitMask = 0x03e0; // 0b0000001111100000
			this->m_desc.ddpfPixelFormat.dwBBitMask = 0x001f; // 0b0000000000011111
			this->m_desc.ddpfPixelFormat.dwFlags = DDPF_RGB;
		}
		else if (bpp == 8) { // 8-bpp (indexed)
			this->m_desc.ddpfPixelFormat.dwRBitMask = 0xff0000;		// I Doubt that the masks are valid 
			this->m_desc.ddpfPixelFormat.dwGBitMask = 0x00ff00;		// but wont seem to work otherwise - DDI
			this->m_desc.ddpfPixelFormat.dwBBitMask = 0x0000ff;
			this->m_desc.ddpfPixelFormat.dwFlags = DDPF_PALETTEINDEXED8 | DDPF_RGB;
		}
	}

	if (animationGlobs.ddraw->CreateSurface(&m_desc, &m_surf, nullptr) == DD_OK) {
		// Last thing is to lock the surface and get its info.
		this->Lock();
		this->Unlock();

		if (this->m_desc.ddpfPixelFormat.dwRGBBitCount == 8) {

			PALETTEENTRY palette[256]; // filled by loop below

			for (uint32 i = 0; i < 256; i++) {
				palette[i].peRed   = 0;
				palette[i].peGreen = 0;
				palette[i].peBlue  = 0;
				palette[i].peFlags = 0;
			}
			if (animationGlobs.ddraw->CreatePalette(DDPCAPS_8BIT, palette, &this->m_palette, nullptr) != DD_OK) {
				return false;
			}
			if (this->m_surf->SetPalette(this->m_palette) != DD_OK) {
				return false;
			}
		}

		if (this->m_desc.ddpfPixelFormat.dwRGBBitCount == 16) {

			// Count number of bits to check if we're actually using 15-bpp handling.
			//  (when surface considers it as 16-bpp)

			uint32 maskCount = CountMaskBits(this->m_desc.ddpfPixelFormat.dwGBitMask);
			maskCount += CountMaskBits(this->m_desc.ddpfPixelFormat.dwBBitMask);
			maskCount += CountMaskBits(this->m_desc.ddpfPixelFormat.dwRBitMask);

			if (maskCount == 15) this->m_15bit = true;
		}
		return true;
	}
	else {
		return false;
	}
}

// <LegoRR.exe: no separate copy>
void Gods98::G98CSurface::PreInit(bool fullScreen /*unused*/)
{
	if (!animationGlobs.ddraw) {

		///////////////////////
		// ROB THROW AN ERROR - must have ddraw
		///////////////////////

	}
	else {
		///////////////////////
		//
		// ROB - I AddRef ddraw and remove it in destructor
		//
		///////////////////////

	}

	std::memset(&this->m_desc, 0, sizeof(DDSURFACEDESC2));
	this->m_desc.dwSize = sizeof(DDSURFACEDESC2);
	this->m_surf = nullptr;
	this->m_palette = nullptr;
	this->m_surfaceLocked = false;
	this->m_colourKeyed = false;
}

// <LegoRR.exe: no separate copy>
uint32 Gods98::G98CSurface::Width() const
{
	return this->m_desc.dwWidth;
}

// <LegoRR.exe: no separate copy>
uint32 Gods98::G98CSurface::Height() const
{
	return this->m_desc.dwHeight;
}

// <LegoRR.exe: no separate copy>
bool Gods98::G98CSurface::Lock()
{
	if (!this->m_surfaceLocked) {
		std::memset(&this->m_desc, 0, sizeof(DDSURFACEDESC2));
		this->m_desc.dwSize = sizeof(DDSURFACEDESC2);
		if (this->m_surf->Lock(nullptr, &m_desc, DDLOCK_WAIT|DDLOCK_NOSYSLOCK, nullptr) == DD_OK) {
			this->m_surfaceLocked = true;
			return true;
		}
	} 
	return false;
}

// <LegoRR.exe: no separate copy>
bool Gods98::G98CSurface::Unlock()
{
	if (this->m_surfaceLocked) {
		if (this->m_surf->Unlock(nullptr) == DD_OK) {
			this->m_surfaceLocked = false;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe: no separate copy>
sint32 Gods98::G98CSurface::CountMaskBits(uint32 mask) const
{

	sint32 count = 0;
	uint32 i = 0;
	do {
		if ((mask & (1 << i)) != 0) {
			count++;
		}
		i++;
	} while (i < 32);
	return count;

}

#pragma endregion

#pragma region G98CAnimation class definition

// <LegoRR.exe: no separate copy>

Gods98::G98CAnimation::G98CAnimation(const char* fName)
	: m_colourKeySet(false), m_init(false), m_movieSurf(nullptr)
{
	const char* name = File_VerifyFilename(fName);
	m_decompressFn = nullptr;
	m_aviStream = nullptr;
	std::memset(&m_aviStreamInfo, 0, sizeof(m_aviStreamInfo));

	m_movieRect.top    = 0;
	m_movieRect.bottom = 0;
	m_movieRect.left   = 0;
	m_movieRect.right  = 0;

	if (!animationGlobs.g98NoAvis) {
		if (S_OK == legacy::AVIStreamOpenFromFileA(&m_aviStream, name, streamtypeVIDEO, 0, OF_READ, nullptr)) {
			if (m_decompressFn = legacy::AVIStreamGetFrameOpen(m_aviStream, (BITMAPINFOHEADER*)AVIGETFRAMEF_BESTDISPLAYFMT)) {
				if (S_OK == legacy::AVIStreamInfoA(m_aviStream, &m_aviStreamInfo, sizeof(AVISTREAMINFOA))) {
					m_startTime = ((real32)::timeGetTime()) / 1000.0f;
					m_init = true;
					m_currFrame = 0;
					m_movieRect.top    = m_aviStreamInfo.rcFrame.top;
					m_movieRect.bottom = m_aviStreamInfo.rcFrame.bottom;
					m_movieRect.left   = m_aviStreamInfo.rcFrame.left;
					m_movieRect.right  = m_aviStreamInfo.rcFrame.right;
					m_movieSurf = new G98CSurface(m_movieRect.right - m_movieRect.left, m_movieRect.bottom - m_movieRect.top, 0);
				}
			}
		}
	}
}

// <LegoRR.exe @0047e9a0>
/// COMPILER-GENERATED: MSVC scalar deleting destructor of `virtual ~G98CAnimation()`;
/// the C++ compiler emits it from the class definition, so it has no hand-written body.
// G98CAnimation* Gods98::G98CAnimation::deletor(uint8 flag)
// {
// 	this->~G98CAnimation();
// 	if (flag & 0x1) {
// 		std::free(this);
// 		// (FUN_0045ddb0(void* ptr))
// 		//game::LevelStruct3C_Free_Unwind((LevelStruct_3c *)this) /*<LegoRR.exe @0045ddb0>*/;
// 	}
// 	return this;
// }

// <LegoRR.exe: no separate copy>
Gods98::G98CAnimation::~G98CAnimation()
{
	//this->vftable = &G98CAnimation___vftable /*<LegoRR.exe @0049f9b0>*/;

	if (!animationGlobs.g98NoAvis) {
		if (m_aviStream) legacy::AVIStreamRelease(m_aviStream);
		if (m_movieSurf) delete m_movieSurf;
	}
}

// <LegoRR.exe: no separate copy>

/// Original: copies a 15/16-bit frame onto the movie surface, flipped vertically (the two depth branches are duplicates).
void Gods98::G98CAnimation::BMICopy(const BITMAPINFO* bmi)
{
	G98CSurfaceLock lock(this->m_movieSurf);
	const uint8* src = (const uint8*)bmi + *(const sint32*)bmi;
	uint16* dst = (uint16*)lock.Data();
	sint32 width = this->m_movieRect.right - this->m_movieRect.left;
	sint32 height = this->m_movieRect.bottom - this->m_movieRect.top;
	sint32 stride = this->m_movieSurf->Pitch() / 2;

	if (this->m_movieSurf->Bpp() == 15) {
		const uint16* srcRow = (const uint16*)src + (height - 1) * stride;
		for (sint32 y = 0; y < height; y++) {
			std::memcpy(dst, srcRow, width * 2);
			// `<< 1` on a byte step keeps the src and dst steps as two separate values (stock spills both)
			srcRow = (const uint16*)((const uint8*)srcRow - (stride << 1));
			dst += stride;
		}
	}
	else if (this->m_movieSurf->Bpp() == 16) {
		const uint16* srcRow = (const uint16*)src + (height - 1) * stride;
		for (sint32 y = 0; y < height; y++) {
			std::memcpy(dst, srcRow, width * 2);
			// `<< 1` on a byte step keeps the src and dst steps as two separate values (stock spills both)
			srcRow = (const uint16*)((const uint8*)srcRow - (stride << 1));
			dst += stride;
		}
	}
}

// <LegoRR.exe: no separate copy>
bool Gods98::G98CAnimation::Update()
{
	/// FIXME: never modified, true is always returned (same in LegoRR and Gods98)
	HRESULT r = S_OK;

	if (!this->m_init) return false;

	if (animationGlobs.g98NoAvis) return false;

	/// Get the pointer to the bitmap info
    BITMAPINFO* pbmi;
    if (pbmi = (BITMAPINFO*)legacy::AVIStreamGetFrame(this->m_decompressFn, this->m_currFrame)) {

		// Copy the frame to the surface
		this->BMICopy(pbmi);
//		G98CRect<sint32> r(destRect.left, destRect.top, destRect.right - destRect.left, destRect.bottom - destRect.top);
//		m_dest->Copy(0, m_movieSurf, &r);

		// Update to the next frame - do it here so that we can check the frame number to see if we have overrun
		this->m_currTime		   = ((real32)::timeGetTime()) / 1000.0f; // milliseconds (uint) -> seconds (float)
		real32 fElapsedTime = this->m_currTime - this->m_startTime;
		this->m_aviTimeScale	   = ((real32)this->m_aviStreamInfo.dwRate) / this->m_aviStreamInfo.dwScale;
		this->m_currFrame		   = (uint32) (fElapsedTime * this->m_aviTimeScale);

	}

	return (r == S_OK);// ? true : false;
}

// <LegoRR.exe: no separate copy>
uint32 Gods98::G98CAnimation::Length() const
{
	//sint32 len = 0; // (kept -but commented out- in-case this idiotically breaks things)
	if (animationGlobs.g98NoAvis) return 0;
	return (uint32)this->m_aviStreamInfo.dwLength;
}

// <LegoRR.exe: no separate copy>
void Gods98::G98CAnimation::SetTime(uint32 time)
{
	if (animationGlobs.g98NoAvis) return;

	// Adjust the curr frame and start time so that the following frames time correctly.
	this->m_currFrame = time;
	this->m_currTime = ((real32)::timeGetTime()) / 1000.0f; // milliseconds (uint) -> seconds (float)
	this->m_startTime = this->m_currTime - ((real32)this->m_currFrame / this->m_aviTimeScale);
}

// <LegoRR.exe: no separate copy>
uint32 Gods98::G98CAnimation::GetTime() const
{
	sint32 time = this->m_currFrame;
	if (animationGlobs.g98NoAvis) return 0;
	return (uint32)time;
}

#pragma endregion

/**********************************************************************************
 ******** C Functions
 **********************************************************************************/

#pragma region C Functions

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Animation_Initialise(IDirectDraw4* directDraw)
{

	animationGlobs.ddraw = directDraw;
	legacy::AVIFileInit();
}

// <LegoRR.exe @0047ec90>
Gods98::Animation_t* __cdecl Gods98::Animation_Load(const char* fName)
{
	log_firstcall();

	G98CAnimation* animation = new G98CAnimation(fName);

	return (Animation_t*)animation;
}

// <LegoRR.exe @0047ecf0>
bool32 __cdecl Gods98::Animation_Update(Animation_t* anim)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	return animation->Update();
}

// <LegoRR.exe @0047ed00>

void __cdecl Gods98::Animation_BlitToBackBuffer(Animation_t* anim, const Rect2I* destRect)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	if (animation->IsOk()) {
		IDirectDrawSurface4* src = animation->GetSurface();
		IDirectDrawSurface4* dst = _noinline_DirectDraw_bSurf();
		dst->Blt(reinterpret_cast<RECT*>(const_cast<Rect2I*>(destRect)), src, nullptr, DDBLT_WAIT, nullptr);
	}

}

// Sets the animation time in frame units.
// <LegoRR.exe @0047ed40>
void __cdecl Gods98::Animation_SetTime(Animation_t* anim, uint32 time)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	animation->SetTime(time);
}

// Gets the animation time in frame units.
// <LegoRR.exe @0047ed50>
uint32 __cdecl Gods98::Animation_GetTime(const Animation_t* anim)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	return animation->GetTime();
}

// Gets the animation length in frame units.
// <LegoRR.exe @0047ed60>
uint32 __cdecl Gods98::Animation_GetLength(const Animation_t* anim)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	return animation->Length();
}

// <LegoRR.exe @0047ed70>
void __cdecl Gods98::Animation_Free(Animation_t* anim)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	/// DIFFERENCE: Gods98 source does not null-check this, maybe this is a C++ deletor behavior(?)
	if (animation) delete animation;
}

// <LegoRR.exe @0047ed80>
bool32 __cdecl Gods98::Animation_IsOk(const Animation_t* anim)
{

	G98CAnimation* animation = (G98CAnimation*)anim;

	return animation->IsOk();
}

#pragma endregion
