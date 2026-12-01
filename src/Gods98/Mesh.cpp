// Mesh.cpp : 
//

#include "../platform/d3drm.h"

#include "Containers.h"
#include "Lwt.h"
#include "Viewports.h"
#include "Errors.h"
#include "Files.h"
#include "Maths.h"
#include "Memory.h"
#include "Utils.h"
#include "Graphics.h"

#include "Mesh.h"

#define RELEASE(x) { if (x != nullptr) {x->Release(); x = nullptr;} }

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @005343c0>
Mesh_Globs meshGlobs;
}

Gods98::Mesh_ListSet Gods98::meshListSet = Gods98::Mesh_ListSet(Gods98::meshGlobs);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004805b0>
bool32 __cdecl Gods98::Mesh_Initialise(const char* sharedTextureDir)
{
	// These two lines conflict with each other.
	// Mesh_ClearPostRenderList only does something if postRenderMeshList is non-null.
	meshGlobs.postRenderMeshList = nullptr;
	Mesh_ClearPostRenderList();

	if (sharedTextureDir) {
		uint32 len = std::strlen(sharedTextureDir);
		if (sharedTextureDir[len-1] != '\\') len++; // Add room for trailing backslash
		meshGlobs.sharedTextureDir = (char*)Mem_Alloc(len+1); // +1 for null terminator
		std::strcpy(meshGlobs.sharedTextureDir, sharedTextureDir);
		meshGlobs.sharedTextureDir[len-1] = '\\';
		meshGlobs.sharedTextureDir[len] = '\0';
	}

	Mesh** listSlot = meshGlobs.listSet;
	for (int clearCount = 0x14; clearCount != 0; clearCount = clearCount - 1) {
		*listSlot = (Mesh*)0x0;
		listSlot = listSlot + 1;
	}
	meshGlobs.freeList = (Mesh*)0x0;
	meshGlobs.listCount = 0;

	Mesh_CreateGlobalMaterial();

	return true;
}

// <LegoRR.exe @00480650>

bool32 __cdecl Gods98::Mesh_CreateGlobalMaterial(void)
{
	D3DMATERIAL material = {
		sizeof(D3DMATERIAL),
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		/// OLD GODS98: Ambient set to 0.0f for RGBA
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		//{ 1.0f, 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		0.0f,
		0,
		0,
	};

	IDirect3D3* imd3d;
	((HRESULT (__stdcall*)(IDirect3DDevice3*, IDirect3D3**))(*(void***)lpIMDevice())[11])(lpIMDevice(), &imd3d);

	if (imd3d->CreateMaterial(&meshGlobs.imMat, nullptr) != D3D_OK) {
		Error_Warn(true, "Cannot 'CreateMaterial'.");
		RELEASE(imd3d);

		return false;
	}

	if (meshGlobs.imMat->GetHandle(lpIMDevice(), &meshGlobs.matHandle) != D3D_OK) {
		Error_Warn(true, "Cannot 'GetHandle' for material.");
		RELEASE(imd3d);

		return false;
	}

	//SET UP ANY MATERIAL AS DEFAULT
	Mesh_SetMaterial(&material);

	RELEASE(imd3d);

	return true;
}

// <LegoRR.exe @00480780>
bool32 __cdecl Gods98::Mesh_SetMaterial(D3DMATERIAL* newMaterial)
{

	if (meshGlobs.imMat->SetMaterial(newMaterial) != D3D_OK) {
		Error_Warn(true, "Cannot 'SetMaterial'.");

		return false;
	}

	return true;
}

// <LegoRR.exe @004807a0>

Gods98::Mesh* __cdecl Gods98::Mesh_ObtainFromList(void)
{
	if (meshGlobs.freeList == nullptr) Mesh_AddList();

	Mesh* newMesh = meshGlobs.freeList;
	meshGlobs.freeList = newMesh->nextFree;
	std::memset(newMesh, 0, sizeof(Mesh));
	newMesh->nextFree = newMesh;

	return newMesh;
}

// <LegoRR.exe @004807d0>
void __cdecl Gods98::Mesh_ReturnToList(Mesh* dead)
{

	dead->nextFree = meshGlobs.freeList;
	meshGlobs.freeList = dead;

}

// <LegoRR.exe @004807f0>

void __cdecl Gods98::Mesh_AddList(void)
{
	Mesh* list;
	uint32 loop, count;

	count = 0x00000001 << meshGlobs.listCount;

	if ((list = meshGlobs.listSet[meshGlobs.listCount] = (Mesh*)Mem_Alloc(sizeof(Mesh) * count)) != nullptr) {

		meshGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = meshGlobs.freeList;
		meshGlobs.freeList = list;
	}
}

// <LegoRR.exe @00480870>

Gods98::Mesh* __cdecl Gods98::Mesh_CreateOnFrame(IDirect3DRMFrame3* frame, MeshRenderCallback renderFunc,
												 Mesh_RenderFlags renderFlags, void* data, Mesh_Type type)
{
	Mesh* mesh = Mesh_ObtainFromList();
	Container_GetRoot();

	mainGlobs.lpD3DRM->CreateUserVisual(Mesh_RenderCallback, mesh, &mesh->uv);
	frame->AddVisual((IUnknown*)mesh->uv);
	mesh->uv->SetAppData((DWORD)mesh);

	mesh->frameCreatedOn = frame;
	mesh->renderDesc.renderCallback = renderFunc;
	mesh->renderDesc.renderCallbackData = data;
	mesh->renderDesc.renderFlags = renderFlags;

	if (type == Mesh_Type::PostEffect) {
		mesh->flags |= MeshFlags::MESH_FLAG_POSTEFFECT;
	}
	else if (type == Mesh_Type::LightWaveObject) {
		mesh->flags |= MeshFlags::MESH_FLAG_LWO;
	}
	mesh->numOfRefs = 1;
	return mesh;
}

// <LegoRR.exe @00480900>

Gods98::Mesh* __cdecl Gods98::Mesh_Clone(Gods98::Mesh* mesh, IDirect3DRMFrame3* frame)
{
	Mesh* newMesh = Mesh_ObtainFromList();
	uint32 g;

	if (mesh->clonedFrom) mesh = mesh->clonedFrom;

	*newMesh = *mesh;
	newMesh->clonedFrom = mesh;
	newMesh->listSize = newMesh->groupCount;
	newMesh->groupList = (Mesh_Group*)Mem_Alloc(newMesh->groupCount * sizeof(Mesh_Group));
	std::memcpy(newMesh->groupList, mesh->groupList, newMesh->groupCount * sizeof(Mesh_Group));

	for (g = 0; g < newMesh->groupCount; g++) {
		Mesh_CreateGroupMaterial(newMesh, g);
		Mesh_SetGroupMaterial(newMesh, g, &mesh->groupList[g].material);
	}

	lpD3DRM()->CreateUserVisual(Mesh_RenderCallback, newMesh, &newMesh->uv);
	frame->AddVisual(newMesh->uv);
	newMesh->uv->SetAppData((DWORD)newMesh);
	newMesh->frameCreatedOn = frame;

	mesh->numOfRefs++;
	mesh->flags = (MeshFlags)(mesh->flags | 0x200000);
	newMesh->numOfRefs = 0;

	return newMesh;
}

// <LegoRR.exe @004809e0>
Gods98::Mesh* __cdecl Gods98::Mesh_Load(const char* fname, IDirect3DRMFrame3* frame, bool32 noTextures)
{
	char path[FILE_MAXPATH];

	std::strcpy(path, fname);

	char* t;
	for (char* s = t = path; *s != '\0'; s++) {

		if (*s == '\\') t = s;
	}
	t[(t!=path ? 1 : 0)] = '\0'; // Remove final backslash to get directory name.

	APPOBJ* lightWaveObject;
	if (LoadAppObj(fname, &lightWaveObject, false)) {
		Mesh* mesh = Mesh_CreateOnFrame(frame, nullptr, Mesh_RenderFlags::MESH_RENDERFLAGS_LWOALPHA, nullptr, Mesh_Type::LightWaveObject);
		Mesh_ParseLWO(path, mesh, lightWaveObject, noTextures);
		FreeLWOB(lightWaveObject);

		return mesh;
	}

	return nullptr;
}

