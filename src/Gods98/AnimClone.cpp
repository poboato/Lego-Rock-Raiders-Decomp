// AnimClone.cpp : 
//

#include "../platform/d3drm.h"

#include "Errors.h"
#include "Memory.h"
#include "Graphics.h"	// accessor: lpD3DRM()
#include "Containers.h"		// debug macro: Container_NoteCreation(o)
#include "Lws.h"
#include "Mesh.h"

#include "AnimClone.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00489520>

Gods98::AnimClone* __cdecl Gods98::AnimClone_Register(IDirect3DRMAnimationSet2* animSet, IDirect3DRMFrame3* root, uint32 frameCount)
{
	AnimClone* orig = (AnimClone*)Mem_Alloc(sizeof(AnimClone));

	orig->clonedFrom = nullptr;
	orig->animSet = animSet;
	orig->scene = nullptr;
	orig->lws = false;

	orig->root = root;
	((ULONG (__stdcall*)(IDirect3DRMFrame3*))(*(void***)orig->root)[1])(orig->root);
	orig->partCount = 0;
	orig->frameCount = frameCount;

	AnimClone_WalkTree(root, 0, AnimClone_FrameCountCallback, &orig->partCount);
	orig->partArray = (IDirect3DRMFrame3**)Mem_Alloc(sizeof(IDirect3DRMFrame3*) * orig->partCount);

	AnimClone data;
	data.partArray = orig->partArray;
	data.partCount = 0;
	AnimClone_WalkTree(root, 0, AnimClone_SetupFrameArrayCallback, &data);

	return orig;
}

// <LegoRR.exe @004895c0>

Gods98::AnimClone* __cdecl Gods98::AnimClone_RegisterLws(Lws_Info* scene, IDirect3DRMFrame3* root, uint32 frameCount)
{
	AnimClone* orig = (AnimClone*)Mem_Alloc(sizeof(AnimClone));

	orig->clonedFrom = nullptr;
	orig->animSet = nullptr;
	orig->scene = scene;
	orig->lws = true;

	orig->root = root;
	((ULONG (__stdcall*)(IDirect3DRMFrame3*))(*(void***)orig->root)[1])(orig->root);
	orig->partCount = 0;
	orig->frameCount = frameCount;

	AnimClone_WalkTree(root, 0, AnimClone_FrameCountCallback, &orig->partCount);
	orig->partArray = (IDirect3DRMFrame3**)Mem_Alloc(sizeof(IDirect3DRMFrame3*) * orig->partCount);

	AnimClone data;
	data.partArray = orig->partArray;
	data.partCount = 0;
	AnimClone_WalkTree(root, 0, AnimClone_SetupFrameArrayCallback, &data);

	return orig;
}

// <LegoRR.exe @00489660>
Gods98::AnimClone* __cdecl Gods98::AnimClone_Make(AnimClone* orig, IDirect3DRMFrame3* parent, OPTIONAL OUT uint32* frameCount)
{
	AnimClone data;
	AnimClone* clone = (AnimClone*)Mem_Alloc(sizeof(AnimClone));

	// Setup from the first frame...
	if (orig->lws) {
//		Lws_SetTime(orig->scene, 0.0f);
		*clone = *orig;
		clone->scene = Lws_Clone(orig->scene, parent);
		clone->clonedFrom = nullptr;
		if (frameCount) *frameCount = orig->frameCount;

	}
	else {
		std::memset(clone, 0, sizeof(AnimClone));
		orig->animSet->SetTime(0.0f);
		clone->animSet = nullptr;

		clone->clonedFrom = orig;
		lpD3DRM()->CreateFrame(parent, &clone->root);
		Container_NoteCreation(clone->root);
		clone->partArray = (IDirect3DRMFrame3**)Mem_Alloc(sizeof(IDirect3DRMFrame3*) * orig->partCount);

		AnimClone_CreateCopy(orig->root, clone->root, orig->lws);
		clone->partCount = orig->partCount;
		if (frameCount) *frameCount = orig->frameCount;

		data.partArray = clone->partArray;
		data.partCount = 0;
		AnimClone_WalkTree(clone->root, 0, AnimClone_SetupFrameArrayCallback, &data);

	}

	return clone;
}

