// Detail.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Viewports.h"

#include "Detail.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040b310>
/// Load a grid of textures named "<base><x><y>.bmp" (one hex digit each) into a texture set.

LegoRR::Detail_TextureSet* __cdecl LegoRR::Detail_LoadTextureSet(const char* textureBaseName, uint32 width, uint32 height)
{
	char buff[1024];
	uint32 x, y;

	Detail_TextureSet* textureSet = (Detail_TextureSet*)std::malloc(sizeof(Detail_TextureSet));
	if (textureSet != nullptr) {
		if ((textureSet->gridSurfaces = (Gods98::Container_Texture**)std::malloc(width * height * sizeof(Gods98::Container_Texture*))) != nullptr) {
			textureSet->gridSize.width = width;
			textureSet->gridSize.height = height;
			for (y = 0; y < height; y++) {
				for (x = 0; x < width; x++) {
					std::sprintf(buff, "%s%0.1x%0.1x.bmp", textureBaseName, x, y);
					textureSet->gridSurfaces[y * width + x] = Gods98::Container_LoadTexture2(buff, true, nullptr, nullptr);
				}
			}
		}
		else {
			std::free(textureSet);
			textureSet = nullptr;
		}
	}
	return textureSet;
}

// <LegoRR.exe @0040b410>
/// Free all textures in a texture set, then the set itself.
void __cdecl LegoRR::Detail_FreeTextureSet(Detail_TextureSet* textureSet)
{
	for (uint32 y = 0; y < (uint32)textureSet->gridSize.height; y++) {
		for (uint32 x = 0; x < (uint32)textureSet->gridSize.width; x++) {
			Gods98::Container_FreeTexture(textureSet->gridSurfaces[y * textureSet->gridSize.width + x]);
		}
	}
	Gods98::Mem_Free(textureSet->gridSurfaces);
	Gods98::Mem_Free(textureSet);
}

// <LegoRR.exe @0040b470>
/// Rate how visible a block quad is on screen: projected area of its two triangles, scaled
/// down by 0.25 for each corner outside the viewport (or the depth range). Returns 0 when
/// all corners are outside.
real32 __cdecl LegoRR::Detail_GetBlockScreenVisibility(const Vector3F* vertPoses, Gods98::Viewport* view, const Point2F* viewportSize, bool32 isClose)
{
	Vector4F transforms[4];
	Vector3F screenPts[4]; // z is never written.
	real32 result = 0.0f;
	real32 scale = 1.0f;

	for (uint32 i = 0; i < 4; i++) {
		Gods98::Viewport_Transform(view, &transforms[i], &vertPoses[i]);
		screenPts[i].x = transforms[i].x / transforms[i].w;
		screenPts[i].y = transforms[i].y / transforms[i].w;
	}

	if (!isClose) {
		for (uint32 i = 0; i < 4; i++) {
			if (screenPts[i].x < 0.0f) {
				scale -= 0.25f;
			}
			else if (screenPts[i].y < 0.0f) {
				scale -= 0.25f;
			}
			else if (screenPts[i].x > viewportSize->x) {
				scale -= 0.25f;
			}
			else if (screenPts[i].y > viewportSize->y) {
				scale -= 0.25f;
			}
			else if (transforms[i].z > transforms[i].w || transforms[i].z < 0.0f) {
				scale -= 0.25; // (double constant in vanilla)
			}
		}
	}

	if (scale > 0.0f) {
		const real32 area1 = Gods98::Maths_TriangleAreaZ(&screenPts[2], &screenPts[1], &screenPts[0], false);
		const real32 area2 = Gods98::Maths_TriangleAreaZ(&screenPts[0], &screenPts[3], &screenPts[2], false);
		result = (area2 + area1) * scale;
	}
	return result;
}