// <LegoRR.exe @00480ac0>
bool32 __cdecl Gods98::Mesh_ParseLWO(const char* basePath, Mesh* mesh, APPOBJ* lightWaveObject, bool32 noTextures)
{
	const uint32 faceDataQuad[] = { 0, 1, 2, 0, 2, 3 };
	// Gods98 is C: loop counters and temporaries are declared once at the top. Their
	// scope changes VC5's stack-slot packing (the stock frame needs them shared).
	uint32 face, vertex, loop;
	uint32 vertexIndex;
	Vector3F pos[3];
	uint32 group;
	Mesh_RenderFlags newFlags;

	// UNUSED:
	//real32 textCoords[][2] = {
	//	{ 0, 1 }, { 0, 0 }, { 1, 0 }, { 1, 1 }
	//};

	Vector3F* surfVertices;
	Vector3F** surfVerticesNorm;
	uint32* surfVertexCount;
	uint32* surfVertexRef;
	uint32* surfFaceData;
	uint32* surfFaceDataCount;
	Vector3F* faceNorm;
	Vector3F* vertexNorm;

	Point2F* vertexUVs = nullptr;
	Point2F* surfTextCoords;
	uint32 size = (lightWaveObject->aoSize.lwVertCount * 2);
	uint32 fDSize = (lightWaveObject->aoSize.lwPolyCount * 6);
//	bool32 first = true;
	uint32 surfArraySize, surfFDArraySize;

	Error_Fatal(!lightWaveObject->aoSize.lwSurfaceCount, "LightWave object must contain at least one surface.");

#define MESH_MAXPOLYSPERVETEX		20

	//GET TEXTURE AND TEXTURE COORDINATES FOR VERTICES IF UVIEW FILE EXISTS
	//NEED TO CALL THIS FIRST BECAUSE THE LIGHTWAVE STRUCTURE MAY BE ALTERED
	if (lightWaveObject->aoFileUV) {
		vertexUVs = (Point2F*)Mem_Alloc(sizeof(Point2F) * size * MESH_MAXPOLYSPERVETEX);
		Mesh_UViewMesh(lightWaveObject, vertexUVs);
		Error_Fatal(size * MESH_MAXPOLYSPERVETEX < lightWaveObject->aoSize.lwVertCount, "MESH_MAXPOLYSPERVETEX too small");

		size = (lightWaveObject->aoSize.lwVertCount * 2);
		surfTextCoords = (Point2F*)Mem_Alloc(sizeof(Point2F) * lightWaveObject->aoSize.lwSurfaceCount * size);
	}
	else {
		surfTextCoords = (Point2F*)Mem_Alloc(sizeof(Point2F) * size);
	}

	//ALLOCATE MEMORY FOR OBJECT
	surfArraySize = (lightWaveObject->aoSize.lwSurfaceCount * size);

	surfVertices      =  (Vector3F*)Mem_Alloc(sizeof(Vector3F) * surfArraySize);
	surfVerticesNorm  = (Vector3F**)Mem_Alloc(sizeof(Vector3F*) * surfArraySize); // yes, sizeof(pointer), not sizeof(Vector3F)
	surfVertexCount   =    (uint32*)Mem_Alloc(sizeof(uint32) * lightWaveObject->aoSize.lwSurfaceCount);
	surfVertexRef     =    (uint32*)Mem_Alloc(sizeof(uint32) * surfArraySize);
	surfFaceData      =    (uint32*)Mem_Alloc(sizeof(uint32) * (lightWaveObject->aoSize.lwSurfaceCount * fDSize));
	surfFaceDataCount =    (uint32*)Mem_Alloc(sizeof(uint32) * lightWaveObject->aoSize.lwSurfaceCount);
	faceNorm          =  (Vector3F*)Mem_Alloc(sizeof(Vector3F) * lightWaveObject->aoSize.lwPolyCount);
	vertexNorm        =  (Vector3F*)Mem_Alloc(sizeof(Vector3F) * size);

	std::memset(surfVertexCount,   0, sizeof(uint32) * lightWaveObject->aoSize.lwSurfaceCount);
	// Although memset is assigning -1 as a byte (0xff), it still creates an identical uint32 of -1 (0xffffffff)
	std::memset(surfVertexRef,    -1, sizeof(uint32) * surfArraySize);
	std::memset(surfFaceDataCount, 0, sizeof(uint32) * lightWaveObject->aoSize.lwSurfaceCount);
	std::memset(vertexNorm,        0, sizeof(Vector3F) * size);

	mesh->lightWaveSurf = (Mesh_LightWave_Surface*)Mem_Alloc(sizeof(Mesh_LightWave_Surface) * lightWaveObject->aoSize.lwSurfaceCount);
	std::memset(mesh->lightWaveSurf, 0, sizeof(Mesh_LightWave_Surface) * lightWaveObject->aoSize.lwSurfaceCount);

	//STORE FACE NORMALS FOR GOURAUD SHADING - ASSUMES ALL POLYS ARE PLANAR
	for (face = 0; face < lightWaveObject->aoSize.lwPolyCount; face++) {

		for (vertex = 0; vertex < 3; vertex++) {
			vertexIndex = lightWaveObject->aoPoly[face].plyData[vertex] * 3;

			pos[vertex].x = lightWaveObject->aoVerts[vertexIndex];
			pos[vertex].y = lightWaveObject->aoVerts[vertexIndex + 1];
			pos[vertex].z = lightWaveObject->aoVerts[vertexIndex + 2];

		}
		Maths_PlaneNormal(&faceNorm[face], &pos[0], &pos[1], &pos[2]);
	}

//	//GET TEXTURE AND TEXTURE COORDINATES FOR VERTICES IF UVIEW FILE EXISTS
//	if (lightWaveObject->aoFileUV) {
//		vertexUVs      = (Point2F*)Mem_Alloc(sizeof(Point2F) * size);
//		surfTextCoords = (Point2F*)Mem_Alloc(sizeof(Point2F) * (lightWaveObject->aoSize.lwSurfaceCount * size));
//
//		Mesh_UViewMesh(lightWaveObject, vertexUVs);
//	}
//	else {
//		surfTextCoords = (Point2F*)Mem_Alloc(sizeof(Point2F) * size);
//	}

	//READ SURFACE INFORMATION
	Mesh_GetSurfInfo(basePath, lightWaveObject, mesh->lightWaveSurf, noTextures);

	//READ VERTEX INFORMATION
	for (face = 0; face < lightWaveObject->aoSize.lwPolyCount; face++) {

		surfArraySize = lightWaveObject->aoPoly[face].plySurface * size;
		surfFDArraySize = lightWaveObject->aoPoly[face].plySurface * fDSize;

		if (lightWaveObject->aoPoly[face].plyCount == 3) {
			for (vertex = 0; vertex < 3; vertex++) {
				vertexIndex = lightWaveObject->aoPoly[face].plyData[vertex] * 3;

				if (surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[vertex]] == -1) {

					//STORE NEW VERTEX IN SURFACE LIST
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].x
						= lightWaveObject->aoVerts[vertexIndex];
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].y
						= lightWaveObject->aoVerts[vertexIndex + 1];
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].z
						= lightWaveObject->aoVerts[vertexIndex + 2];

					if (lightWaveObject->aoFileUV) {
						surfTextCoords[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]]
							= vertexUVs[lightWaveObject->aoPoly[face].plyData[vertex]];
					}

//					if (first) {
//						mesh->boundingBox.min = surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ];
//						mesh->boundingBox.max = surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ];
//						first = false;
//					}
//					else {
//						Mesh_UpdateBoundingBox(&mesh->boundingBox, &surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ]);
//					}

					//ADD VERTEX FACE NORMAL TO CURRENT VERTEX NORMAL
					Maths_Vector3DAdd(&vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]],
									  &vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]],
									  &faceNorm[face]);
					Maths_Vector3DNormalise(&vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]]);
					surfVerticesNorm[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]]
						= &vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]];

					//STORE NEW VERTEX IN FACE DATA
					surfFaceData[surfFDArraySize + surfFaceDataCount[lightWaveObject->aoPoly[face].plySurface]++]
						= surfVertexCount[lightWaveObject->aoPoly[face].plySurface];

					//STORE NEW VERTEX REFERENCE IN VERTEX LIST
					surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[vertex]]
						= surfVertexCount[lightWaveObject->aoPoly[face].plySurface]++;

				}
				else {
					//ADD VERTEX FACE NORMAL TO CURRENT VERTEX NORMAL
					Maths_Vector3DAdd(&vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]],
									  &vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]],
									  &faceNorm[face]);
					Maths_Vector3DNormalise(&vertexNorm[lightWaveObject->aoPoly[face].plyData[vertex]]);

					//GET VERTEX REFERENCE AND COPY TO FACE DATA
					surfFaceData[surfFDArraySize + surfFaceDataCount[lightWaveObject->aoPoly[face].plySurface]++]
						= surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[vertex]];

				}

			}

		}
//		else if (lightWaveObject->aoPoly[face].plyCount == 4) {
		else {
			Error_Warn(((lightWaveObject->aoPoly[face].plyCount != 4) && (lightWaveObject->aoPoly[face].plyCount != 3)),
					   "Mesh contains polys which are not triples or quads.");

			surfArraySize = lightWaveObject->aoPoly[face].plySurface * size;

			for (vertex = 0; vertex < 6; vertex++) {

				if (surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]] == -1) {

					vertexIndex = lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]] * 3;

					//STORE NEW VERTEX IN SURFACE LIST
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].x
						= lightWaveObject->aoVerts[vertexIndex];
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].y
						= lightWaveObject->aoVerts[vertexIndex + 1];
					surfVertices[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]].z
						= lightWaveObject->aoVerts[vertexIndex + 2];

					if (lightWaveObject->aoFileUV) {
						surfTextCoords[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]] = vertexUVs[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]];
					}

//					if (first) {
//						mesh->boundingBox.min = surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ];
//						mesh->boundingBox.max = surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ];
//						first = false;
//					}
//					else {
//						Mesh_UpdateBoundingBox( &mesh->boundingBox, &surfVertices[ (surfArraySize) + surfVertexCount[lightWaveObject->aoPoly[face].plySurface] ] );
//					}

					//ADD VERTEX FACE NORMAL TO CURRENT VERTEX NORMAL
					Maths_Vector3DAdd(&vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]],
									  &vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]],
									  &faceNorm[face]);
					Maths_Vector3DNormalise(&vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]]);
					surfVerticesNorm[surfArraySize + surfVertexCount[lightWaveObject->aoPoly[face].plySurface]]
						= &vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]];

					//STORE NEW VERTEX IN FACE DATA
					surfFaceData[surfFDArraySize + surfFaceDataCount[lightWaveObject->aoPoly[face].plySurface]++]
						= surfVertexCount[lightWaveObject->aoPoly[face].plySurface];

					//STORE NEW VERTEX REFERENCE IN VERTEX LIST
					surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]]
						= surfVertexCount[lightWaveObject->aoPoly[face].plySurface]++;

				}
				else {
					//ADD VERTEX FACE NORMAL TO CURRENT VERTEX NORMAL
					Maths_Vector3DAdd(&vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]],
									  &vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]],
									  &faceNorm[face]);
					Maths_Vector3DNormalise(&vertexNorm[lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]]);

					//GET VERTEX REFERENCE AND COPY TO FACE DATA
					surfFaceData[surfFDArraySize + surfFaceDataCount[lightWaveObject->aoPoly[face].plySurface]++]
						= surfVertexRef[surfArraySize + lightWaveObject->aoPoly[face].plyData[faceDataQuad[vertex]]];

				}

			}

		}
