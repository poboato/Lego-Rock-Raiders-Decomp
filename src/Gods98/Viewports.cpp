// Viewports.cpp : 
//

#include "../platform/d3drm.h"

#include "DirectDraw.h"
#include "Errors.h"
#include "Maths.h"
#include "Memory.h"
#include "Dxbug.h"
#include "Graphics.h"
#include "Containers.h"
#include "Mesh.h"

#include "Viewports.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @0076ace0>
__declspec(selectany) Viewport_Globs viewportGlobs = { 0 };
}

Gods98::Viewport_ListSet Gods98::viewportListSet = Gods98::Viewport_ListSet(Gods98::viewportGlobs);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00476d50>
void __cdecl Gods98::Viewport_Initialise(void)
{
	log_firstcall();

	log_firstcall();

	for (uint32 loop = 0; loop < VIEWPORT_MAXLISTS; loop++) {
		viewportGlobs.listSet[loop] = nullptr;
	}
	viewportGlobs.freeList = nullptr;
	viewportGlobs.listCount = 0;

	viewportGlobs.flags = Viewport_GlobFlags::VIEWPORT_GLOB_FLAG_INITIALISED;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Viewport_Shutdown(void)
{
	log_firstcall();

	Viewport_RemoveAll();

	for (uint32 loop = 0; loop < VIEWPORT_MAXLISTS; loop++) {
		if (viewportGlobs.listSet[loop]) Gods98::Mem_Free(viewportGlobs.listSet[loop]);
	}
	viewportGlobs.freeList = nullptr;

	viewportGlobs.flags = Viewport_GlobFlags::VIEWPORT_GLOB_FLAG_NONE;
}

// <LegoRR.exe @00476dc0>

Gods98::Viewport* __cdecl Gods98::Viewport_Create(real32 xPos, real32 yPos, real32 width, real32 height, Container* camera)
{
	uint32 devWidth;
	uint32 devHeight;
	sint32 actXPos;
	sint32 actYPos;
	uint32 actWidth;
	uint32 actHeight;

	devWidth = lpDevice()->GetWidth();
	devHeight = lpDevice()->GetHeight();

	actXPos = (sint32)(xPos * devWidth);
	actYPos = (sint32)(yPos * devHeight);
	actWidth = (uint32)(width * devWidth);
	actHeight = (uint32)(height * devHeight);

	return Viewport_CreatePixel(actXPos, actYPos, actWidth, actHeight, camera);
}

// <LegoRR.exe @00476e50>

Gods98::Viewport* __cdecl Gods98::Viewport_CreatePixel(sint32 xPos, sint32 yPos, uint32 width, uint32 height, Container* camera)
{
	uint32 devWidth  = lpDevice()->GetWidth();
	uint32 devHeight = lpDevice()->GetHeight();

	if (xPos < 0) xPos += devWidth;
	if (yPos < 0) yPos += devHeight;

	if (xPos + width > devWidth || yPos + height > devHeight) {
		Error_Warn(true, "Invalid sizes provided to Viewport_CreatePixel()");
		return nullptr;
	}

	if (viewportGlobs.freeList == nullptr)
		Viewport_AddList();

	Viewport* newViewport = viewportGlobs.freeList;
	viewportGlobs.freeList = newViewport->nextFree;
	newViewport->nextFree = nullptr;

	if (lpD3DRM()->CreateViewport(lpDevice(), camera->masterFrame, xPos, yPos, width, height, &newViewport->lpVP) == D3DRM_OK) {
		newViewport->lpVP->SetAppData((DWORD)newViewport);
		newViewport->smoothFOV = 0.0f;
		return newViewport;
	}
	else Error_Warn(true, "CreateViewport() call failed");

	return nullptr;
}

// <LegoRR.exe @00476f10>
void __cdecl Gods98::Viewport_GetSize(Viewport* vp, OPTIONAL OUT uint32* width, OPTIONAL OUT uint32* height)
{

	Viewport_CheckInit();

	Error_Fatal(!vp, "NULL passed as viewport to Viewport_Configure()");

	if (width)  *width  = vp->lpVP->GetWidth();
	if (height) *height = vp->lpVP->GetHeight();
}

// <LegoRR.exe @00476f50>
void __cdecl Gods98::Viewport_SetCamera(Viewport* vp, Container* cont)
{

	Viewport_CheckInit();

	Error_Fatal(!vp||!cont, "NULL passed as viewport or container to Viewport_SetCamera()");

	// Does it matter that a non-camera container can be used as a camera????

	if (vp->lpVP->SetCamera(cont->masterFrame) == D3DRM_OK) {

	}
	else Error_Warn(true, "Cannot set container as camera");
}

// <LegoRR.exe @00476f70>
Gods98::Container* __cdecl Gods98::Viewport_GetCamera(Viewport* vp)
{

	Container* camera = nullptr;

	Viewport_CheckInit();

	Error_Fatal(!vp, "NULL passed as viewport or container to Viewport_SetCamera()");

	// Does it matter that a non-camera container can be used as a camera????

	IDirect3DRMFrame3* frame;
	if (vp->lpVP->GetCamera(&frame) == D3DRM_OK) {
		Container_AppData* appData = (Container_AppData*)frame->GetAppData();
		if (appData) camera = appData->ownerContainer;
		frame->Release();
	}
	else Error_Warn(true, "Cannot set container as camera");

	return camera;
}

// <LegoRR.exe @00476fb0>
void __cdecl Gods98::Viewport_SetBackClip(Viewport* vp, real32 dist)
{

	Viewport_CheckInit();

	if (vp->lpVP->SetBack(dist) == D3DRM_OK) {

	}
	else Error_Warn(true, "Cannot set back clipping plane distance");
}

// <LegoRR.exe @00476fd0>
real32 __cdecl Gods98::Viewport_GetBackClip(Viewport* vp)
{
	Viewport_CheckInit();

	return vp->lpVP->GetBack();
}

// <LegoRR.exe @00476ff0>
real32 __cdecl Gods98::Viewport_GetFrontClip(Viewport* vp)
{

	Viewport_CheckInit();

	return vp->lpVP->GetFront();
}

// <LegoRR.exe @00477010>

void __cdecl Gods98::Viewport_Clear(Viewport* vp, bool32 full)
{

	Viewport_CheckInit();

	if (full) {
		IDirect3DRMFrame3* scene = Viewport_GetScene(vp);
		D3DCOLOR colour = 0;

		Area2F area;
		area.x = (real32)vp->lpVP->GetX();
		area.y = (real32)vp->lpVP->GetY();
		area.width = (real32)(uint32)vp->lpVP->GetWidth();
		area.height = (real32)(uint32)vp->lpVP->GetHeight();

		if (scene) colour = scene->GetSceneBackground();

		{
		D3DRECT rect;
		rect.x1 = (sint32)area.x;
		rect.y1 = (sint32)area.y;
		rect.x2 = (sint32)(area.x + area.width);
		rect.y2 = (sint32)(area.y + area.height);

		IDirect3DViewport* view1;
		IDirect3DViewport3* view3;
		((HRESULT (__stdcall*)(IDirect3DRMViewport2*, IDirect3DViewport**))(*(void***)vp->lpVP)[38])(vp->lpVP, &view1);
		view1->QueryInterface(IID_IDirect3DViewport3, (void**)&view3);
		view1->Release();

		view3->Clear2(1, &rect, D3DCLEAR_ZBUFFER|D3DCLEAR_TARGET, colour, 1.0f, 0);
		view3->Release();
		}
	}
	else {
		vp->lpVP->Clear(D3DRMCLEAR_ALL);
	}
}

// <LegoRR.exe @00477150>

void __cdecl Gods98::Viewport_Render(Viewport* vp, Container* root, real32 delta)
{
	HRESULT r;

	vp->rendering = true;

	if (0.0f != vp->smoothFOV) {

		real32 coef, fov = vp->lpVP->GetField();

		coef = 4.0f * (1.0f / delta);
		fov *= coef;
		fov += vp->smoothFOV;
		fov *= 1.0f / (1.0f + coef);

		vp->lpVP->SetField(fov);
		if (fov == vp->smoothFOV) vp->smoothFOV = 0.0f;
	}

	if ((r = vp->lpVP->Render(root->masterFrame)) == D3DRM_OK) {

		Mesh_PostRenderAll(vp);

	}
	else {
#line 286 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
		CHKRM(r);
	}

	vp->rendering = false;
}
#line 332 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
// <LegoRR.exe @00477220>

void __cdecl Gods98::Viewport_Remove(Viewport* dead)
{

	dead->nextFree = viewportGlobs.freeList;
	viewportGlobs.freeList = dead;
	dead->lpVP->Release();
#line 348 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
}
#line 363 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
// (Field of View, FOV)
// <LegoRR.exe @00477240>
void __cdecl Gods98::Viewport_SmoothSetField(Viewport* vp, real32 fov)
{

	vp->smoothFOV = fov;
}

// (Field of View, FOV)
// <LegoRR.exe @00477250>
void __cdecl Gods98::Viewport_SetField(Viewport* vp, real32 fov)
{

	Viewport_CheckInit();
	Error_Fatal(!vp, "NULL passed to Viewport_SetField()");

	vp->lpVP->SetField(fov);
	vp->smoothFOV = 0.0f;
}

// <LegoRR.exe @00477270>
real32 __cdecl Gods98::Viewport_GetField(Viewport* vp)
{

	Viewport_CheckInit();
	Error_Fatal(!vp, "NULL passed to Viewport_GetField()");

	return vp->lpVP->GetField();
}

// <LegoRR.exe @00477290>

void __cdecl Gods98::Viewport_InverseTransform(Viewport* vp, OUT Vector3F* dest, const Vector4F* src)
{

	vp->lpVP->InverseTransform(reinterpret_cast<D3DVECTOR*>(dest),
							   reinterpret_cast<D3DRMVECTOR4D*>(const_cast<Vector4F*>(src)));
#line 415 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
}
#line 437 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
// <LegoRR.exe @004772b0>
void __cdecl Gods98::Viewport_Transform(Viewport* vp, OUT Vector4F* dest, const Vector3F* src)
{
	log_firstcall();

	Viewport_CheckInit();
	Error_Fatal(!vp, "NULL passed to Viewport_Transform()");
	
	vp->lpVP->Transform(reinterpret_cast<D3DRMVECTOR4D*>(dest),
						reinterpret_cast<D3DVECTOR*>(const_cast<Vector3F*>(src)));

	// Restore scaled screen coordinates.
	dest->x /= Main_RenderScale();
	dest->y /= Main_RenderScale();
}

// <LegoRR.exe @004772d0>
Point2F* __cdecl Gods98::Viewport_WorldToScreen(Viewport* vp, OUT Point2F* screen, const Vector3F* world)
{
	log_firstcall();

	Vector4F v4d;
#line 461 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
	vp->lpVP->Transform((D3DRMVECTOR4D*)&v4d, (D3DVECTOR*)world);
#line 465 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
	screen->x = v4d.x / v4d.w;
	screen->y = v4d.y / v4d.w;

	return screen;
}

// <LegoRR.exe @00477310>

IDirect3DRMFrame3* __cdecl Gods98::Viewport_GetScene(Viewport* vp)
{
	IDirect3DRMFrame3* camera = nullptr;
	IDirect3DRMFrame3* scene = nullptr;

	((HRESULT (__stdcall*)(IDirect3DRMViewport2*, IDirect3DRMFrame3**))(*(void***)vp->lpVP)[25])(vp->lpVP, &camera);
	if (camera) {
		camera->Release();
		camera->GetScene(&scene);
		scene->Release();
	}

	return scene;
}
#line 506 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
// <LegoRR.exe @00477370>

void __cdecl Gods98::Viewport_AddList(void)
{
	Viewport* list;
	uint32 loop, count;

	count = 0x00000001 << viewportGlobs.listCount;

	if ((list = viewportGlobs.listSet[viewportGlobs.listCount] = (Viewport*)Mem_Alloc(sizeof(Viewport) * count)) != nullptr) {

		viewportGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = viewportGlobs.freeList;
		viewportGlobs.freeList = list;
	}
}
#line 535 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
// <LegoRR.exe @004773e0>

void __cdecl Gods98::Viewport_RemoveAll(void)
{
	uint32 list, count, loop;
	Viewport* item;

	for (list = 0; list < viewportGlobs.listCount; list++) {
		if (viewportGlobs.listSet[list]) {
			count = 0x00000001 << list;
			for (loop = 0; loop < count; loop++) {
				if (item = &viewportGlobs.listSet[list][loop]) {
					if (item->nextFree == item) {
						item->lpVP->Release();
					}
				}
			}
		}
	}
}
#line 566 "C:\\Dev\\SourceSafe\\gods98_dx6\\gods98\\src\\Viewports.c"
#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @0076ad6c>
__declspec(selectany) char unused_0076ad6c[20] = { 0 };
}