// <LegoRR.exe @0040b5f0>
/// Load the two detail meshes (b falls back to a), scale them to block size, hide them,
/// and mirror the UVs of the second mesh.
LegoRR::Detail_Mesh* __cdecl LegoRR::Detail_LoadMeshes(Gods98::Container* cont, const char* meshName_a, const char* meshName_b, real32 blockSize, Detail_TextureSet* textureSet)
{
	if (meshName_b == nullptr) meshName_b = meshName_a;

	Detail_Mesh* detailMesh = (Detail_Mesh*)Gods98::Mem_Alloc(sizeof(Detail_Mesh));
	if (detailMesh != nullptr) {
	detailMesh->promesh_ab[0] = Gods98::Container_Load(cont, meshName_a, "LWO:NOTEXTURE", true);
	if (detailMesh->promesh_ab[0] != nullptr) {

	detailMesh->promesh_ab[1] = Gods98::Container_Load(cont, meshName_b, "LWO:NOTEXTURE", true);
	if (detailMesh->promesh_ab[1] == nullptr) {
		detailMesh->promesh_ab[1] = Gods98::Container_Load(cont, meshName_a, "LWO:NOTEXTURE", true);
	}

	const real32 scale = blockSize * 0.01f;
	detailMesh->cloneCount = 0;
	detailMesh->BlockSize = blockSize;
	detailMesh->textureSet = textureSet;

	for (uint32 i = 0; i < 2; i++) {
		Gods98::Container_Mesh_Scale(detailMesh->promesh_ab[i], scale, scale, scale);
		Gods98::Container_Mesh_SetPerspectiveCorrection(detailMesh->promesh_ab[i], 0, true);
		Gods98::Container_Hide(detailMesh->promesh_ab[i], true);
		for (uint32 j = 0; j < 100; j++) {
			detailMesh->clones_ab[i][j] = nullptr;
		}
	}

	for (uint32 i = 0; i < 2; i++) {
		uint32 vertexCount;
		bool32 flipU, flipV;
		if (i == 0) { flipU = false; flipV = false; }
		else { flipU = true; flipV = true; }
		Gods98::Container_Mesh_GetGroup(detailMesh->promesh_ab[i], 0, &vertexCount, nullptr, nullptr, nullptr, nullptr);
		Vertex* vertices = (Vertex*)Gods98::Mem_Alloc(vertexCount * sizeof(Vertex));
		Gods98::Container_Mesh_GetVertices(detailMesh->promesh_ab[i], 0, 0, vertexCount, vertices);
		for (uint32 j = 0; j < vertexCount; j++) {
			if (flipU) vertices[j].tu = 1.0f - vertices[j].tu;
			if (flipV) vertices[j].tv = 1.0f - vertices[j].tv;
		}
		Gods98::Container_Mesh_SetVertices(detailMesh->promesh_ab[i], 0, 0, vertexCount, vertices);
		Gods98::Mem_Free(vertices);
	}
	return detailMesh;
	}
	Gods98::Mem_Free(detailMesh);
	}
	return nullptr;
}

// <LegoRR.exe @0040b7d0>
/// Remove all clones and both detail meshes, then free the structure.
void __cdecl LegoRR::Detail_FreeMesh(Detail_Mesh* detailMesh)
{
	if (detailMesh != nullptr) {
		Detail_RemoveAllClones(detailMesh);
		for (uint32 i = 0; i < 2; i++) {
			Gods98::Container_Remove(detailMesh->promesh_ab[i]);
		}
		Gods98::Mem_Free(detailMesh);
	}
}

// <LegoRR.exe @0040b810>
/// Remove all detail mesh clones placed this frame.
void __cdecl LegoRR::Detail_RemoveAllClones(Detail_Mesh* detailMesh)
{
	detailMesh->cloneCount = 0;
	for (uint32 i = 0; i < 2; i++) {
		for (uint32 j = 0; j < 100; j++) {
			if (detailMesh->clones_ab[i][j] != nullptr) {
				Gods98::Container_Remove(detailMesh->clones_ab[i][j]);
				detailMesh->clones_ab[i][j] = nullptr;
			}
		}
	}
}

// <LegoRR.exe @0040b850>
/// Get the texture for a surface texture index (low nibble = row, high nibble = column).
Gods98::Container_Texture* __cdecl LegoRR::Detail_GetTexture(Detail_TextureSet* textureSet, SurfaceTexture texture)
{
	if (textureSet != nullptr) {
		uint32 x = (uint32)texture >> 4;
		uint32 y = (uint32)texture & 0xf;
		return textureSet->gridSurfaces[y * textureSet->gridSize.width + x];
	}
	return nullptr;
}