//		else Error_Fatal( true, "LightWave object contains corrupt data. Use only triples or quads." );

	}

	//ADD A GROUP FOR EACH SURFACE IN OBJECT
	for (loop = 0; loop < lightWaveObject->aoSize.lwSurfaceCount; loop++) {

		surfArraySize = loop * size;
		surfFDArraySize = loop * fDSize;

		group = Mesh_AddGroup(mesh, surfFaceDataCount[loop], surfFaceDataCount[loop]/3, 3, &surfFaceData[surfFDArraySize]);

		//SET NORMALS
		if (!lightWaveObject->aoFileUV) {
			Mesh_GetTextureUVsWrap(surfVertexCount[loop], &surfVertices[surfArraySize], surfTextCoords,
								   lightWaveObject->aoSurface[loop].srfTexSize.tdX, lightWaveObject->aoSurface[loop].srfTexSize.tdY, lightWaveObject->aoSurface[loop].srfTexSize.tdZ,
								   lightWaveObject->aoSurface[loop].srfTexCentre.tdX, lightWaveObject->aoSurface[loop].srfTexCentre.tdY, lightWaveObject->aoSurface[loop].srfTexCentre.tdZ,
								   lightWaveObject->aoSurface[loop].srfTexFlags);

			Mesh_SetVertices_VNT(mesh, group, 0, surfVertexCount[loop], &surfVertices[surfArraySize], &surfVerticesNorm[surfArraySize], surfTextCoords);
		}
		else {
			Mesh_SetVertices_VNT(mesh, group, 0, surfVertexCount[loop], &surfVertices[surfArraySize], &surfVerticesNorm[surfArraySize], &surfTextCoords[surfArraySize]);
		}

		//ONLY ALTER RENDERING FLAGS FOR GROUP IF NEEDED
		newFlags = Mesh_RenderFlags::MESH_RENDERFLAGS_LWONORM;

		if (mesh->lightWaveSurf[loop].flags & Gods98::SFM_ADDITIVE) {
			newFlags |= Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHASA1;
			Mesh_AlterGroupRenderFlags(mesh, group, newFlags);
		}
		else {
			newFlags |= Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHATRANS;
		}

		if (mesh->lightWaveSurf[loop].flags & Gods98::SFM_DOUBLESIDED) {
			newFlags |= Mesh_RenderFlags::MESH_RENDER_FLAG_DOUBLESIDED;
			Mesh_AlterGroupRenderFlags(mesh, group, newFlags);
		}

		/// OLD GODS98: This check (and applying of newFlags was commented out in Gods98 source,
		///             while the call to Mesh_AlterGroupRenderFlags was not.
		if (!(mesh->lightWaveSurf[loop].texFlags & Gods98::TFM_PIXEL_BLENDING)) {
			newFlags |= Mesh_RenderFlags::MESH_RENDER_FLAG_FILTERNEAREST;
			Mesh_AlterGroupRenderFlags(mesh, group, newFlags);
		}

		/// TODO: Are flags intended to always be modified on not SFM_ADDITIVE?
		///       Or only if one of the remaining conditions are met?
		//if (newFlags != Mesh_RenderFlags::MESH_RENDERFLAGS_LWONORM) {
		//	Mesh_AlterGroupRenderFlags(mesh, group, newFlags);
		//}

		//SET TEXTURE
		if ((lightWaveObject->aoSurface[loop].srfTexFlags & Gods98::TFM_SEQUENCE)) {

			if (mesh->lightWaveSurf[loop].textureSeq)
				Mesh_SetGroupTexture(mesh, group, mesh->lightWaveSurf[loop].textureSeq[0]);
		}
		else {
			if (mesh->lightWaveSurf[loop].texture)
				Mesh_SetGroupTexture(mesh, group, mesh->lightWaveSurf[loop].texture);
		}

		//SET COLOUR
		Mesh_SetGroupDiffuse(mesh, group,
							 mesh->lightWaveSurf[loop].colour.r * mesh->lightWaveSurf[loop].diffuse,
							 mesh->lightWaveSurf[loop].colour.g * mesh->lightWaveSurf[loop].diffuse,
							 mesh->lightWaveSurf[loop].colour.b * mesh->lightWaveSurf[loop].diffuse);

		Mesh_SetGroupEmissive(mesh, group,
							  mesh->lightWaveSurf[loop].colour.r * mesh->lightWaveSurf[loop].emissive,
							  mesh->lightWaveSurf[loop].colour.g * mesh->lightWaveSurf[loop].emissive,
							  mesh->lightWaveSurf[loop].colour.b * mesh->lightWaveSurf[loop].emissive);

		if (mesh->lightWaveSurf[loop].flags & Gods98::SFM_COLORHIGHLIGHTS) {
			Mesh_SetGroupSpecular(mesh, group,
								  mesh->lightWaveSurf[loop].colour.r * mesh->lightWaveSurf[loop].specular,
								  mesh->lightWaveSurf[loop].colour.g * mesh->lightWaveSurf[loop].specular,
								  mesh->lightWaveSurf[loop].colour.b * mesh->lightWaveSurf[loop].specular);
		}
		else {
			Mesh_SetGroupSpecular(mesh, group,
								  mesh->lightWaveSurf[loop].specular,
								  mesh->lightWaveSurf[loop].specular,
								  mesh->lightWaveSurf[loop].specular);
		}
		Mesh_SetGroupPower(mesh, group, mesh->lightWaveSurf[loop].power * 10.0f);
		Mesh_SetGroupAlpha(mesh, group, 1.0f - mesh->lightWaveSurf[loop].transparency);

		//STORE SURFACE INFORMATION FOR GROUP
		mesh->groupList[group].lightWaveSurfaceInfo = &mesh->lightWaveSurf[loop];

	}

	//FREE ALLOCATED MEMORY
	Mem_Free(surfVertices);
	Mem_Free(surfVerticesNorm);
	Mem_Free(surfTextCoords);
	Mem_Free(surfVertexCount);
	Mem_Free(surfVertexRef);
	Mem_Free(surfFaceData);
	Mem_Free(surfFaceDataCount);
	Mem_Free(faceNorm);
	Mem_Free(vertexNorm);
	if (vertexUVs) Mem_Free(vertexUVs);

	return true;
}

VC5_SYMPAD_Y(7, 746); // keeps the later functions' symbol counter after Mesh_ParseLWO's declaration changes
// <LegoRR.exe @00481820>
void __cdecl Gods98::Mesh_GetSurfInfo(const char* basePath, APPOBJ* lightWaveObject, Mesh_LightWave_Surface* lightWaveSurf/*[]*/, bool32 noTextures)
{
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char ext[_MAX_EXT];
	char path[_MAX_PATH];

	for (sint32 loopSurf = 0; loopSurf < lightWaveObject->aoSize.lwSurfaceCount; loopSurf++) {
		if (lightWaveObject->aoSurface[loopSurf].srfPath && !noTextures) {

			::_splitpath(lightWaveObject->aoSurface[loopSurf].srfPath, drive, dir, fname, ext);

			if (lightWaveObject->aoSurface[loopSurf].srfTexFlags & Gods98::TFM_SEQUENCE) {

				char baseName[_MAX_FNAME], textName[_MAX_FNAME];
				uint32 textNum, numOfDigits;

				//FIND NUM OF TEXTURES IN SEQUENCE
				if (Mesh_GetTextureSeqInfo(fname, baseName, &textNum, &numOfDigits)) {
					uint32 tempNum = textNum;
					uint32 numInTexSeq = 0;

					/*do {
						Mesh_GetNextInSequence(baseName, textName, &textNum, numOfDigits);
						std::sprintf(path, "%s%s%s", basePath, textName, ext);

						numInTexSeq++;
					} while(File_Exists(path));

					if (--numInTexSeq) {
					
						//LOAD TEXTURE SEQUENCE
						lightWaveSurf[loopSurf].textureSeq = (Mesh_Texture**)Mem_Alloc(sizeof(Mesh_Texture*) * (numInTexSeq));

						for (uint32 frame = 0; frame < numInTexSeq; frame++) {
							Mesh_GetNextInSequence(baseName, textName, &tempNum, numOfDigits);
							std::sprintf(path, "%s%s", textName, ext);
							lightWaveSurf[loopSurf].textureSeq[frame] = Mesh_LoadTexture(basePath, path, nullptr, nullptr);
						}

					}
					else {
						lightWaveSurf[loopSurf].textureSeq = nullptr;
						Error_FatalF(true, "No textures found in sequence (%s)", path);
					}*/

					lightWaveSurf[loopSurf].textureSeq = (Mesh_Texture**)Mem_Alloc(sizeof(Mesh_Texture*) * MESH_MAXTEXTURESEQENCE);
					for (numInTexSeq = 0; numInTexSeq < MESH_MAXTEXTURESEQENCE; numInTexSeq++) {

						Mesh_GetNextInSequence(baseName, textName, &textNum, numOfDigits);
						std::sprintf(path, "%s%s", textName, ext);
						if ((lightWaveSurf[loopSurf].textureSeq[numInTexSeq] = Mesh_LoadTexture(basePath, path, nullptr, nullptr)) == nullptr) {
							break;
						}
					}

					// Mem_Realloc() will set 'textureSeq' to NULL if 'numInTexSeq' is zero...
					lightWaveSurf[loopSurf].numInTexSeq = numInTexSeq;
					lightWaveSurf[loopSurf].textureSeq = (Mesh_Texture**)Mem_ReAlloc(lightWaveSurf[loopSurf].textureSeq, sizeof(Mesh_Texture*) * numInTexSeq);
				}
				else {
					Error_FatalF(true, "Error loading texture sequence \"%s\".", fname);
				}
			}
			else {
				//LOAD SINGLE TEXTURE
				std::sprintf(path, "%s%s", fname, ext);

				lightWaveSurf[loopSurf].texture = Mesh_LoadTexture(basePath, path, nullptr, nullptr);
			}

			if (lightWaveObject->aoSurface[loopSurf].srfFlags & Gods98::SFM_SHARPTERMINATOR) {
				//IF SHARP TERMINATOR FLAG IS SET THEN MIX TEXTURE COLOUR WITH DIFFUSE
				lightWaveSurf[loopSurf].colour.r = lightWaveObject->aoSurface[loopSurf].srfCol.colRed   / 256.0f;
				lightWaveSurf[loopSurf].colour.g = lightWaveObject->aoSurface[loopSurf].srfCol.colGreen / 256.0f;
				lightWaveSurf[loopSurf].colour.b = lightWaveObject->aoSurface[loopSurf].srfCol.colBlue  / 256.0f;
				//lightWaveSurf[loopSurf].colour.a = lightWaveObject->aoSurface[loopSurf].srfCol.colAlpha / 256.0f;
			}
			else {
				lightWaveSurf[loopSurf].colour.r = 1.0f;
				lightWaveSurf[loopSurf].colour.g = 1.0f;
				lightWaveSurf[loopSurf].colour.b = 1.0f;
				//lightWaveSurf[loopSurf].colour.a = 1.0f;
			}
		}
		else {
			lightWaveSurf[loopSurf].colour.r = lightWaveObject->aoSurface[loopSurf].srfCol.colRed   / 256.0f;
			lightWaveSurf[loopSurf].colour.g = lightWaveObject->aoSurface[loopSurf].srfCol.colGreen / 256.0f;
			(*(lightWaveSurf + loopSurf)).colour.b = lightWaveObject->aoSurface[loopSurf].srfCol.colBlue  / 256.0f;
			//lightWaveSurf[loopSurf].colour.a = lightWaveObject->aoSurface[loopSurf].srfCol.colAlpha / 256.0f;
		}

		lightWaveSurf[loopSurf].emissive = lightWaveObject->aoSurface[loopSurf].srfLuminous;
		lightWaveSurf[loopSurf].transparency = lightWaveObject->aoSurface[loopSurf].srfTransparent;
		lightWaveSurf[loopSurf].diffuse  = lightWaveObject->aoSurface[loopSurf].srfDiffuse;
		lightWaveSurf[loopSurf].specular = lightWaveObject->aoSurface[loopSurf].srfSpecular;
		lightWaveSurf[loopSurf].power    = lightWaveObject->aoSurface[loopSurf].srfSpecPower;
		lightWaveSurf[loopSurf].flags    = lightWaveObject->aoSurface[loopSurf].srfFlags;
		lightWaveSurf[loopSurf].texFlags = lightWaveObject->aoSurface[loopSurf].srfTexFlags;
	}
}

// <LegoRR.exe @00481ac0>
bool32 __cdecl Gods98::Mesh_GetTextureSeqInfo(const char* tname, OUT char* tfname, OUT uint32* tstart, OUT uint32* tnumlen)
{
	uint32 indx = 1, val = 0;
	uint32 len = std::strlen(tname);
	uint32 n;
	unsigned char c;

	c = tname[len - 1];
	if (c < '0' || c > '9')
		return false;

	for (n = len - 1; n > 0; n--) {
		c = tname[n];
		if (c < '0' || c > '9')
			break;
		val += (c - '0') * indx;
		indx *= 10;
	}

	if (n == 0)
		return false;

	std::strcpy(tfname, tname);
	tfname[n + 1] = '\0';
	*tnumlen = (len - n - 1);
	*tstart = val;

	// original falls off the end here without returning a value (eax holds tnumlen)
	return (bool32)tnumlen;

}

