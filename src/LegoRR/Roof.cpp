// Roof.cpp : 
//

#include "Roof.h"
#include "../Gods98/Containers.h"
#include "../platform/d3drm.h"
#include "../Gods98/Maths.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00552180>
__declspec(selectany) Roof_Globs roofGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00462da0>
bool32 __cdecl LegoRR::Roof_Initialise(Gods98::Container* contRoot, sint32 width, sint32 height)
{
	// Make mesh from base container, check if its successful afterwards
	roofGlobs.contMesh = Gods98::Container_MakeMesh2(contRoot, Gods98::Container_MeshType::Immediate);

	if (roofGlobs.contMesh != nullptr) {
		// clear textures and set up counter for looping through grid
		roofGlobs.texture = nullptr;
		uint32 count = height * width;
		roofGlobs.hidden = 0;
		roofGlobs.grid = (RoofBlock*)Gods98::Mem_Alloc(count * sizeof(RoofBlock));
		// if we were able to create the grid start looping through it
		if (roofGlobs.grid != nullptr) {
			for (uint32_t i = 0; i < count; i++){
				// group index is set to 0 and set the roof to hidden
				roofGlobs.grid[i].groupID = 0;
				*(uint8*)&roofGlobs.grid[i].flags = ROOF_FLAG_HIDDEN;
			}
			// Setup roof object
			roofGlobs.needsUpdate = TRUE;
			roofGlobs.dimensions.width = width;
			roofGlobs.dimensions.height = height;
			roofGlobs.visibleCount = 0;
			return TRUE;
		}
		// Clean up obj
		Gods98::Container_Remove(roofGlobs.contMesh);
	}
	return FALSE;
}