// <LegoRR.exe @0040b880>
/// Place a pair of detail mesh clones (one per triangle) over a block's 4 vertices.
void __cdecl LegoRR::Detail_PlaceBlockClones(Detail_Mesh* detailMesh, const Vector3F* vectPoses4, SurfaceTexture texture, uint8 direction, real32 scaleZ, real32 brightness)
{
	Gods98::Container* contClones[2];
	uint32 i;

	if (detailMesh != nullptr) {
		real32 blockSize = detailMesh->BlockSize;
		uint32 VERT_INDEXES[4][3] = {
			{ 3, 0, 2 },
			{ 0, 1, 3 },
			{ 1, 2, 0 },
			{ 2, 3, 1 },
		};
		Gods98::Container_Texture* contTexture = Detail_GetTexture(detailMesh->textureSet, texture);

		for (i = 0; i < 2; i++) {
			detailMesh->clones_ab[i][detailMesh->cloneCount] = Gods98::Container_Clone(detailMesh->promesh_ab[i]);
			contClones[i] = detailMesh->clones_ab[i][detailMesh->cloneCount];
		}

		const uint32* idx = VERT_INDEXES[direction];
		Detail_Sub1_Transform(contClones[0], blockSize, &vectPoses4[idx[0]], &vectPoses4[idx[1]], &vectPoses4[idx[2]],
							  scaleZ, brightness, contTexture, DETAIL_TRANSFORM_FLAG_NONE);

		// Rotate direction by 180 degrees.
		idx = VERT_INDEXES[(direction + 2) % 4];
		Detail_Sub1_Transform(contClones[1], blockSize, &vectPoses4[idx[0]], &vectPoses4[idx[1]], &vectPoses4[idx[2]],
							  scaleZ, brightness, contTexture, DETAIL_TRANSFORM_FLAG_NONE);

		detailMesh->cloneCount++;
	}
}

// <LegoRR.exe @0040ba00>
/// Fit a detail clone onto a triangle, texture it, apply scale/brightness and optional fixed rotations.
void __cdecl LegoRR::Detail_Sub1_Transform(Gods98::Container* cont, real32 blockSize, const Vector3F* p1, const Vector3F* p2, const Vector3F* p3,
										   real32 scaleZ, real32 brightness, Gods98::Container_Texture* contTexture, Detail_TransformFlags transformFlags)
{
	Detail_FitCloneToTriangle(cont, blockSize, p1, p2, p3);
	Gods98::Container_Hide(cont, false);

	for (uint32 groupID = 0; groupID < Gods98::Container_Mesh_GetGroupCount(cont); groupID++) {
		Gods98::Container_Mesh_SetTexture(cont, groupID, contTexture);
	}

	Gods98::Container_AddTranslation(cont, Gods98::Container_Combine::Before, -0.02f, -0.02f, 0.0f);
	Gods98::Container_AddScale(cont, Gods98::Container_Combine::Before, 1.015f, 1.015f, scaleZ);
	Gods98::Container_SetColourAlpha(cont, brightness, brightness, brightness, 1.0f);

	const real32 deg90 = 1.5707964f; // 0x3fc90fdb
	if (transformFlags & DETAIL_ROTATE_FLAG_X1_DEG90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 1.0f, 0.0f, 0.0f, deg90);
	if (transformFlags & DETAIL_ROTATE_FLAG_X1_DEGM90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 1.0f, 0.0f, 0.0f, -deg90);
	if (transformFlags & DETAIL_ROTATE_FLAG_Y1_DEG90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f, deg90);
	if (transformFlags & DETAIL_ROTATE_FLAG_Y1_DEGM90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 1.0f, 0.0f, -deg90);
	if (transformFlags & DETAIL_ROTATE_FLAG_Z1_DEG90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 0.0f, 1.0f, deg90);
	if (transformFlags & DETAIL_ROTATE_FLAG_Z1_DEGM90)
		Gods98::Container_AddRotation(cont, Gods98::Container_Combine::Before, 0.0f, 0.0f, 1.0f, -deg90);
	if (transformFlags & DETAIL_TRANSLATE_FLAG_YM10)
		Gods98::Container_AddTranslation(cont, Gods98::Container_Combine::After, 0.0f, -10.0f, 0.0f);
	if (transformFlags & DETAIL_TRANSLATE_FLAG_Y10)
		Gods98::Container_AddTranslation(cont, Gods98::Container_Combine::After, 0.0f, 10.0f, 0.0f);
}