// <LegoRR.exe @00481b80>
void __cdecl Gods98::Mesh_GetNextInSequence(const char* baseName, OUT char* nextTextName, OUT uint32* texNum, uint32 tnumlen)
{
	char numBuff[16];

	std::strcpy(nextTextName, baseName);

	std::sprintf(numBuff, "%d", (*texNum));

	// Perform zero-padding before concatenating the formatted number
	for (uint32 k = (tnumlen - std::strlen(numBuff)); k >= 1; k--) {
		std::strcat(nextTextName, "0");
	}

	(*texNum)++;

	std::strcat(nextTextName, numBuff);
}

// <LegoRR.exe @00481c50>

void __cdecl Gods98::Mesh_UViewMesh(APPOBJ* lightWaveObject, OUT Point2F* textCoords)
{
	char line[1024];
	char lineSplit[1024];
	uint32 groupID;
	char* argv[5];
	sint32 argc, lineNum = 0;
	sint32 polyRead = -2;
	sint32 surfRead = -1;
	sint32 vertexRead = -1;
	File* fileUV = lightWaveObject->aoFileUV;
	uint32 addedCount = 0;
	bool32 notSame;
	real32 uvX, uvY;
	uint32 vertexIndex, newIndex;

	bool32* uvSet = (bool32*)Mem_Alloc(sizeof(bool32) * lightWaveObject->aoSize.lwVertCount * 2);
	std::memset(uvSet, 0, sizeof(bool32) * lightWaveObject->aoSize.lwVertCount * 2);

	while (File_GetLine(line, sizeof(line), fileUV)) {
		std::strcpy(lineSplit, line);

		if (argc = Util_WSTokenise(lineSplit, argv)) {
			Error_Fatal((lineNum == 1) && (lightWaveObject->aoSize.lwSurfaceCount != (uint32)std::atoi(argv[0])), "UView file corrupt.");

			if (lineNum == 2)
				surfRead = 0;

			if (surfRead != -1) {
				if (surfRead >= (sint32)(lightWaveObject->aoSize.lwSurfaceCount * 2)) {
					polyRead = -1;
					surfRead = -1;
				}
				else if (surfRead >= (sint32)lightWaveObject->aoSize.lwSurfaceCount) {
					lightWaveObject->aoSurface[surfRead - lightWaveObject->aoSize.lwSurfaceCount].srfPath = Util_StrCpy(argv[0]);

					surfRead++;
				}
				else {
					surfRead++;
				}

			}

			if (polyRead != -2) {
				if (polyRead == -1) {
					Error_Fatal((lightWaveObject->aoSize.lwPolyCount != (uint32)std::atoi(argv[0])), "UView file corrupt.");
					polyRead = 0;
				}
				else if (polyRead < (sint32)lightWaveObject->aoSize.lwPolyCount) {

					if ((vertexRead != -1) && (vertexRead < (sint32)lightWaveObject->aoPoly[groupID].plyCount)) {
						notSame = false;

						uvX = (real32)std::atof(argv[0]);
						uvY = -(real32)std::atof(argv[1]);

						if ((textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].x != uvX) ||
							(textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].y != uvY))
						{
							notSame = true;
						}

						if (!uvSet[lightWaveObject->aoPoly[groupID].plyData[vertexRead]]) {

							textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].x = uvX;
							textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].y = uvY;

							uvSet[lightWaveObject->aoPoly[groupID].plyData[vertexRead]] = true;
						}
						else if (notSame) {
							if (addedCount == 0) {
								lightWaveObject->aoVerts = (real32*)Mem_ReAlloc(lightWaveObject->aoVerts, (sizeof(real32) * (lightWaveObject->aoSize.lwVertCount + MESH_UVREALLOCSIZE + 1) * 3));
							}

							vertexIndex = lightWaveObject->aoPoly[groupID].plyData[vertexRead] * 3;
							newIndex = lightWaveObject->aoSize.lwVertCount * 3;

							lightWaveObject->aoVerts[newIndex] = lightWaveObject->aoVerts[vertexIndex];
							lightWaveObject->aoVerts[newIndex + 1] = lightWaveObject->aoVerts[vertexIndex + 1];
							lightWaveObject->aoVerts[newIndex + 2] = lightWaveObject->aoVerts[vertexIndex + 2];

							lightWaveObject->aoPoly[groupID].plyData[vertexRead] = (uint16)lightWaveObject->aoSize.lwVertCount;

							textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].x = uvX;
							textCoords[lightWaveObject->aoPoly[groupID].plyData[vertexRead]].y = uvY;

							lightWaveObject->aoSize.lwVertCount++;

							if (++addedCount >= MESH_UVREALLOCSIZE)
								addedCount = 0;
						}

						vertexRead++;
					}
					else if (polyRead < (sint32)lightWaveObject->aoSize.lwPolyCount - 1) {
						groupID = std::atoi(argv[0]);
						Error_Fatal((lightWaveObject->aoPoly[groupID].plyCount != (uint32)std::atoi(argv[1])), "UView file corrupt.");

						if (vertexRead != -1)
							polyRead++;

						vertexRead = 0;
					}

				}
				else {
					polyRead = -2;

					// original returns here without freeing uvSet
					return;
				}

			}

			lineNum++;

		}

	}

	Mem_Free(uvSet);
}

// flags = lwt.h srfTexFlags bit enumeration `TFM_*`
// <LegoRR.exe @00481fa0>
void __cdecl Gods98::Mesh_GetTextureUVsWrap(uint32 vertexCount, OUT Vector3F* vertices, OUT Point2F* coords,
											real32 sx, real32 sy, real32 sz, real32 px, real32 py, real32 pz, LightWave_TexFlags flags)
{
	for (uint32 vertex = 0; vertex < vertexCount; vertex++) {
		real32 x = vertices[vertex].x - px;
		real32 y = vertices[vertex].y - py;
		real32 z = vertices[vertex].z - pz;

		coords[vertex].x = ((flags & Gods98::TFM_AXIS_X) ? (z/sz) : (x/sx)) + 0.5f;
		coords[vertex].y = ((flags & Gods98::TFM_AXIS_Y) ? (z/sz) : (y/sy)) + 0.5f;

	}
}


// <LegoRR.exe @00482040>
bool32 __cdecl Gods98::Mesh_SetTextureTime2(Mesh* mesh, real32 frame)
{
	/// NOTE: Decompiled source here passes a float: fmod(frame, 1.0f)
	///       But std function changes to template argument of double,int
	uint32 texNum = (uint32)(frame - (real32)std::fmod(frame, 1.0f));
	//uint32 texNum = (uint32)(frame - (real32)std::fmod(frame, 1));

	if (mesh->flags & MeshFlags::MESH_FLAG_LWO) {

		for (uint32 groupNum = 0; groupNum < mesh->groupCount; groupNum++) {
			Mesh_Group* group = &mesh->groupList[groupNum];

			if ((group->lightWaveSurfaceInfo->texFlags & Gods98::TFM_SEQUENCE) && (group->lightWaveSurfaceInfo->numInTexSeq)) {

				sint32 groupTexNum = (group->lightWaveSurfaceInfo->texSeqOffset + (sint32)texNum) % (sint32)group->lightWaveSurfaceInfo->numInTexSeq;

				if (groupTexNum < 0)
					groupTexNum = 0;

				Mesh_SetGroupTexture(mesh, groupNum, group->lightWaveSurfaceInfo->textureSeq[groupTexNum]);
			}

		}

		return true;
	}
	else {
		Error_Warn(true, "Cannot set texture time on non LightWave mesh.");

		return false;
	}
}

// <LegoRR.exe @004820d0>
void __cdecl Gods98::Mesh_Remove(Mesh* mesh, IDirect3DRMFrame3* frame)
{
	frame->DeleteVisual((IUnknown*)mesh->uv);

	if (mesh->clonedFrom) {
		Mesh* clonedFrom = mesh->clonedFrom;

		RELEASE(mesh->uv);
		for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
			Mesh_Group* group = &mesh->groupList[loop];
			//RELEASE(group->imMat);
		}
		Mem_Free(mesh->groupList);
		Mesh_ReturnToList(mesh);

		mesh = clonedFrom;
	}

	mesh->numOfRefs--;

	if (mesh->numOfRefs == 0) {
		RELEASE(mesh->uv);

		for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
			Mesh_Group* group = &mesh->groupList[loop];

//			RELEASE(group->imMat);
//			RELEASE(group->imText);
			Mesh_RemoveGroupTexture(mesh, loop);
			Mem_Free(group->faceData);
			Mem_Free(group->vertices);
//			Mem_Free(group);

		}

		if (mesh->lightWaveSurf) Mem_Free(mesh->lightWaveSurf);
		Mem_Free(mesh->groupList);
		Mesh_ReturnToList(mesh);

	}
}

VC5_SYMPAD_Y(128, 900978); VC5_SYMPAD_Y(128, 950978); VC5_SYMPAD_Y(128, 1000978); VC5_SYMPAD_Y(128, 1050978); VC5_SYMPAD_Y(98, 1100978);


// <LegoRR.exe @004821a0>
void __cdecl Gods98::Mesh_GetGroup(const Mesh* mesh, uint32 groupID, OUT uint32* vertexCount,
								   OUT uint32* faceCount, OUT uint32* vPerFace,
								   OUT uint32* faceDataSize, OUT uint32* faceData)
{
	const Mesh_Group* group = &mesh->groupList[groupID];

	if (vertexCount) *vertexCount = group->vertexCount;
	if (vPerFace) *vPerFace = 3;
	if (faceDataSize) *faceDataSize = group->faceDataSize;

	if (faceData) {
		for (uint32 loop = 0; loop < group->faceDataSize; loop++) {
			faceData[loop] = group->faceData[loop];
		}
	}
}

// <LegoRR.exe @00482210>
uint32 __cdecl Gods98::Mesh_GetGroupCount(const Mesh* mesh)
{
	return mesh->groupCount;
}