// <LegoRR.exe @00489750>
void __cdecl Gods98::AnimClone_Remove(AnimClone* dead)
{
	if (dead) {
		if (dead->clonedFrom == nullptr) {
			if (dead->lws) {
				Lws_Free(dead->scene);
			}
			else {
				dead->animSet->Release();
				dead->root->Release();
			}
		}

		if (!dead->lws) {
			for (uint32 loop = 0; loop < dead->partCount; loop++) {
				dead->partArray[loop]->Release();
			}
			Mem_Free(dead->partArray);
		}

		Mem_Free(dead);
	}
}

// <LegoRR.exe @004897e0>
void __cdecl Gods98::AnimClone_SetTime(AnimClone* clone, real32 time, OPTIONAL const real32* oldTime)
{
	AnimClone* orig = clone->clonedFrom;

	if (orig) {
		// Set time on the original animation then copy the all of the transformations to the clone...
		if (orig->lws) Lws_SetTime(orig->scene, time);
		else orig->animSet->SetTime(time);

		for (uint32 loop = 0; loop < clone->partCount; loop++) {

			IDirect3DRMFrame3* parent;
			Matrix4F mat;

			orig->partArray[loop]->GetParent(&parent);
			orig->partArray[loop]->GetTransform(parent, mat.m);
			parent->Release();
			clone->partArray[loop]->AddTransform(D3DRMCOMBINE_REPLACE, mat.m);
		}

		// Restore the original animations' time if required...
		if (oldTime) {
			if (orig->lws) Lws_SetTime(orig->scene, *oldTime);
			else orig->animSet->SetTime(*oldTime);
		}

	}
	else {
		// 'clone' is actually the original...
		if (clone->lws) Lws_SetTime(clone->scene, time);
		else clone->animSet->SetTime(time);

	}
}

// <LegoRR.exe @004898e0>
bool32 __cdecl Gods98::AnimClone_FrameCountCallback(IDirect3DRMFrame3* frame, void* data)
{
	// Count the total number of frames within a given hierachy...

	uint32* count = (uint32*)data;
	(*count)++;
	return false;		// Don't exit loop...
}

// <LegoRR.exe @004898f0>
bool32 __cdecl Gods98::AnimClone_SetupFrameArrayCallback(IDirect3DRMFrame3* frame, void* p)
{
	// Build the hierarchy into a table by building an array of pointers to each frame...

	AnimClone* data = (AnimClone*)p;
	data->partArray[data->partCount++] = frame;
	return false;
}

// <LegoRR.exe @00489910>
bool32 __cdecl Gods98::AnimClone_WalkTree(IDirect3DRMFrame3* frame, uint32 level,
										  AnimClone_WalkTreeCallback callback, void* data)
{
	bool32 finished = false;
	HRESULT r;

	if (callback(frame, data)) return true;

	IDirect3DRMFrameArray* children;
	if (frame->GetChildren(&children) == D3DRM_OK) {

		uint32 count = children->GetSize();
		for (uint32 loop = 0; loop < count; loop++) {

			IDirect3DRMFrame3* child;
			IDirect3DRMFrame* child1;

			children->GetElement(loop, &child1);
			child1->QueryInterface(Idl::IID_IDirect3DRMFrame3, (void**)&child);
			child1->Release();

			if (AnimClone_WalkTree(child, level + 1, callback, data)) {
				finished = true;
				r = child->Release();
				break;
			}

			r = child->Release();
		}
		r = children->Release();
	}

	return finished;
}

// <LegoRR.exe @004899f0>