namespace LegoRR {
// Stock pushes p1->y and p1->z to Container_SetPosition through the FPU (fld; push ecx; fstp),
// which VC5 only does for a float returned by an inline function.
static __inline real32 Detail_Inline_Y(const Vector3F* v) { return v->y; }
static __inline real32 Detail_Inline_Z(const Vector3F* v) { return v->z; }
}

// <LegoRR.exe @0040bb90>
/// Orient and position a clone on triangle p1,p2,p3, then skew it so the unit mesh spans the triangle.
void __cdecl LegoRR::Detail_FitCloneToTriangle(Gods98::Container* cont, real32 blockSize, const Vector3F* p1, const Vector3F* p2, const Vector3F* p3)
{

	// Stock form: the maths is done on locals that are never address-taken (VC5 drops the dead
	// up.x store and keeps it on the x87 stack), with the inline Maths helpers, and the
	// InverseTransform outputs are separate vectors (VC5 packs all five into the same 0x18 bytes).
	Vector3F up, dir, t, a, b;
	Gods98::Maths_Vector3DSubtract(&up, p2, p1);
	real32 lenUp = Gods98::Maths_Vector3DModulus(&up);
	Gods98::Maths_Vector3DSubtract(&t, p3, p2);
	Gods98::Maths_Vector3DCrossProduct(&dir, &up, &t);
	real32 lenDir = Gods98::Maths_Vector3DModulus(&dir);
	real32 invUp = 1.0f / lenUp;
	real32 invDir = 1.0f / lenDir;

	Gods98::Container_SetOrientation(cont, nullptr, -(invDir * dir.x), -(invDir * dir.y), -(invDir * dir.z),
									 invUp * up.x, invUp * up.y, invUp * up.z);
	Gods98::Container_SetPosition(cont, nullptr, p1->x, Detail_Inline_Y(p1), Detail_Inline_Z(p1));

	Gods98::Container_InverseTransform(cont, &a, p2);
	Gods98::Container_InverseTransform(cont, &b, p3);

	Matrix4F matrix;
	Detail_MakeTriangleSkewMatrix(&matrix, blockSize, blockSize, a.y, b.x, b.y);
	Gods98::Container_AddTransform(cont, Gods98::Container_Combine::Before, &matrix);

}

// <LegoRR.exe: no separate copy>
/// Build the skew matrix mapping a unit block mesh onto a triangle in local space.
void __cdecl LegoRR::Detail_MakeTriangleSkewMatrix(OUT Matrix4F* m, real32 blockWidth, real32 blockHeight, real32 invxP2_y, real32 invxP3_x, real32 invxP3_y)
{
	const real32 val1 = invxP3_x / blockWidth;

	m->m[0][3] = 0.0f;
	m->m[0][2] = 0.0f;
	m->m[1][3] = 0.0f;
	m->m[1][2] = 0.0f;
	m->m[1][0] = 0.0f;
	m->m[2][3] = 0.0f;
	m->m[2][1] = 0.0f;
	m->m[2][0] = 0.0f;
	m->m[3][2] = 0.0f;
	m->m[3][1] = 0.0f;
	m->m[3][0] = 0.0f;
	m->m[3][3] = 1.0f;
	m->m[2][2] = 1.0f;
	m->m[0][0] = val1;
	m->m[1][1] = invxP2_y / blockHeight;
	m->m[0][1] = (invxP3_y / invxP3_x) * val1;
}

#pragma endregion