// <LegoRR.exe @00462e60>
bool32 __cdecl LegoRR::Roof_SetTexture(const char* filename)
{
	// Clear existing texture if it exists
	if (roofGlobs.texture != nullptr) {
		Container_FreeTexture(roofGlobs.texture);
	}

	// Attempt to load in texture from file
	roofGlobs.texture = Gods98::Container_LoadTexture2(filename, TRUE, nullptr, nullptr);
	if (roofGlobs.texture != nullptr) {
		// Grab container group and set textures
		uint32 count = Gods98::Container_Mesh_GetGroupCount(roofGlobs.contMesh);
		uint32 groupID = 0;
		for (; groupID < count; groupID++) {
			Container_Mesh_SetTexture(roofGlobs.contMesh, groupID, roofGlobs.texture);
		}
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @00462ed0>
void __cdecl LegoRR::Roof_Shutdown(void)
{
	// Free up memory, containers, and textures
	if (roofGlobs.grid != nullptr) {
		Gods98::Mem_Free(roofGlobs.grid);
	}
	roofGlobs.grid = nullptr;
	if (roofGlobs.contMesh != nullptr) {
		Gods98::Container_Remove(roofGlobs.contMesh);
	}
	roofGlobs.contMesh = nullptr;
	Gods98::Container_FreeTexture(roofGlobs.texture);
}

// <LegoRR.exe @00462f20>
void __cdecl LegoRR::Roof_SetBlockRoofVertices(uint32 bx, uint32 by, const Vector3F* vertPos0, const Vector3F* vertPos1, const Vector3F* vertPos2, const Vector3F* vertPos3)
{
	RoofBlock* locRoofBlock;
	Vector3F zeroNormal;
	bool32 shiftVertices;
	Vertex vertices[4];

	locRoofBlock = &roofGlobs.grid[by * roofGlobs.dimensions.width + bx];
	zeroNormal.x = 0.0f;
	zeroNormal.y = 0.0f;
	zeroNormal.z = 0.0f;
	shiftVertices = FALSE;

	if (*(uint8*)&locRoofBlock->flags & ROOF_FLAG_HIDDEN) {
		uint32 faceData[6] = { 0,1,3,1,2,3 };
		locRoofBlock->groupID = Gods98::Container_Mesh_AddGroup(roofGlobs.contMesh, 4, 2, 3, faceData);
		if (locRoofBlock->groupID != -1) {
			Gods98::Container_Mesh_SetTexture(roofGlobs.contMesh, locRoofBlock->groupID, roofGlobs.texture);
			Gods98::Container_Mesh_SetPerspectiveCorrection(roofGlobs.contMesh, locRoofBlock->groupID, TRUE);
			Gods98::Container_Mesh_HideGroup(roofGlobs.contMesh, locRoofBlock->groupID, TRUE);
			*(uint8*)&locRoofBlock->flags &= (uint8)~ROOF_FLAG_HIDDEN;
		}
	}

	roofGlobs.needsUpdate = TRUE;
	*(uint8*)&locRoofBlock->flags |= (uint8)ROOF_FLAG_NEEDUPDATE;

	if (vertPos0->z < vertPos2->z) {
		if (vertPos0->z > vertPos1->z || vertPos0->z > vertPos3->z) shiftVertices = TRUE;
	}
	else {
		if (vertPos2->z > vertPos1->z || vertPos2->z > vertPos3->z) shiftVertices = TRUE;
	}

	if (shiftVertices) {
		vertices[3].position = *vertPos1;
		vertices[2].position = *vertPos2;
		vertices[1].position = *vertPos3;
		vertices[0].position = *vertPos0;
		*(uint8*)&locRoofBlock->flags |= (uint8)ROOF_FLAG_SHIFTVERTICES;
	}
	else {
		vertices[3].position = *vertPos0;
		vertices[2].position = *vertPos1;
		vertices[1].position = *vertPos2;
		vertices[0].position = *vertPos3;
		*(uint8*)&locRoofBlock->flags &= (uint8)~ROOF_FLAG_SHIFTVERTICES;
	}

	vertices[3].normal = zeroNormal;
	vertices[2].normal = zeroNormal;
	vertices[1].normal = zeroNormal;
	vertices[0].normal = zeroNormal;

	vertices[3].colour = 0xffffffff;
	vertices[2].colour = 0xffffffff;
	vertices[1].colour = 0xffffffff;
	vertices[0].colour = 0xffffffff;
	vertices[3].tuv.x = 0.0f;
	vertices[3].tuv.y = 1.0f;
	vertices[2].tuv.x = 1.0f;
	vertices[2].tuv.y = 1.0f;
	vertices[1].tuv.x = 1.0f;
	vertices[1].tuv.y = 0.0f;
	vertices[0].tuv.x = 0.0f;
	vertices[0].tuv.y = 0.0f;
	Gods98::Container_Mesh_SetVertices(roofGlobs.contMesh, locRoofBlock->groupID, 0, 4, vertices);
}

// <LegoRR.exe @00463230>
void __cdecl LegoRR::Roof_Update(void)
{
	RoofBlock* locRoofBlock;
	uint32 dirIndex;
	Vector3F worldPos;
	Vertex vertices[4];

	if (roofGlobs.needsUpdate != 0) {
		roofGlobs.needsUpdate = 0;
		for (uint32 y = 0; y < roofGlobs.dimensions.height; y++) {
			for (uint32 x = 0; x < roofGlobs.dimensions.width; x++) {
				locRoofBlock = &roofGlobs.grid[y * roofGlobs.dimensions.width + x];
				if (locRoofBlock->flags & ROOF_FLAG_NEEDUPDATE) {
					Point2I DIRECTIONS_4X4[4][4] = {
					{ {0,0}, {-1, 0}, {0, 1}, {-1,1} },
					{ {0,0}, { 1, 0}, {1, 1}, { 0,1} },
					{ {0,0}, { 0,-1}, {1,-1}, { 1,0} },
					{ {0,0}, {-1,-1}, {0,-1}, {-1,0} }
					};
					Gods98::Container_Mesh_GetVertices(roofGlobs.contMesh, locRoofBlock->groupID, 0, 4, vertices);
					for (uint32 i = 0; i < 4; i++) {
						if (locRoofBlock->flags & ROOF_FLAG_SHIFTVERTICES) {
							dirIndex = (i - 1) & 3;
						}
						else {
							dirIndex = i;
						}
						for (uint32 j = 0; j < 4; j++) {
							if (Roof_GetBlockPlaneNormal(x + DIRECTIONS_4X4[dirIndex][j].x, DIRECTIONS_4X4[dirIndex][j].y + y, &worldPos)) {
								Gods98::Maths_Vector3DAdd(&vertices[i].normal, &vertices[i].normal, &worldPos);
							}
						}
						Gods98::Maths_Vector3DNormalize(&vertices[i].normal);
					}
					Gods98::Container_Mesh_SetVertices(roofGlobs.contMesh, locRoofBlock->groupID, 0, 4, vertices);
					*(uint8*)&locRoofBlock->flags &= (uint8)~ROOF_FLAG_NEEDUPDATE;
				}
			}
		}
	}
}

// <LegoRR.exe @004634b0>
void __cdecl LegoRR::Roof_Hide(bool32 hide)
{
	// Check if roof is already hidden, if not, hide it
	if (roofGlobs.hidden != hide) {
		roofGlobs.hidden = hide;
		if (hide != 0) {
			Gods98::Container_Hide(roofGlobs.contMesh, TRUE);
			return;
		}
		Container_Hide(roofGlobs.contMesh, FALSE);
	}
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Roof_AddVisibleBlock(uint32 bx, uint32 by)
{
	RoofBlock* block;
	int idx;
	
	idx = (by * roofGlobs.dimensions.width) + bx;
	block = roofGlobs.grid + idx;
	Gods98::Container_Mesh_HideGroup(roofGlobs.contMesh, roofGlobs.grid[idx].groupID, FALSE);
	roofGlobs.visibleTable[roofGlobs.visibleCount] = block;
	roofGlobs.visibleCount = roofGlobs.visibleCount + 1;
}

// <LegoRR.exe @00463540>
void __cdecl LegoRR::Roof_HideAllVisibleBlocks(void)
{
	// If any blocks visable clear them out
	for(uint32 i = 0; i < roofGlobs.visibleCount; i++) {
		Gods98::Container_Mesh_HideGroup(roofGlobs.contMesh, roofGlobs.visibleTable[i]->groupID, TRUE);
	}
	roofGlobs.visibleCount = 0;
}

// <LegoRR.exe @00463590>
bool32 __cdecl LegoRR::Roof_GetBlockPlaneNormal(uint32 bx, uint32 by, OUT Vector3F* normal)
{
	Vector3F normal1;
	Vector3F normal2;
	Vertex vertices[4];

	if (bx < (uint32)roofGlobs.dimensions.width && by < (uint32)roofGlobs.dimensions.height) {
		RoofBlock* locRoofBlock = &roofGlobs.grid[by * roofGlobs.dimensions.width + bx];
		if (!(locRoofBlock->flags & ROOF_FLAG_HIDDEN)) {
			Gods98::Container_Mesh_GetVertices(roofGlobs.contMesh, locRoofBlock->groupID, 0, 4, vertices);
			Gods98::Maths_PlaneNormal(&normal1, &vertices[0].position, &vertices[1].position, &vertices[2].position);
			Gods98::Maths_PlaneNormal(&normal2, &vertices[2].position, &vertices[3].position, &vertices[0].position);
			Gods98::Maths_Vector3DAdd(normal, &normal1, &normal2);
			Gods98::Maths_Vector3DNormalize(normal);
			return TRUE;
		}
	}
	return FALSE;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00552970>
__declspec(selectany) char unused_00552970[16] = { 0 };
}
