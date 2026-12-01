// Graphics.cpp : 
//

#include "../platform/windows.h"
#include "../platform/d3drm.h"		// <d3drmwin.h>
#include "../platform/timeapi.h"
#include "../../../resources/resource.h"

#include "geometry.h"

#include "Sound.h"
#include "Animation.h"
#include "Config.h"
#include "Errors.h"
#include "Files.h"
#include "Memory.h"
#include "Utils.h"
#include "DirectDraw.h"
#include "Draw.h"
#include "Fonts.h"
#include "Images.h"
#include "Input.h"
#include "Dxbug.h"
#include "Registry.h"
#include "Init.h"

#include "Main.h"

#include "Graphics.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

Gods98::Graphics_Globs Gods98::graphicsGlobs = { 0 };

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

/*bool32 Gods98::Graphics_IsDither(void)
{
	return graphicsGlobs.dither;
}*/

/*bool32 Gods98::Graphics_IsLinearFilter(void)
{
	return graphicsGlobs.linearFilter;
}*/

/*bool32 Gods98::Graphics_IsMIPMap(void)
{
	return graphicsGlobs.mipMap;
}*/

/*bool32 Gods98::Graphics_IsMIPMapLinear(void)
{
	return graphicsGlobs.mipMapLinear;
}*/

/*bool32 Gods98::Graphics_IsBlendTransparency(void)
{
	return graphicsGlobs.blendTransparency;
}*/

/*bool32 Gods98::Graphics_IsSortTransparency(void)
{
	return graphicsGlobs.sortTransparency;
}*/

/*Gods98::Graphics_Quality Gods98::Graphics_GetRenderQuality(void)
{
	return graphicsGlobs.renderQuality;
}*/

// <LegoRR.exe @00477bd0>
void __cdecl Gods98::Graphics_DisableTextureManagement(void)
{

	if (!(mainGlobs.flags & MainFlags::MAIN_FLAG_FORCETEXTUREMANAGEMENT)) {
		mainGlobs.flags |= MainFlags::MAIN_FLAG_DONTMANAGETEXTURES;
	}
}

// <LegoRR.exe @00477f80>
uint32 __cdecl Gods98::Graphics_GetWindowsBitDepth(void)
{

	return ::GetDeviceCaps(::GetDC(Main_hWnd()), BITSPIXEL);
}

// <LegoRR.exe @00477fa0>
void __cdecl Gods98::Graphics_Finalise3D(void)
{
	log_firstcall();

	if (!(mainGlobs.flags & MainFlags::MAIN_FLAG_UPDATED)) {

		IDirect3DRMDevice3* device = mainGlobs.device;
		(*((void (__stdcall**)(IDirect3DRMDevice3*))(*(unsigned long**)device + 0x0E)))(device);

		mainGlobs.flags |= MainFlags::MAIN_FLAG_UPDATED;
	}
}

// <LegoRR.exe @004781d0>

bool32 __cdecl Gods98::Graphics_SetupDirect3D(const Graphics_Device* dev, IDirectDraw* ddraw1, IDirectDrawSurface4* backSurf, bool32 doubleBuffered)
{
	HRESULT r;
	IDirect3DRM* lpD3DRM1;
	IDirectDrawSurface* surf1;
	IDirect3DDevice2* imdev2;

	GUID* guid = nullptr;
	if (dev) {
		guid = const_cast<GUID*>(&dev->guid);
		if (dev->flags & Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_VIDEOTEXTURE)
			mainGlobs.flags |= MainFlags::MAIN_FLAG_VIDEOTEXTURE;
	}

	if (!(mainGlobs.flags & MainFlags::MAIN_FLAG_FORCEVERTEXFOG) &&
		(dev->flags & Graphics_DeviceFlags::GRAPHICS_DEVICE_FLAG_HARDWARE))
	{
		Graphics_SetFogMethod(D3DRMFOGMETHOD_TABLE);
	} else {
		Graphics_SetFogMethod(D3DRMFOGMETHOD_VERTEX);
	}

	if (::Direct3DRMCreate(&lpD3DRM1) == D3DRM_OK) {
		if (lpD3DRM1->QueryInterface(Idl::IID_IDirect3DRM3, (void**)&mainGlobs.lpD3DRM) == D3DRM_OK) {

			backSurf->QueryInterface(IID_IDirectDrawSurface, (void**)&surf1);

			if ((r = mainGlobs.lpD3DRM->CreateDeviceFromSurface(guid, ddraw1, surf1, 0, &mainGlobs.device)) == D3DRM_OK) {

				mainGlobs.device->GetDirect3DDevice2(&imdev2);
				imdev2->QueryInterface(IID_IDirect3DDevice3, (void**)&mainGlobs.imDevice);
				imdev2->Release();

				if (doubleBuffered) mainGlobs.device->SetBufferCount(2);
				return true;

			} else {
#line 568 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Main.c"
				CHKDD(r);
				Error_Warn(true, "Unable to create Device");
			}
		} else Error_Warn(true, "Failed query for IID_IDirect3DRM3");
	} else Error_Warn(true, "Unable to create lpD3DRM1");

#line 576 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Main.c"
	CHKRM(r);

	return false;
}
#line 666 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Main.c"
// <LegoRR.exe @00478330>