// <LegoRR.exe @00482220>
sint32 __cdecl Gods98::Mesh_AddGroup(Mesh* mesh, uint32 vertexCount, uint32 faceCount,
									 uint32 vPerFace, const uint32* faceData)
{
	Error_Fatal((vPerFace != 3), "Only triangles supported so far.");
	Error_Fatal((mesh->clonedFrom!=nullptr)||(mesh->flags&MeshFlags::MESH_FLAG_HASBEENCLONED), "Cannot AddGroup() to a cloned mesh");

	if (mesh->groupList == nullptr) {
		mesh->listSize = MESH_DEFLISTSIZE;
		mesh->groupCount = 1;
		mesh->groupList = (Mesh_Group*)Mem_Alloc(mesh->listSize * sizeof(Mesh_Group));

	}
	else if (mesh->groupCount++ == mesh->listSize) {
		Mesh_Group* newList;
		uint32 newSize = (mesh->listSize * MESH_LISTINCREASE) / 100;

		if (newList = (Mesh_Group*)Mem_ReAlloc(mesh->groupList, newSize * sizeof(Mesh_Group))) {
			mesh->groupList = newList;
			mesh->listSize = newSize;

		}
		else {
			Error_Fatal(true, "Memory allocation error");

			return -1;
		}
	}
	Mesh_Group* group = &mesh->groupList[mesh->groupCount-1];

	/// NEW GODS98: Different method to achieve the same result as above(?)
	///             It seems the older method allocated more room if *this* was the last group,
	///             rather than if we needed room for another group.
	/*if (mesh->groupCount == mesh->listSize) {
		mesh->listSize = max((uint32)MESH_DEFLISTSIZE, (mesh->listSize * MESH_LISTINCREASE) / 100);
		mesh->groupList = (Mesh_Group*)Mem_ReAlloc(mesh->groupList, sizeof(mesh->groupList[0]) * mesh->listSize);
	}
	group = &mesh->groupList[mesh->groupCount++];*/

	std::memset(group, 0, sizeof(*group));

//	group = (Mesh_Group*)Mem_Alloc( sizeof(Mesh_Group) );
//	std::memset( group, 0, sizeof(Mesh_Group) );

	uint32 size = sizeof(uint16) * faceCount * vPerFace;
	group->faceData = (uint16*)Mem_Alloc(size);
	group->faceDataSize = faceCount * vPerFace;
	for (uint32 loop = 0; loop < group->faceDataSize; loop++) {
		group->faceData[loop] = (uint16)faceData[loop];
	}

	size = sizeof(Mesh_Vertex) * vertexCount;
	group->vertices = (Mesh_Vertex*)Mem_Alloc(size);
	std::memset(group->vertices, 0, size);

	group->vertexCount = vertexCount;
	group->flags = MeshFlags::MESH_FLAG_NONE;

//	mesh->groupList[mesh->groupCount-1] = group;

	Mesh_CreateGroupMaterial(mesh, (mesh->groupCount - 1));

	return (mesh->groupCount - 1);
}

VC5_SYMPAD_Y(10, 1392);
// <LegoRR.exe @00482350>
void __cdecl Gods98::Mesh_AlterGroupRenderFlags(Mesh* mesh, uint32 groupID, Mesh_RenderFlags newFlags)
{
	mesh->groupList[groupID].renderFlags = newFlags;
}

// <LegoRR.exe @00482370>
void __cdecl Gods98::Mesh_Scale(Mesh* mesh, real32 x, real32 y, real32 z)
{
	for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
		Mesh_Group* group = &mesh->groupList[loop];

		for (uint32 sub = 0; sub < group->vertexCount; sub++) {
			group->vertices[sub].position.x *= x;
			group->vertices[sub].position.y *= y;
			group->vertices[sub].position.z *= z;
		}
	}
}

// <LegoRR.exe @004823e0>
void __cdecl Gods98::Mesh_SetVertices(Mesh* mesh, uint32 groupID, uint32 index,
									  uint32 count, const Vertex* vertices)
{
	Mesh_Group* group = &mesh->groupList[groupID];

	for (uint32 loop = 0; loop < count; loop++) {
		group->vertices[loop+index].position = vertices[loop].position;
		group->vertices[loop+index].normal = vertices[loop].normal;
		group->vertices[loop+index].tu = vertices[loop].tu;
		group->vertices[loop+index].tv = vertices[loop].tv;
	}
}

// <LegoRR.exe @00482470>
void __cdecl Gods98::Mesh_GetVertices(const Mesh* mesh, uint32 groupID, uint32 index,
									  uint32 count, OUT Vertex* vertices)
{
	const Mesh_Group* group = &mesh->groupList[groupID];

	for (uint32 loop = 0; loop < count; loop++) {
		vertices[loop].position = group->vertices[loop+index].position;
		vertices[loop].normal = group->vertices[loop+index].normal;
		vertices[loop].tu = group->vertices[loop+index].tu;
		vertices[loop].tv = group->vertices[loop+index].tv;
	}
}

// <LegoRR.exe @00482500>
void __cdecl Gods98::Mesh_SetVertices_PointNormalAt(Mesh* mesh, uint32 groupID, uint32 index,
													uint32 count, const Vector3F* vertices, const Vector3F* position, real32(*textCoords)[2])
{

	{

		Mesh_Group* group = &mesh->groupList[groupID];

		for (uint32 loop = 0; loop < count; loop++) {
			group->vertices[index + loop].position.x = vertices[loop].x;
			group->vertices[loop+index].position.y = vertices[loop].y;
			group->vertices[loop+index].position.z = vertices[loop].z;
			Maths_Vector3DSubtract(&group->vertices[loop+index].normal, position, &group->vertices[loop+index].position);
			Maths_Vector3DNormalise(&group->vertices[loop+index].normal);
			group->vertices[loop+index].tu = textCoords[loop][0];
			group->vertices[loop+index].tv = textCoords[loop][1];
		}
	}
}

VC5_SYMPAD_Y(1, 1466);
// <LegoRR.exe @00482620>
void __cdecl Gods98::Mesh_SetVertices_SameNormal(Mesh* mesh, uint32 groupID, uint32 index,
												 uint32 count, const Vector3F* vertices, const Vector3F* normal, real32(*textCoords)[2])
{
Mesh_Group* group = &mesh->groupList[groupID];

for (uint32 loop = 0; loop < count; loop++) {
	group->vertices[loop+index].position.x = vertices[loop].x;
	group->vertices[loop+index].position.y = vertices[loop].y;
	group->vertices[loop+index].position.z = vertices[loop].z;
	group->vertices[loop+index].normal = (*normal);
	group->vertices[loop+index].tu = textCoords[loop][0];
	group->vertices[loop+index].tv = textCoords[loop][1];
}
}

// <LegoRR.exe @004826c0>
void __cdecl Gods98::Mesh_SetVertices_VNT(Mesh* mesh, uint32 groupID, uint32 index, uint32 count,
										  const Vector3F* vertices, const Vector3F* const* normal, const Point2F* textCoords)
{
Mesh_Group* group = &mesh->groupList[groupID];

for (uint32 loop = 0; loop < count; loop++) {
	group->vertices[loop+index].position.x = vertices[loop].x;
	group->vertices[loop+index].position.y = vertices[loop].y;
	group->vertices[loop+index].position.z = vertices[loop].z;
	group->vertices[loop+index].normal.x = normal[loop]->x;
	group->vertices[loop+index].normal.y = normal[loop]->y;
	group->vertices[loop+index].normal.z = normal[loop]->z;
	group->vertices[loop+index].tu = textCoords[loop].x;
	group->vertices[loop+index].tv = textCoords[loop].y;

}
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl Gods98::Mesh_IsGroupHidden(const Mesh* mesh, uint32 groupID)
{

	const Mesh_Group* group = &mesh->groupList[groupID];

	return (group->flags & MeshFlags::MESH_FLAG_HIDDEN);

	return true;
}

// <LegoRR.exe @004827a0>
void __cdecl Gods98::Mesh_HideGroup(Mesh* mesh, uint32 groupID, bool32 hide)
{

	Mesh_Group* group = &mesh->groupList[groupID];

	if (hide) group->flags |= MeshFlags::MESH_FLAG_HIDDEN;
	else      group->flags &= ~MeshFlags::MESH_FLAG_HIDDEN;
}

// <LegoRR.exe @004827d0>
void __cdecl Gods98::Mesh_Hide(Mesh* mesh, bool32 hide)
{

	if (hide) mesh->flags |= MeshFlags::MESH_FLAG_HIDDEN;
	else      mesh->flags &= ~MeshFlags::MESH_FLAG_HIDDEN;
}

// <LegoRR.exe @004827f0>
BOOL __cdecl Gods98::Mesh_RenderCallback(IDirect3DRMUserVisual* lpD3DRMUV, void* lpArg, D3DRMUSERVISUALREASON lpD3DRMUVreason,
										 IDirect3DRMDevice* lpD3DRMDev, IDirect3DRMViewport* lpD3DRMview)
{
	Mesh* mesh = (Mesh*)lpArg;

	if (lpD3DRMUVreason == D3DRMUSERVISUAL_CANSEE) {

		if (lpIMDevice()) {

			if (mesh->flags & MeshFlags::MESH_FLAG_HIDDEN) {
				return false;
			}

			Container* cont; // Only used for the the next 2 lines
			if (cont = Container_SearchOwner(mesh->frameCreatedOn)) {
				if (cont->flags & ContainerFlags::CONTAINER_FLAG_HIDDEN2) {
					return false;
				}
			}

			if ((mesh->flags & MeshFlags::MESH_FLAG_FACECAMERA) && !(mesh->flags & MeshFlags::MESH_FLAG_FACECAMERADONE)) {
				IDirect3DRMFrame3* camera;
				IDirect3DRMFrame3* scene;
				Viewport* vp = (Viewport*)lpD3DRMview->GetAppData();
				if (vp->rendering) {
					mesh->frameCreatedOn->GetScene(&scene);
					vp->lpVP->GetCamera(&camera);

					mesh->frameCreatedOn->LookAt(camera, scene, D3DRMCONSTRAIN_Z);

//					mesh->frameCreatedOn->SetOrientation(camera, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f);
					mesh->flags |= MeshFlags::MESH_FLAG_FACECAMERADONE;
				}
			}

			return true;
		}
		else {
			return false;
		}
	}
	else if (lpD3DRMUVreason == D3DRMUSERVISUAL_RENDER) {

		if (lpIMDevice()) {

			Matrix4F matWorld;
			IDirect3DRMViewport2* view;
			Mesh_Group* group;
			bool32 postRender = false;
			bool32 renderStateSet = false;

			mesh->flags &= ~MeshFlags::MESH_FLAG_FACECAMERADONE;

			//GET THE CURRENT RM WORLD MATRIX FOR POST RENDER
			lpIMDevice()->GetTransform(D3DTRANSFORMSTATE_WORLD, reinterpret_cast<D3DMATRIX*>(&matWorld));

			Mesh_SetCurrentViewport(lpD3DRMview);
			lpD3DRMview->QueryInterface(Idl::IID_IDirect3DRMViewport2, (void**)&view);

			Viewport* vp = (Viewport*)view->GetAppData();

			if (mesh->flags & MeshFlags::MESH_FLAG_POSTEFFECT) {

				//POST RENDER MESH
				Mesh_AddToPostRenderList(mesh, &matWorld); // (optional parameter)
			}

			else {
				uint32 renderFlags = mesh->renderDesc.renderFlags;
				if (renderFlags & 0x1c00) {

				//RENDER ALL GROUPS WITHOUT FLAGS CHANGED FISRT
				for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
					group = &mesh->groupList[loop];

					if (Mesh_CanRenderGroup(group)) {
						if (group->flags & MeshFlags::MESH_FLAG_ALPHAENABLE) {
							//POST RENDER MESH
							//DO NOT RENDER GROUP NOW
							postRender = true;
							continue;
						}

						// If no render flags
						if (!group->renderFlags) {
							//GROUP OPAQUE SO RENDER NOW
							if (!renderStateSet) {
								Mesh_StoreTextureAndMat();
								Mesh_SetMeshRenderDesc(mesh, vp, &matWorld, false);
								renderStateSet = true;
							}

							Mesh_RenderGroup(mesh, group, &matWorld, false);
						}
					}
				}

				//RENDER ALL GROUPS WITH FLAGS CHANGED FISRT
				for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
					group = &mesh->groupList[loop];

					if (Mesh_CanRenderGroup(group)) {
						if (group->flags & MeshFlags::MESH_FLAG_ALPHAENABLE) {
							//POST RENDER MESH
							//DO NOT RENDER GROUP NOW
							postRender = true;
							continue;
						}

						if (group->renderFlags) {
							//GROUP OPAQUE SO RENDER NOW
							if (!renderStateSet) {
								Mesh_StoreTextureAndMat();
								Mesh_SetMeshRenderDesc(mesh, vp, &matWorld, false);
								renderStateSet = true;
							}

							Mesh_RenderGroup(mesh, group, &matWorld, false);
						}
					}
				}

				if (postRender)
					Mesh_AddToPostRenderList(mesh, &matWorld); // (optional parameter)
			}
			else {
				//NOTE IS SOME OF THE GROUPS IN THIS MESH USE ALPHA BLENDING THEY WILL NOT APPEAR
				//IF YOU SUSPECT THAT ONE OR MORE GROUPS WILL USE ALPHA BLENDING SET 'MESH_RENDER_FLAG_ALPHATRANS' ON THE MESH RENDER DESC.
				Mesh_StoreTextureAndMat();
				Mesh_SetMeshRenderDesc(mesh, vp, &matWorld, false);
				renderStateSet = true;

				Mesh_RenderMesh(mesh, &matWorld, false);
			}

			}

			if (renderStateSet) {
				//RESTORE STATES
				/// UNKNOWN: this is false, which would cause the function to do nothing
				///           in new Gods98 engine source. (in LegoRR it's no argument)
				Graphics_RestoreStates(/*false*/);

				/// UNCOMMENT: Enable this to allow safely turning on/off alpha modulation at runtime.
				// Mesh_RestoreTextureStageStates();

				Mesh_RestoreTextureAndMat();
			}

			RELEASE(view);
		}

		return true;
	}

	return false;
}