void __cdecl Gods98::AnimClone_CreateCopy(IDirect3DRMFrame3* orig, IDirect3DRMFrame3* clone, bool32 lws)
{
	// The original calls through the COM vtables explicitly (C-style lpVtbl calls).
	typedef HRESULT (__stdcall* GetNameFn)(IDirect3DRMFrame3*, DWORD*, char*);
	typedef HRESULT (__stdcall* SetNameFn)(IDirect3DRMFrame3*, const char*);
	typedef HRESULT (__stdcall* GetParentFn)(IDirect3DRMFrame3*, IDirect3DRMFrame3**);
	typedef HRESULT (__stdcall* GetTransformFn)(IDirect3DRMFrame3*, IDirect3DRMFrame3*, D3DRMMATRIX4D);
	typedef HRESULT (__stdcall* AddTransformFn)(IDirect3DRMFrame3*, D3DRMCOMBINETYPE, D3DRMMATRIX4D);
	typedef HRESULT (__stdcall* GetChildrenFn)(IDirect3DRMFrame3*, IDirect3DRMFrameArray**);

	// Link in the visuals...
	if (lws) AnimClone_CloneLwsMesh(orig, clone);
	else AnimClone_ReferenceVisuals(orig, clone);

	// Copy the frame name...
	DWORD length;
	((GetNameFn)(*(void***)orig)[9])(orig, &length, nullptr);
	if (length) {
		char* name = (char*)Mem_Alloc(length);
		((GetNameFn)(*(void***)orig)[9])(orig, &length, name);
		((SetNameFn)(*(void***)clone)[8])(clone, name);
		Mem_Free(name);
	}

	IDirect3DRMFrame3* parent;
	Matrix4F mat;

	// Copy the transformation...
	((GetParentFn)(*(void***)orig)[23])(orig, &parent);
	((GetTransformFn)(*(void***)orig)[29])(orig, parent, mat.m);
	parent->Release();
	((AddTransformFn)(*(void***)clone)[14])(clone, D3DRMCOMBINE_REPLACE, mat.m);

	// Do exactly the same for each child of the frame...
	IDirect3DRMFrameArray* children;
	if (((GetChildrenFn)(*(void***)orig)[19])(orig, &children) == D3DRM_OK) {

		uint32 count = children->GetSize();
		for (uint32 loop = 0; loop < count; loop++) {

			IDirect3DRMFrame3* newFrame;
			IDirect3DRMFrame3* childFrame;
			IDirect3DRMFrame* child1;

			children->GetElement(loop, &child1);
			child1->QueryInterface(Idl::IID_IDirect3DRMFrame3, (void**)&childFrame);
			child1->Release();

			// All 'childFrame' are children of 'orig' thus all 'newFrame' should be chilren of 'clone'
			lpD3DRM()->CreateFrame(clone, &newFrame);
			Container_NoteCreation(newFrame);

			AnimClone_CreateCopy(childFrame, newFrame, lws);

			newFrame->Release();
			childFrame->Release();
		}
		children->Release();
	}
}

// <LegoRR.exe @00489b30>

void __cdecl Gods98::AnimClone_CloneLwsMesh(IDirect3DRMFrame3* orig, IDirect3DRMFrame3* clone)
{
	IUnknown* iunknown[ANIMCLONE_MAXVISUALS];
	IDirect3DRMUserVisual* uv;
	DWORD count;

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, DWORD*, IUnknown**))(*(void***)orig)[32])(orig, &count, nullptr);
	if (count) {
		((HRESULT (__stdcall*)(IDirect3DRMFrame3*, DWORD*, IUnknown**))(*(void***)orig)[32])(orig, &count, iunknown);

		for (uint32 loop = 0; loop < count; loop++) {
			if (((HRESULT (__stdcall*)(IUnknown*, REFIID, void**))(*(void***)iunknown[loop])[0])(iunknown[loop], Idl::IID_IDirect3DRMUserVisual, (void**)&uv) == D3DRM_OK) {
				Mesh* mesh = (Mesh*)((DWORD (__stdcall*)(IDirect3DRMUserVisual*))(*(void***)uv)[7])(uv);
				Mesh_Clone(mesh, clone);
			}
		}
	}
}

// <LegoRR.exe @00489bc0>

void __cdecl Gods98::AnimClone_ReferenceVisuals(IDirect3DRMFrame3* orig, IDirect3DRMFrame3* clone)
{
	IDirect3DRMVisual* visuals[ANIMCLONE_MAXVISUALS];
	DWORD count;

	((HRESULT (__stdcall*)(IDirect3DRMFrame3*, DWORD*, IUnknown**))(*(void***)orig)[32])(orig, &count, nullptr);
	if (count) {
		((HRESULT (__stdcall*)(IDirect3DRMFrame3*, DWORD*, IUnknown**))(*(void***)orig)[32])(orig, &count, (IUnknown**)visuals);

		for (uint32 loop = 0; loop < count; loop++) {
			((HRESULT (__stdcall*)(IDirect3DRMFrame3*, IUnknown*))(*(void***)clone)[18])(clone, (IUnknown*)visuals[loop]);
		}
	}
}

#pragma endregion