void __cdecl Gods98::Graphics_Setup3D(Graphics_Quality renderQuality, bool32 dither, bool32 linearFilter, bool32 mipMap,
									  bool32 mipMapLinear, bool32 blendTransparency, bool32 sortTransparency)
{
	D3DRMRENDERQUALITY quality = D3DRMRENDER_WIREFRAME;
	if (renderQuality == Graphics_Quality::Wireframe) quality = D3DRMRENDER_WIREFRAME;
	if (renderQuality == Graphics_Quality::Flat) quality = D3DRMRENDER_FLAT;
	if (renderQuality == Graphics_Quality::UnlitFlat) quality = D3DRMRENDER_UNLITFLAT;
	if (renderQuality == Graphics_Quality::Gouraud) quality = D3DRMRENDER_GOURAUD;

	D3DRMTEXTUREQUALITY textureMode;
	if (linearFilter) {
		if (mipMap) {
			if (!mipMapLinear)
				textureMode = D3DRMTEXTURE_MIPLINEAR;
			else
				textureMode = D3DRMTEXTURE_LINEARMIPLINEAR;

			mainGlobs.flags |= MainFlags::MAIN_FLAG_MIPMAPENABLED;
		}
		else {
			textureMode = D3DRMTEXTURE_LINEAR;
		}
	}
	else {
		textureMode = D3DRMTEXTURE_NEAREST;
	}

	if (mainGlobs.device) {
		mainGlobs.device->SetDither(dither);
		mainGlobs.device->SetQuality(quality);
		mainGlobs.device->SetTextureQuality(textureMode);
	}
}
#line 765 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Main.c"

// <LegoRR.exe @004788d0>
void __cdecl Gods98::Graphics_ChangeRenderState(D3DRENDERSTATETYPE dwRenderStateType, uint32 dwRenderState)
{

	Error_Fatal(dwRenderStateType >= GRAPHICS_MAXRENDERSTATES, "RenderState type is out of range");

	DWORD currValue;
	Graphics_StateChangeData* data = &mainGlobs.renderStateData[dwRenderStateType];
	HRESULT r = mainGlobs.imDevice->GetRenderState(dwRenderStateType, &currValue);
	Error_FatalF(r != D3D_OK, "Failed to GetRenderState(%i)", dwRenderStateType);

	if (currValue != dwRenderState) {

//		if( D3D_OK ==
		mainGlobs.imDevice->SetRenderState(dwRenderStateType, dwRenderState);
			// )
		{
			if (data->changed) {
				if (data->origValue == currValue) data->changed = false;
			}
			else {
				data->origValue = currValue;
				data->changed = true;
			}

		}
	}
}

/// NOTE: newer engine version has argument: BOOL force, but LegoRR DOES NOT have this argument.
///        (it's possible this argument has been inlined, as it negates calling the entire function body.)
// <LegoRR.exe @00478940>
void __cdecl Gods98::Graphics_RestoreStates(void)
{

	// NEW GODS98: BOOL force argument
	//if (force) {
	for (uint32 loop = 0; loop < GRAPHICS_MAXRENDERSTATES; loop++) {
		Graphics_StateChangeData* data = &mainGlobs.renderStateData[loop];
		if (data->changed) {
			mainGlobs.imDevice->SetRenderState((D3DRENDERSTATETYPE)loop, data->origValue);
			data->changed = false;
		}
	}
	//}
}

#pragma endregion