// <LegoRR.exe @00482ac0>

void __cdecl Gods98::Mesh_SetMeshRenderDesc(Mesh* mesh, Viewport* vp, const Matrix4F* matWorld, bool32 alphaBlend)
{
	MeshRenderCallback p_Var1;
	
	p_Var1 = mesh->renderDesc.renderCallback;
	if (p_Var1 != (MeshRenderCallback)0x0) {
		(*p_Var1)(mesh, mesh->renderDesc.renderCallbackData, vp);
	}
	Graphics_ChangeRenderState(D3DRENDERSTATE_SPECULARENABLE, FALSE);
	Graphics_ChangeRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
	Graphics_ChangeRenderState(D3DRENDERSTATE_DITHERENABLE, TRUE);
	if (((unsigned char)mainGlobs.flags & 0x20) == 0x0) {
		Mesh_ChangeTextureStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE);
		Mesh_ChangeTextureStageState(D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		Mesh_ChangeTextureStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		Mesh_ChangeTextureStageState(D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	}
	Mesh_SetRenderDesc(mesh->renderDesc.renderFlags, matWorld, alphaBlend);
}

// <LegoRR.exe @00482b50>

void __cdecl Gods98::Mesh_SetRenderDesc(Mesh_RenderFlags flags, const Matrix4F* matWorld, bool32 alphaBlend)
{
	uint32 alphaMask = flags & 0x1c00;

	//CHECK MESH IS ALPHA BLENDED
	if (alphaMask && alphaBlend) {
		Graphics_ChangeRenderState(D3DRENDERSTATE_FOGENABLE, false); // Don't fog alpha effects...
	}

	//ALPHA STATES
	if (alphaMask && !alphaBlend)
		Graphics_ChangeRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, false);
	else if (flags & Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHA11)
		Mesh_SetAlphaRender(D3DBLEND_ONE, D3DBLEND_ONE);
	else if (flags & Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHASA1)
		Mesh_SetAlphaRender(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	else if (flags & Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHATRANS)
		Mesh_SetAlphaRender(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	else
		Graphics_ChangeRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, false);

	if (flags & Mesh_RenderFlags::MESH_RENDER_FLAG_DOUBLESIDED) Graphics_ChangeRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
	else Graphics_ChangeRenderState(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);

	//ALPHA OPERATIONS
	uint8 alphaModulation = *(uint8*)&mainGlobs.flags;
	if (!(alphaModulation & 0x20)) {
		if (flags & 0x20000) {
			Mesh_ChangeTextureStageState(D3DTSS_ALPHAOP, 0x2);
		}
		else if (flags & 0x40000) {
			Mesh_ChangeTextureStageState(D3DTSS_ALPHAOP, 0x3);
		}
		else {
			Mesh_ChangeTextureStageState(D3DTSS_ALPHAOP, 0x4);
		}
	}

	//Z BUFFER CHECK
	Graphics_ChangeRenderState(D3DRENDERSTATE_ZENABLE, true);

	//Z BUFFER WRITE
	if (alphaMask && alphaBlend)
		Graphics_ChangeRenderState(D3DRENDERSTATE_ZWRITEENABLE, false);
	else
		Graphics_ChangeRenderState(D3DRENDERSTATE_ZWRITEENABLE, true);

	//WORLD TRANSORMATION
	if (flags & Mesh_RenderFlags::MESH_TRANSFORM_FLAG_PARENTPOS) {
		Mesh_SetTransform(D3DTRANSFORMSTATE_WORLD, matWorld);
	}
	else if (flags & Mesh_RenderFlags::MESH_TRANSFORM_FLAG_IDENTITY) {
		Matrix4F identity;
		Mesh_SetIdentityMatrix(&identity);
		Mesh_SetTransform(D3DTRANSFORMSTATE_WORLD, &identity);
	}

	if (flags & Mesh_RenderFlags::MESH_RENDER_FLAG_FILTERNEAREST) {
		Graphics_ChangeRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
		Graphics_ChangeRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
	}
	else {
		Graphics_ChangeRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
		Graphics_ChangeRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_MIPLINEAR);
	}
}

// <LegoRR.exe @00482cb0>
void __cdecl Gods98::Mesh_SetAlphaRender(D3DBLEND src, D3DBLEND dest)
{
	Graphics_ChangeRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, true);
	Graphics_ChangeRenderState(D3DRENDERSTATE_SRCBLEND, src);
	Graphics_ChangeRenderState(D3DRENDERSTATE_DESTBLEND, dest);
}

// <LegoRR.exe @00482ce0>
void __cdecl Gods98::Mesh_AddToPostRenderList(Mesh* mesh, OPTIONAL const Matrix4F* matWorld)
{
	Mesh_PostRenderInfo* info = (Mesh_PostRenderInfo*)Mem_Alloc(sizeof(Mesh_PostRenderInfo));
	std::memset(info, 0, sizeof(Mesh_PostRenderInfo));

	info->mesh = mesh;
	if (matWorld) info->matWorld = (*matWorld);

	//ADD TO LINKED LIST
	info->next = meshGlobs.postRenderMeshList;
	meshGlobs.postRenderMeshList = info;
}

// <LegoRR.exe @00482d30>
void __cdecl Gods98::Mesh_ClearPostRenderList(void)
{
	Mesh_PostRenderInfo* info = meshGlobs.postRenderMeshList;

	while (info) {
		Mesh_PostRenderInfo* infoNext = info->next;

		Mem_Free(info);

		info = infoNext;
	}

	meshGlobs.postRenderMeshList = nullptr;
}

// <LegoRR.exe @00482d60>
void __cdecl Gods98::Mesh_PostRenderAll(Viewport* vp)
{
	Mesh_PostRenderInfo* info = meshGlobs.postRenderMeshList;

	if (info) {
		Mesh_SetCurrentGODSViewport(vp);

		Mesh_StoreTextureAndMat();

		while (info) {
			if (!(info->mesh->flags & MeshFlags::MESH_FLAG_HIDDEN)) {

				Mesh_SetMeshRenderDesc(info->mesh, vp, &info->matWorld, true);

				if (info->mesh->flags & MeshFlags::MESH_FLAG_POSTEFFECT) {
					Mesh_RenderMesh(info->mesh, &info->matWorld, true);
				}
				else {
					//RUN THROUGH GROUPS AND ONLY RENDER TRANSPARENT GROUPS

					//RENDER ALL GROUPS WITHOUT FLAGS CHANGED FIRST
					for (uint32 loop = 0; loop < info->mesh->groupCount; loop++) {
						Mesh_Group* group = &info->mesh->groupList[loop];

						if (Mesh_CanRenderGroup(group)) {

							if ((group->flags & MeshFlags::MESH_FLAG_ALPHAENABLE) && !group->renderFlags) {
								Mesh_RenderGroup(info->mesh, group, &info->matWorld, true);
							}
						}
					}

					//RENDER ALL GROUPS WITH FLAGS CHANGED
					for (uint32 loop = 0; loop < info->mesh->groupCount; loop++) {
						Mesh_Group* group = &info->mesh->groupList[loop];

						if (Mesh_CanRenderGroup(group)) {

							if ((group->flags & MeshFlags::MESH_FLAG_ALPHAENABLE) && group->renderFlags) {
								Mesh_RenderGroup(info->mesh, group, &info->matWorld, true);
							}
						}
					}
				}
			}

			info = info->next;
		}

		Mesh_ClearPostRenderList();

		//RESTORE STATES
		/// NOTE: In new Gods98 engine, false would cause no action, in LegoRR
		///        it's always called.
		Graphics_RestoreStates(/*false*/);

		Mesh_RestoreTextureAndMat();
	}
}

