// Animation.hpp : Header file for the C++ G98CAnimation implementation.
//

#pragma once

#include "../platform/windows.h"
#include "../platform/ddraw.h"
#include "../platform/vfw.h"

#include "../common.h"
#include "geometry.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Classes
 **********************************************************************************/

#pragma region Classes

/// PRIVATE:
class G98CSurface // no CObject inheritance
{
public:
	// /*00,4*/ vftable;
	/*04,4*/ IDirectDrawClipper* m_clipper; // (unused)
	/*08,1*/ bool m_surfaceLocked;
	///*09,3*/ uint8 reserved1[3];
	/*0c,4*/ sint32 m_bpp;
	/*10,4*/ IDirectDrawPalette* m_palette;
	/*14,1*/ bool m_colourKeyed; // (unused)
	/*15,1*/ bool m_squashToEdge; // (unused)
	/*16,1*/ bool m_15bit;
	/*17,1*/ bool m_surfaceInited;
	/*18,4*/ IDirectDrawSurface4* m_surf;
	/*1c,7c*/ DDSURFACEDESC2 m_desc;
	/*98*/

	// <LegoRR.exe: address not established>
	// G98CSurface* deletor(unsigned char flag);
	// <LegoRR.exe: address not established>
	virtual ~G98CSurface();
	// <LegoRR.exe: address not established>
	G98CSurface(sint32 width, sint32 height, sint32 bpp, bool vram = false, bool fullScreen = false /*unused*/);

private:
	// <LegoRR.exe: address not established>
	bool Init(sint32 width, sint32 height, sint32 bpp, bool vram);
	// <LegoRR.exe: address not established>
	void PreInit(bool fullScreen = false /*unused*/);
public:
	// Virtual functions, possibly extending from some unseen base class, never used.
	// <LegoRR.exe: address not established>
	virtual uint32 Width() const;
	// <LegoRR.exe: address not established>
	virtual uint32 Height() const;
//private:
	// <LegoRR.exe: address not established>
	bool Lock();
	// <LegoRR.exe: address not established>
	bool Unlock();
	/// LEGACY: Use DirectDraw_CountMaskBits.
	// <LegoRR.exe: address not established>
	sint32 CountMaskBits(uint32 mask) const;

public:
	// <inlined>
	void* Data() const { return this->m_desc.lpSurface; }			// Only sutiable when lock taken thus access through G98CSurfaceLock

	// <missing>
	//uint32 CountMaskBitShift(uint32 mask) const;

	// <inlined>
	IDirectDrawSurface4* GetSurface() { return this->m_surf; }

	// <inlined>
	bool IsLocked() const { return this->m_surfaceLocked; }

	// <inlined>
	sint32 Pitch() const { return this->m_desc.lPitch; }

	// <inlined>
	sint32 Bpp() const {
		if (this->m_15bit) return 15;
		else return (sint32)this->m_desc.ddpfPixelFormat.dwRGBBitCount;
	}
};
assert_sizeof_at(G98CSurface, 0x98, 92);

/// PRIVATE:
class G98CSurfaceLock {
//private:
public:

	// (no vftable)
	/*0,4*/ bool m_lockHeld;
	/*4,4*/ G98CSurface* m_surf;
	/*8*/

public:

	// <inlined>
	G98CSurfaceLock(G98CSurface* surf)
	{
		this->m_surf = surf;
		this->m_lockHeld = false;
		if (!this->m_surf->IsLocked())
			if (this->m_surf->Lock()) this->m_lockHeld = true;
	}

	// <inlined>
	~G98CSurfaceLock()
	{
		if (this->m_lockHeld) this->m_surf->Unlock();
	}
	
	// <inlined>
	void* Data() const
	{ 
		return this->m_surf->Data();
	}

	// <inlined>
	bool IsLocked() const { return this->m_lockHeld; }
};
assert_sizeof_at(G98CSurfaceLock, 0x8, 131);

/// PRIVATE:
class G98CAnimation //: public CObject  // there's no need to include this inheritance in decompilation
{
public:
	// /*00,4*/ vftable;
	/*04,4*/ IAVIStream* m_aviStream;
	/*08,4*/ IGetFrame* m_decompressFn;
	/*0c,8c*/ AVISTREAMINFOA m_aviStreamInfo;
	/*98,1*/ bool m_colourKeySet; // (unused)
	/*99,1*/ bool m_init;
	///*9a,2*/ uint16 reserved1;
	/*9c,10*/ Rect2I m_movieRect;
	/*ac,4*/ real32 m_startTime;
	/*b0,4*/ real32 m_currTime;
	/*b4,4*/ real32 m_aviTimeScale;
	/*b8,4*/ uint32 m_currFrame;
	/*bc,4*/ uint32 m_length;
	/*c0,4*/ G98CSurface* m_movieSurf;
	/*c4*/

	// <LegoRR.exe: address not established>
	G98CAnimation(const char* fName);
	// <LegoRR.exe: address not established>
	// G98CAnimation* deletor(unsigned char flag);
	// <LegoRR.exe: address not established>
	virtual ~G98CAnimation();

private:
	// <LegoRR.exe: address not established>
	void BMICopy(const BITMAPINFO* bmi);

public:
	// <LegoRR.exe: address not established>
	bool Update();
	// <LegoRR.exe: address not established>
	uint32 Length() const;
	// <LegoRR.exe: address not established>
	void SetTime(uint32 time);
	// <LegoRR.exe: address not established>
	uint32 GetTime() const;

	// <missing>
	IDirectDrawSurface4* GetSurface() { return this->m_movieSurf->GetSurface(); }

	// <missing>
	const Rect2I* GetRect() const { return &this->m_movieRect; }

	// <missing>
	bool IsOk() const { return this->m_init; }

	// <missing>
	//void SetColourKey();
};
assert_sizeof_at(G98CAnimation, 0xc4, 188);

#pragma endregion

} /* namespace Gods98 */