// <LegoRR.exe @00482e70>
Gods98::Mesh_Texture* __cdecl Gods98::Mesh_LoadTexture(const char* baseDir, const char* name, OUT uint32* width, OUT uint32* height)
{
	char path[FILE_MAXPATH];
	Mesh_Texture* texture = (Mesh_Texture*)Mem_Alloc(sizeof(Container_Texture));
	IDirectDrawSurface4* surface = nullptr;
	Mesh_TextureReference* ref;
	bool32 trans;

	if (baseDir) std::sprintf(path, "%s%s", baseDir, name);
	else std::strcpy(path, name);

	if (ref = Mesh_SearchTexturePathList(meshGlobs.textureList, meshGlobs.textureCount, path)) {
		if (surface = ref->surface)
			surface->AddRef();
		trans = ref->trans;

	}
	else if (surface = Container_LoadTextureSurface(path, true, width, height, &trans)) {
		Mesh_AddTexturePathEntry(meshGlobs.textureList, &meshGlobs.textureCount, path, surface, trans);

	}
	else if (meshGlobs.sharedTextureDir) {

		std::sprintf(path, "%s%s", meshGlobs.sharedTextureDir, name);

		if (ref = Mesh_SearchTexturePathList(meshGlobs.textureListShared, meshGlobs.textureCountShared, path)) {
			if (surface = ref->surface)
				surface->AddRef();
			trans = ref->trans;

		}
		else if (surface = Container_LoadTextureSurface(path, true, width, height, &trans)) {
			Mesh_AddTexturePathEntry(meshGlobs.textureListShared, &meshGlobs.textureCountShared, path, surface, trans);
		}
	}

	if (surface) {
		texture->texture = nullptr;
		texture->surface = surface;
		texture->colourKey = trans;
	}
	else {
		Mem_Free(texture);
		texture = nullptr;
	}

	return texture;
}

// <LegoRR.exe @00483030>
Gods98::Mesh_TextureReference* __cdecl Gods98::Mesh_SearchTexturePathList(Mesh_TextureReference* list, uint32 count, const char* path)
{
	for (uint32 loop = 0; loop < count; loop++) {
		if (::_stricmp(path, list[loop].path) == 0)
			return &list[loop];
	}
	return nullptr;
}

// <LegoRR.exe @00483080>
void __cdecl Gods98::Mesh_AddTexturePathEntry(Mesh_TextureReference* list, IN OUT uint32* count, const char* path, IDirectDrawSurface4* surface, bool32 trans)
{
	Error_Fatal(*count==MESH_TEXTURELISTSIZE, "MESH_TEXTURELISTSIZE too small");

	list[*count].path = Util_StrCpy(path);
	list[*count].surface = surface;
	list[*count].trans = trans;
	(*count)++;
}

// <LegoRR.exe @004830c0>
void __cdecl Gods98::Mesh_SetGroupTexture(Mesh* mesh, uint32 groupID, Mesh_Texture* mt)
{
	/// NEW GODS98: Safety check is not present in LegoRR

	//	Mesh_RemoveGroupTexture(mesh, groupID);

		if (mt) {
			if (mt->surface) mt->surface->QueryInterface(IID_IDirect3DTexture2, (void**)&mesh->groupList[groupID].imText);

			if (mt->colourKey) mesh->groupList[groupID].flags |= MeshFlags::MESH_FLAG_TRANSTEXTURE;
			else               mesh->groupList[groupID].flags &= ~MeshFlags::MESH_FLAG_TRANSTEXTURE;
		}
		//else mesh->groupList[groupID].imText = nullptr;

}

// <LegoRR.exe @00483140>
void __cdecl Gods98::Mesh_RemoveGroupTexture(Mesh* mesh, uint32 groupID)
{

	Mesh_Group* group = &mesh->groupList[groupID];

	RELEASE(group->imText);
}

VC5_SYMPAD_Y(66, 901651);


// <LegoRR.exe @00483170>
bool32 __cdecl Gods98::Mesh_CreateGroupMaterial(Mesh* mesh, uint32 groupID)
{
	Mesh_Group* group = &mesh->groupList[groupID];
	D3DMATERIAL material = {
		sizeof(D3DMATERIAL),
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		/// OLD GODS98: Ambient set to 0.0f for RGBA
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		//{ 1.0f, 1.0f, 1.0f, 1.0f },
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 0.0f },
		0.0f,
		0,
		0,
	};

	group->material = material;

	return true;
	return false;
}

VC5_SYMPAD_Y(128, 901677); VC5_SYMPAD_Y(89, 951677);




VC5_SYMPAD_Y(24, 8991);

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(69, 2302);
D3DMATERIAL* __cdecl Gods98::Mesh_GetGroupMaterial(Mesh* mesh, uint32 groupID)
{
	return &mesh->groupList[groupID].material;
}

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(3, 2323);
bool32 __cdecl Gods98::Mesh_SetGroupMaterialValues(Mesh* mesh, uint32 groupID, real32 value, Mesh_Colour type)
{
	Mesh_Group* group = &mesh->groupList[groupID];

	D3DMATERIAL* material = Mesh_GetGroupMaterial(mesh, groupID);

	if (value < 0.0f) value = 0.0f;
	if (value > 1.0f) value = 1.0f;

	if (type == Mesh_Colour::Alpha) {
		group->flags &= ~MeshFlags::MESH_FLAG_ALPHAHIDDEN;
		group->flags &= ~MeshFlags::MESH_FLAG_ALPHAENABLE;

		if (0.0f == value) {
			if (group->renderFlags) {
				group->flags |= MeshFlags::MESH_FLAG_ALPHAHIDDEN;
			}
			else if (mesh->renderDesc.renderFlags & 0x1c00) {
				group->flags |= MeshFlags::MESH_FLAG_ALPHAHIDDEN;
			}
		}
		else if (1.0f != value) {
			if (group->renderFlags || (mesh->renderDesc.renderFlags & 0x1c00)) {
				group->flags |= MeshFlags::MESH_FLAG_ALPHAENABLE;
			}
		}

		if (group->renderFlags) {
			if (group->renderFlags & 0xc00) {
				group->flags |= MeshFlags::MESH_FLAG_ALPHAENABLE;
			}
		}
		else if (mesh->renderDesc.renderFlags & 0xc00) {
			group->flags |= MeshFlags::MESH_FLAG_ALPHAENABLE;
		}

		material->diffuse.a = value;
	}
	else if (type == Mesh_Colour::Power) {
		material->power = value;
	}

	return true;
}

// <LegoRR.exe @00483540>
void __cdecl Gods98::Mesh_SetIdentityMatrix(OUT Matrix4F* m)
{

	float* f = (float*)m;
	f[1*4+3] = 0.0f;
	f[1*4+2] = 0.0f;
	f[1*4+0] = 0.0f;
	f[0*4+3] = 0.0f;
	f[0*4+2] = 0.0f;
	f[0*4+1] = 0.0f;
	f[3*4+2] = 0.0f;
	f[3*4+1] = 0.0f;
	f[3*4+0] = 0.0f;
	f[2*4+3] = 0.0f;
	f[2*4+1] = 0.0f;
	f[2*4+0] = 0.0f;
	f[3*4+3] = 1.0f;
	f[2*4+2] = 1.0f;
	f[1*4+1] = 1.0f;
	f[0*4+0] = 1.0f;

}

// <LegoRR.exe @00483580>
bool32 __cdecl Gods98::Mesh_SetCurrentViewport(IDirect3DRMViewport* view)
{
	IDirect3DViewport* imview1;
	IDirect3DViewport3* imview;

	if (view->GetDirect3DViewport(&imview1) != D3DRM_OK) {
		Error_Warn(true, "Cannot 'GetDirect3DViewport'.");
		return false;
	}

	if (imview1->QueryInterface(IID_IDirect3DViewport3, (void**)&imview) != D3DRM_OK) {
		Error_Warn(true, "Cannot 'QueryInterface' 'IID_IDirect3DViewport3'.");
		RELEASE(imview1);
		return false;
	}

	RELEASE(imview1);

	if (lpIMDevice()->SetCurrentViewport(imview) != D3D_OK) {
		Error_Warn(true, "Cannot 'SetCurrentViewport'.");
		RELEASE(imview);
		return false;
	}

	RELEASE(imview);

	return true;
}

// <LegoRR.exe @00483600>
bool32 __cdecl Gods98::Mesh_SetCurrentGODSViewport(Viewport* vp)
{
	IDirect3DViewport* imview1;
	IDirect3DViewport3* imview;

	if (vp->lpVP->GetDirect3DViewport(&imview1) != D3DRM_OK) {
		Error_Warn(true, "Cannot 'GetDirect3DViewport'.");
		return false;
	}

	if (imview1->QueryInterface(IID_IDirect3DViewport3, (void**)&imview) != D3DRM_OK) {
		Error_Warn(true, "Cannot 'QueryInterface' 'IID_IDirect3DViewport3'.");
		RELEASE(imview1);
		return false;
	}

	RELEASE(imview1);

	if (lpIMDevice()->SetCurrentViewport(imview) != D3D_OK) {
		Error_Warn(true, "Cannot 'SetCurrentViewport'.");
		RELEASE(imview);
		return false;
	}

	RELEASE(imview);

	return true;
}

// <LegoRR.exe @00483690>

bool32 __cdecl Gods98::Mesh_SetTransform(D3DTRANSFORMSTATETYPE state, const Matrix4F* matrix)
{
	Matrix4F oldMatrix;
	Matrix4F newMatrix = *matrix;

	//DIRECTX DOCUMENTATION STATES CALLS TO 'SetTransform' SHOULD BE MINIMISED
	lpIMDevice()->GetTransform(state, reinterpret_cast<D3DMATRIX*>(&oldMatrix));

	if (oldMatrix.m[0][0] != newMatrix.m[0][0] ||
		oldMatrix.m[0][1] != newMatrix.m[0][1] ||
		oldMatrix.m[0][2] != newMatrix.m[0][2] ||
		oldMatrix.m[0][3] != newMatrix.m[0][3] ||
		oldMatrix.m[1][0] != newMatrix.m[1][0] ||
		oldMatrix.m[1][1] != newMatrix.m[1][1] ||
		oldMatrix.m[1][2] != newMatrix.m[1][2] ||
		oldMatrix.m[1][3] != newMatrix.m[1][3] ||
		oldMatrix.m[2][0] != newMatrix.m[2][0] ||
		oldMatrix.m[2][1] != newMatrix.m[2][1] ||
		oldMatrix.m[2][2] != newMatrix.m[2][2] ||
		oldMatrix.m[2][3] != newMatrix.m[2][3] ||
		oldMatrix.m[3][0] != newMatrix.m[3][0] ||
		oldMatrix.m[3][1] != newMatrix.m[3][1] ||
		oldMatrix.m[3][2] != newMatrix.m[3][2] ||
		oldMatrix.m[3][3] != newMatrix.m[3][3])
	{
		if (lpIMDevice()->SetTransform(state, const_cast<D3DMATRIX*>(reinterpret_cast<const D3DMATRIX*>(matrix))) != D3D_OK) {
			return false;
		}
	}

	return true;
}

// <LegoRR.exe @00483810>
bool32 __cdecl Gods98::Mesh_ChangeTextureStageState(D3DTEXTURESTAGESTATETYPE dwRenderStateType, uint32 dwRenderState)
{
	Error_Fatal(dwRenderStateType>=MESH_MAXTEXTURESTAGESTATES, "TextureStageState type is out of range");

	DWORD currValue;
	if (lpIMDevice()->GetTextureStageState(0, dwRenderStateType, &currValue) != D3D_OK) {
		Error_Warn(true, "Cannot 'GetTextureStageState'.");

		currValue = -1;
		//return false;
	}

	if (currValue != dwRenderState) {

		if (lpIMDevice()->SetTextureStageState(0, dwRenderStateType, dwRenderState) != D3D_OK) {
			Error_Warn(true, "Cannot 'SetTextureStageState'.");

			return false;
		}
		else {
			Mesh_TextureStateChangeData* data = &meshGlobs.stateData[dwRenderStateType];
			if (data->changed) {
				if (data->origValue == currValue) data->changed = false;
			}
			else {
				data->origValue = currValue;
				data->changed = true;
			}
		}

	}

	return true;
}


// <LegoRR.exe @004838b0>

void __cdecl Gods98::Mesh_StoreTextureAndMat(void)
{
	lpIMDevice()->GetLightState(D3DLIGHTSTATE_MATERIAL, &meshGlobs.oldMatIM);
	meshGlobs.currMatIM = meshGlobs.oldMatIM;

	if (!(mainGlobs.flags & 0x20)) {
		lpIMDevice()->GetTexture(0, &meshGlobs.oldTextureIM);
		meshGlobs.currTextureIM = meshGlobs.oldTextureIM;
		((HRESULT (__stdcall*)(IDirect3DDevice3*, D3DRENDERSTATETYPE, void*))(*(void***)lpIMDevice())[21])(lpIMDevice(), D3DRENDERSTATE_TEXTUREHANDLE, &meshGlobs.oldTextureRM);
		if (meshGlobs.oldTextureRM != 0) {
			lpIMDevice()->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, 0);
		}
	}
	else {
		lpIMDevice()->GetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, &meshGlobs.oldTextureRM);
		meshGlobs.currTextureRM = meshGlobs.oldTextureRM;
	}
}

// <LegoRR.exe @00483940>
void __cdecl Gods98::Mesh_RestoreTextureAndMat(void)
{
	bool32 ok = true; // Assigned, but never used or returned.

	if (meshGlobs.currMatIM != meshGlobs.oldMatIM) {
		//SET OLD MATERIAL
		if (lpIMDevice()->SetLightState(D3DLIGHTSTATE_MATERIAL, meshGlobs.oldMatIM) != D3D_OK) {
			Error_Warn(true, "Cannot 'SetLightState' for old D3DIM material.");

			ok = false;
		}
	}

	if (!(mainGlobs.flags & 0x20)) {

		if (meshGlobs.currTextureIM != meshGlobs.oldTextureIM) {
			//SET OLD TEXTURE
			if (lpIMDevice()->SetTexture(0, meshGlobs.oldTextureIM) != D3D_OK) {
				Error_Warn(true, "Cannot 'SetTexture' for old D3DIM texture.");

				ok = false;
			}
		}

		//SET OLD RETAINED MODE TEXTURE
		if (meshGlobs.oldTextureRM != 0) {
			lpIMDevice()->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, meshGlobs.oldTextureRM);
		}
	}
	else {
		lpIMDevice()->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, meshGlobs.oldTextureRM);
	}
}

// <LegoRR.exe @004839c0>
bool32 __cdecl Gods98::Mesh_RenderMesh(Mesh* mesh, const Matrix4F* matWorld, bool32 alphaBlend)
{
	bool32 ok = true;

	//RENDER ALL GROUPS WITHOUT FLAGS CHANGED FISRT
	for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
		Mesh_Group* group = &mesh->groupList[loop];

		if (Mesh_CanRenderGroup(group)) {

			if (!group->renderFlags) {
				if (!Mesh_RenderGroup(mesh, group, matWorld, alphaBlend)) {
					ok = false;
				}
			}
		}
	}

	//RENDER ALL GROUPS WITH FLAGS CHANGED
	for (uint32 loop = 0; loop < mesh->groupCount; loop++) {
		Mesh_Group* group = &mesh->groupList[loop];

		if (Mesh_CanRenderGroup(group)) {

			if (group->renderFlags) {
				if (!Mesh_RenderGroup(mesh, group, matWorld, alphaBlend)) {
					ok = false;
				}
			}
		}
	}

	return ok;
}

// <LegoRR.exe @00483a70>
bool32 __cdecl Gods98::Mesh_CanRenderGroup(const Mesh_Group* group)
{
	return (!(group->flags & MeshFlags::MESH_FLAG_HIDDEN) && !(group->flags & MeshFlags::MESH_FLAG_ALPHAHIDDEN));
}

// <LegoRR.exe @00483a90>
bool32 __cdecl Gods98::Mesh_RenderGroup(Mesh* mesh, Mesh_Group* group, const Matrix4F* matWorld, bool32 alphaBlend)
{
	bool32 ok = true;

	//COULD RUN THROUGH ALL GROUPS WITHOUT INDIVIDUAL RENDERING FLAGS
	//THEN RENDER GROUPS WITH RENDERING FLAGS ALTERED

	//bool32 flagsChanged = Mesh_SetGroupRenderDesc(mesh, group, matWorld, alphaBlend);

	Mesh_SetGroupRenderDesc(mesh, group, matWorld, alphaBlend);

	//if (!Mesh_RenderTriangleList(group->matHandle, group->imText, Mesh_RenderFlags::MESH_RENDERFLAGS_DEFAULT,
	//							 group->vertices, group->vertexCount, group->faceData, group->faceDataSize))
	//{
	//	ok = false;
	//}

	//SET THE MATERIAL FOR RENDER - SEE END OF FILE
	if (!Mesh_SetMaterial(&group->material)) {
		ok = false;
	}

	/// NEW GODS98: new functionality not present in LegoRR
	/*if (mesh->textureRenderCallback) {
		sint32 frame = (mesh->textureRenderCallback(mesh->textureRenderCallbackData));
		if (frame != -1) Mesh_SetTextureTime2(mesh, (real32)frame);

	}*/

	if (!Mesh_RenderTriangleList(meshGlobs.matHandle, group->imText, Mesh_RenderFlags::MESH_RENDERFLAGS_DEFAULT,
								 group->vertices, group->vertexCount, group->faceData, group->faceDataSize))
	{
		ok = false;
	}

	//if (flagsChanged) { //RESTORE PARENT MESH STATES
	//	Mesh_SetRenderDesc(mesh->renderDesc.renderFlags, matWorld, alphaBlend);
	//}

	return ok;
}

// <LegoRR.exe @00483b00>

bool32 __cdecl Gods98::Mesh_SetGroupRenderDesc(Mesh* mesh, Mesh_Group* group, const Matrix4F* matWorld, bool32 alphaBlend)
{
	if (((uint8)mainGlobs.flags & 0x20) == 0) {
		if (((group->flags & 0x100000) == 0) || (group->imText == (IDirect3DTexture2*)0x0)) {
			Mesh_ChangeTextureStageState(D3DTSS_COLOROP, D3DTOP_MODULATE);
		}
		else {
			Mesh_ChangeTextureStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		}
	}
	if ((group->flags & 0x400000) != 0) {
		Graphics_ChangeRenderState(D3DRENDERSTATE_COLORKEYENABLE, 1);
	}
	else {
		Graphics_ChangeRenderState(D3DRENDERSTATE_COLORKEYENABLE, 0);
	}
	if (group->renderFlags != 0) {
		Mesh_SetRenderDesc(group->renderFlags, matWorld, alphaBlend);
		return true;
	}
	return false;
}

// <LegoRR.exe @00483b70>

bool32 __cdecl Gods98::Mesh_RenderTriangleList(D3DMATERIALHANDLE matHandle, IDirect3DTexture2* texture, Mesh_RenderFlags renderFlags,
											   Mesh_Vertex* vertices, uint32 vertexCount, uint16* faceData, uint32 indexCount)
{
	bool32 ok = true;
	IDirect3DDevice2* device2;

	//TEXTURES
	if (!(mainGlobs.flags & 0x20)) {
		if (texture != meshGlobs.currTextureIM) {
			//SET NEW TEXTURE
			if (lpIMDevice()->SetTexture(0, texture) != D3D_OK) {
				Error_Warn(true, "Cannot 'SetTexture' for new D3DIM texture.");
				ok = false;
			}
			else {
				meshGlobs.currTextureIM = texture;
			}
		}
	}
	else {
		D3DTEXTUREHANDLE textureHandle = 0; // just a DWORD

		if (texture) {
			//QUERY INTERFACE FOR OLD DEVICE AND GET HANDLE
			lpIMDevice()->QueryInterface(IID_IDirect3DDevice2, (void**)&device2);
			texture->GetHandle(device2, &textureHandle);
			if (device2) {
				device2->Release();
				device2 = nullptr;
			}
		}

		if (textureHandle != meshGlobs.currTextureRM) {
			//SET NEW TEXTURE
			Graphics_ChangeRenderState(D3DRENDERSTATE_TEXTUREHANDLE, textureHandle);
			meshGlobs.currTextureRM = textureHandle;
		}
	}

	//MATERIAL
	if (matHandle != meshGlobs.currMatIM) {
		//SET NEW MATERIAL
		if (lpIMDevice()->SetLightState(D3DLIGHTSTATE_MATERIAL, matHandle) != D3D_OK) {
			Error_Warn(true, "Cannot 'SetLightState' for new D3DIM material.");
			ok = false;
		}
		else {
			meshGlobs.currMatIM = matHandle;
		}
	}

	//RENDER PRIMITIVE
	if (lpIMDevice()->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, renderFlags,
										   vertices, vertexCount, faceData, indexCount, 0) != D3D_OK)
	{
		Error_Warn(true, "Cannot 'DrawIndexedPrimitive'.");
		ok = false;
	}

	return ok;
}

/*
/// NEW GODS98: Feature not present in LegoRR
// <unused>
void __cdecl Gods98::Mesh_SetAmbientLight(real32 r, real32 g, real32 b)
{
	if (r > 1.0f) r = 1.0f;
	if (g > 1.0f) g = 1.0f;
	if (b > 1.0f) b = 1.0f;
	if (r < 0.0f) r = 0.0f;
	if (g < 0.0f) g = 0.0f;
	if (b < 0.0f) b = 0.0f;

	meshGlobs.ambientLight = ((uint32)(r * 255.0f) << 16) | ((uint32)(g * 255.0f) << 8) | ((uint32)(b * 255.0f));
}
*/

#pragma endregion

// Mesh_ParseLWO's x87 spill choice and stack-slot packing depend on the module's total symbol
// count (period 512, measured); these 494 pads give stock's code without moving any other function.
VC5_SYMPAD_Y(128, 902146); VC5_SYMPAD_Y(128, 952146); VC5_SYMPAD_Y(128, 1002146); VC5_SYMPAD_Y(110, 1052146);



VC5_SYMPAD_Y(17, 8998);

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @005405dc>
__declspec(selectany) char unused_005405dc[524] = { 0 };
}
