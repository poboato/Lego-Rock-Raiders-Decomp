// Map3D.cpp : 
//

#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Materials.h"
#include "../Gods98/Viewports.h"
#include "Detail.h"

#include "Map3D.h"
VC5_SYMPAD_Y(9, 8999);
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(12, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a52c0>
ColourRGBF s_Map3D_HighlightColours[6] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.5f, 0.5f, 0.5f },
	{ 1.0f, 0.5f, 0.4f },
	{ 0.5f, 1.0f, 0.5f },
	{ 0.4f, 0.5f, 1.0f },
	{ 0.6f, 0.6f, 0.0f }
};
// <LegoRR.exe @004eaed0>
__declspec(selectany) Point2I s_SurfaceMap_Points10[10] = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0044e0c0>
/// Load a height map file and build the block surface mesh (one 4-vertex group per block),
/// with random UV wobble directions and per-block triangle split choice.
LegoRR::Map3D* __cdecl LegoRR::Map3D_Create(Gods98::Container* root, const char* filename, real32 blockSize, real32 roughLevel)
{
	MapFileInfo* mapFileInfo = (MapFileInfo*)Gods98::File_LoadBinary(filename, nullptr);
	if (mapFileInfo == nullptr)
		return nullptr;

	Map3D* map = (Map3D*)Gods98::Mem_Alloc(sizeof(Map3D));
	if (map != nullptr) {
		map->BlockSize = blockSize;
		map->RoughLevel = roughLevel;
		Map3D_MapFileGetSpecs(mapFileInfo, &map->gridWidth, &map->gridHeight);
		map->blockWidth = map->gridWidth - 1;
		map->blockHeight = map->gridHeight - 1;
		map->worldDimensions_fnegx.width  = -((real32)map->blockWidth * blockSize * 0.5f);
		map->textureSet = nullptr;
		map->worldDimensions_fnegx.height =  ((real32)map->blockHeight * blockSize * 0.5f);
		// A loop, not memset: VC5 turns it into the same rep stos, but sets edi before ecx/eax as
		// stock does (memset gives the reverse order).
		for (uint32 i = 0; i < MAP3D_MAXTEXTURES; i++) {
			map->texsNum[i] = 0;
		}
		map->flagsMap = MAP3D_FLAG_NONE;
		map->visibleBlocksNum = 0;
		map->uvBlocksNum = 0;
		map->peakZ = 0.0f;

		/// NOTE: Vanilla creates this material but never uses or releases it.
		map->material = Gods98::Material_Create(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);

		std::memset(map->transBlocks, 0, sizeof(map->transBlocks));
		std::memset(map->texsNoFade, 0, sizeof(map->texsNoFade));
		for (uint32 i = 0; i < MAP3D_MAXTRANSITIONBLOCKS; i++) {
			map->transBlocks[i].groupID = -1; // Group not created yet.
		}

		map->transMesh = Gods98::Container_MakeMesh2(root, Gods98::Container_MeshType::Transparent);
		map->mesh = Gods98::Container_MakeMesh2(root, Gods98::Container_MeshType::Immediate);
		if (map->mesh != nullptr) {
			map->blocks3D = (Map3D_Block*)Gods98::Mem_Alloc(map->gridWidth * map->gridHeight * sizeof(Map3D_Block));
			if (map->blocks3D != nullptr) {
				const uint32 faceData[6] = { 0, 1, 3, 1, 2, 3 };

				for (uint32 i = 0; i < map->blockWidth * map->blockHeight; i++) {
					const uint32 groupID = Gods98::Container_Mesh_AddGroup(map->mesh, 4, 2, 3, faceData);
					Gods98::Container_Mesh_HideGroup(map->mesh, groupID, true);
					Gods98::Container_Mesh_SetQuality(map->mesh, groupID, Gods98::Container_Quality::Gouraud);
				}

				for (uint32 y = 0; y < map->gridHeight; y++) {
					for (uint32 x = 0; x < map->gridWidth; x++) {
						mapBlockValue(map, x, y).flags3D = (MAP3DBLOCK_FLAG_UNK_20|MAP3DBLOCK_FLAG_UNK_40);
						mapBlockValue(map, x, y).texture = TEXTURE_GROUND;
						Map3D_Block* block = &mapBlockValue(map, x, y); // stock takes the address before the call
						block->heightValue = (uint8)Map3D_MapFileBlockValue(mapFileInfo, x, y, map->gridWidth);
						Point2F* uv = &mapBlockValue(map, x, y).uvCoord;
						uv->x = Gods98::Maths_RandRange(0.0f, 1.0f);
						uv->y = Gods98::Maths_RandRange(0.0f, 1.0f);
						// The inline normalise (not a written-out invLen) is what lets VC5 load blocks3D
						// after the index for the highlight store below, as stock does.
						Gods98::Maths_Vector2DNormalise(uv);
						Point2F* uv2 = &mapBlockValue(map, x, y).uvCoord;
						uv2->x *= 0.3f;
						uv2->y *= 0.3f;
						mapBlockValue(map, x, y).highlight = WALLHIGHLIGHT_NONE;
					}
				}

				Map3D_InitRoughness(map);

				for (uint32 y = 0; y < map->blockHeight; y++) {
					for (uint32 x = 0; x < map->blockWidth; x++) {
						// Direct block expressions, no row pointers: stock keeps x and y on the stack here.
						// 00_11 first, and 10_01 built in two statements (minuend, then `-=`): that gives d10_01
						// stock's edi and its reading-order byte loads (a one-statement 10_01 lands in ecx).
						const sint32 diffxy00_11 = (sint32)mapBlockValue(map, x, y).heightValue - (sint32)mapBlockValue(map, x + 1, y + 1).heightValue;
						sint32 diffxy10_01 = (sint32)mapBlockValue(map, x + 1, y).heightValue;
						diffxy10_01 -= (sint32)mapBlockValue(map, x, y + 1).heightValue;
						if ((uint32)std::abs(diffxy00_11) < (uint32)std::abs(diffxy10_01)) {
							Map3D_SetBlockRotated(map, x, y, true);
						}
						else {
							Map3D_GenerateBlockPlaneNormals(map, x, y);
						}
					}
				}

				Gods98::Mem_Free(mapFileInfo);
				return map;
			}
			/// NOTE: Vanilla leaks transMesh (and material) on these failure paths.
			Gods98::Container_Remove(map->mesh);
		}
		Gods98::Mem_Free(map);
	}
	Gods98::Mem_Free(mapFileInfo);
	return nullptr;
}
// No pad symbols here: with the texsNum loop and the inline normalise above, Map3D_Block_SetColour
// keeps its stock imul order only without them; the three pads that keep Map3D_GetWorldNormal and
// Map3D_ProjectToBlockEdge on their matching phase now sit after Map3D_Block_SetColour.

// <LegoRR.exe @0044e670>
/// Free the map meshes and block data.
void __cdecl LegoRR::Map3D_Remove(Map3D* map)
{
	Gods98::Container_Remove(map->mesh);
	Gods98::Container_Remove(map->transMesh);
	Gods98::Mem_Free(map->blocks3D);
	Gods98::Mem_Free(map);
}

// <LegoRR.exe @0044e6b0>
/// Mark a texture as one that never fades when replaced.
void __cdecl LegoRR::Map3D_SetTextureNoFade(Map3D* map, SurfaceTexture texture)
{
	map->texsNoFade[(uint8)texture] = true;
}

// <LegoRR.exe @0044e6d0>
/// Change a block's texture, fading the old texture out over it using a free transition block.
void __cdecl LegoRR::Map3D_SetBlockFadeInTexture(Map3D* map, sint32 bx, sint32 by, SurfaceTexture newTexture, uint8 direction)
{
	const uint32 faceData[6] = { 0, 1, 3, 1, 2, 3 };
	const uint32 groupID = by * map->blockWidth + bx;

	if (mapBlockValue(map, bx, by).texture != newTexture && !map->texsNoFade[(uint8)mapBlockValue(map, bx, by).texture]) {
		for (uint32 i = 0; i < MAP3D_MAXTRANSITIONBLOCKS; i++) {
			Map3D_TransitionBlock* transBlock = &map->transBlocks[i];
			if (!(transBlock->flags & MAP3DTRANS_FLAG_USED)) {
				if (transBlock->groupID == -1) {
					// First use of this transition block, create its mesh group.
					transBlock->groupID = Gods98::Container_Mesh_AddGroup(map->transMesh, 4, 2, 3, faceData);
				}
				else {
					Gods98::Container_Mesh_HideGroup(map->transMesh, transBlock->groupID, false);
				}

				Vertex vertices[4];
				Gods98::Container_Mesh_GetVertices(map->mesh, groupID, 0, 4, vertices);
				for (uint32 j = 0; j < 4; j++) {
					transBlock->uvCoords[j].x = vertices[j].tu;
					transBlock->uvCoords[j].y = vertices[j].tv;
				}

				Gods98::Container_Texture* text = Detail_GetTexture(map->textureSet, mapBlockValue(map, bx, by).texture);
				Gods98::Container_Mesh_SetTexture(map->transMesh, transBlock->groupID, text);

				transBlock->blockPos.x = bx;
				transBlock->blockPos.y = by;
				transBlock->timer = 0.05f;
				*(uint32*)&transBlock->flags |= MAP3DTRANS_FLAG_USED;
				break;
			}
		}
	}

	Map3D_SetBlockTexture(map, bx, by, newTexture, direction);
}

VC5_SYMPAD_Y(48, 231);
// <LegoRR.exe @0044e860>
/// Is the block's mesh group hidden?
bool32 __cdecl LegoRR::Map3D_IsBlockMeshHidden(Map3D* map, sint32 bx, sint32 by)
{
	return Gods98::Container_Mesh_IsGroupHidden(map->mesh, map->blockWidth * by + bx);
}

// <LegoRR.exe @0044e880>
/// Recalculate the vertex normals of every block.
void __cdecl LegoRR::Map3D_UpdateAllBlockNormals(Map3D* map)
{
	for (uint32 y = 0; y < map->gridHeight; y++) {
		for (uint32 x = 0; x < map->gridWidth; x++) {
			Map3D_UpdateBlockNormals(map, x, y);
		}
	}
}

// <LegoRR.exe @0044e8c0>
/// Can a building shape be placed here? Every block must be flat within buildMaxVariation,
/// and already-levelled vertices must lie within buildTolerance of each other.
bool32 __cdecl LegoRR::Map3D_CheckBuildingTolerance(Map3D* map, const Point2I* shapePoints, uint32 shapeCount, real32 buildTolerance, real32 buildMaxVariation)
{
	const Point2I DIRECTIONS[4] = {
		{ 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 },
	};
	const Point2I VERT_INDICES[6] = {
		{ 0, 1 }, { 0, 2 }, { 0, 3 }, { 1, 2 }, { 1, 3 }, { 2, 3 },
	};
	Vector3F vertPoses[4];

	bool32 checkMinMax = false; // BOOL in stock 0x0044e8c0 (dword store)
	real32 minZ =  10000.0f;
	real32 maxZ = -10000.0f;

	for (uint32 i = 0; i < shapeCount; i++) {
		/// NOTE: Vanilla skips both points of a consecutive duplicate pair.
		// Stock keeps a pointer to the current point (used for the vertex and block lookups, which fixes
		// the map/shapeCount reload order at the loop back-edge) and one to the next point for the
		// duplicate compare. The two inner loops share one counter, keeping the symbol count (and so
		// VC5's phase for Map3D_GetWorldNormal/0044fe50) unchanged.
		const Point2I* pt = &shapePoints[i];
		const Point2I* next = &shapePoints[i+1];
		if (i != shapeCount - 1 && shapePoints[i].x == next->x && shapePoints[i].y == next->y) {
			i++;
			continue;
		}

		Map3D_GetBlockVertexPositions(map, pt->x, pt->y, vertPoses);
		uint32 j;
		for (j = 0; j < 6; j++) {
			if (std::fabs(vertPoses[VERT_INDICES[j].x].z - vertPoses[VERT_INDICES[j].y].z) > buildMaxVariation)
				return false;
		}

		for (j = 0; j < 4; j++) {
			const Map3D_Block* block = &mapBlockValue(map, pt->x + DIRECTIONS[j].x, pt->y + DIRECTIONS[j].y);
			if (block->flags3D & MAP3DBLOCK_FLAG_VERTEXLEVELED) {
				if (vertPoses[j].z < minZ) minZ = vertPoses[j].z;
				if (vertPoses[j].z > maxZ) maxZ = vertPoses[j].z;
				checkMinMax = true;
			}
		}
	}

	if (checkMinMax && (maxZ - minZ) > buildTolerance)
		return false;
	return true;
}
// The `next` local above adds symbols; this pad restores VC5's symbol-counter phase for the functions below.
VC5_SYMPAD_Y(3, 302);

// <LegoRR.exe @0044ead0>
/// Level the vertices under a building shape towards their average height (within +-range,
/// clamped by already-levelled vertices), then mark them as levelled.

void __cdecl LegoRR::Map3D_FlattenShapeVertices(Map3D* map, const Point2I* shapePoints, uint32 shapeCount, real32 mult_4_0)
{
	Vector3F vertPoses[10][4];

	uint32 numVertTotal = 0;
	uint32 numLeveled = 0;
	real32 totalZ = 0.0f;
	const Point2I DIRECTIONS[4] = {
		{ 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 },
	};
	real32 minZ =  10000.0f;
	real32 maxZ = -10000.0f;
	uint32 addCount = 0;
	uint32 i, k;
	real32 range;

	range = mult_4_0 * 0.5f;

	/// NOTE: Vanilla has no bounds check against the 10 entries of s_SurfaceMap_Points10 / vertPoses.
	for (i = 0; i < shapeCount; i++) {
		/// NOTE: Vanilla skips both points of a consecutive duplicate pair.
		const Point2I* next = &shapePoints[i+1];
		if (i != shapeCount - 1 && shapePoints[i].x == next->x && shapePoints[i].y == next->y) {
			i++;
			continue;
		}

		s_SurfaceMap_Points10[addCount] = shapePoints[i];
		Map3D_GetBlockVertexPositions(map, s_SurfaceMap_Points10[addCount].x, s_SurfaceMap_Points10[addCount].y, vertPoses[addCount]);

		for (k = 0; k < 4; k++) {
			if (mapBlockValue(map, s_SurfaceMap_Points10[addCount].x + DIRECTIONS[k].x, s_SurfaceMap_Points10[addCount].y + DIRECTIONS[k].y).flags3D & MAP3DBLOCK_FLAG_VERTEXLEVELED) {
				if (vertPoses[addCount][k].z < minZ) minZ = vertPoses[addCount][k].z;
				if (vertPoses[addCount][k].z > maxZ) maxZ = vertPoses[addCount][k].z;
				numLeveled++;
			}
			else {
				totalZ = vertPoses[addCount][k].z + totalZ;
				numVertTotal++;
			}
		}
		addCount++;
	}

	totalZ = totalZ / (real32)numVertTotal;
	if (numLeveled != 0) {
		if (totalZ + range > maxZ) {
			totalZ = maxZ - range;
		}
		if (totalZ - range < minZ) {
			totalZ = minZ + range;
		}
	}

	for (i = 0; i < addCount; i++) {
		for (k = 0; k < 4; k++) {
			if (!(mapBlockValue(map, s_SurfaceMap_Points10[i].x + DIRECTIONS[k].x, s_SurfaceMap_Points10[i].y + DIRECTIONS[k].y).flags3D & MAP3DBLOCK_FLAG_VERTEXLEVELED)) {
				real32 delta = vertPoses[i][k].z - totalZ;
				if (std::fabs(delta) > range) {
					/// NOTE: Vanilla divides delta by itself (always 1) where delta / |delta| (the
					///       sign) was probably intended, so vertices are always moved to avg + range.
					Map3D_MoveBlockVertices(map, s_SurfaceMap_Points10[i].x + DIRECTIONS[k].x, s_SurfaceMap_Points10[i].y + DIRECTIONS[k].y, ((delta / delta) * range + totalZ) - vertPoses[i][k].z);
				}
				mapBlockValue(map, s_SurfaceMap_Points10[i].x + DIRECTIONS[k].x, s_SurfaceMap_Points10[i].y + DIRECTIONS[k].y).flags3D |= MAP3DBLOCK_FLAG_VERTEXLEVELED;
			}
		}
	}
}

// <LegoRR.exe @0044edf0>
/// Switch which diagonal a block's two triangles are split along, by rotating its vertex order.
void __cdecl LegoRR::Map3D_SetBlockRotated(Map3D* map, uint32 bx, uint32 by, bool32 on)
{

	if (((on != 0) &&
		((map->blocks3D[by * map->gridWidth + bx].flags3D & MAP3DBLOCK_FLAG_ROTATED) == 0)) ||
	   ((on == 0) &&
		((map->blocks3D[by * map->gridWidth + bx].flags3D & MAP3DBLOCK_FLAG_ROTATED) != 0))) {

		Vertex vertices[4];
		Vertex vertexSwap;

		uint32 groupID = map->blockWidth * by + bx;

		Gods98::Container_Mesh_GetVertices(map->mesh, groupID, 0, 4, vertices);

		uint32 blockIdx = by * map->gridWidth + bx;
		Map3D_BlockFlags blockFlags = map->blocks3D[blockIdx].flags3D;
		Map3D_BlockFlags* blockFlagsPtr = &map->blocks3D[blockIdx].flags3D;

		if ((blockFlags & MAP3DBLOCK_FLAG_ROTATED) != 0) {
			*blockFlagsPtr = blockFlags & ~MAP3DBLOCK_FLAG_ROTATED;

			vertexSwap  = vertices[0];
			vertices[0] = vertices[1];
			vertices[1] = vertices[2];
			vertices[2] = vertices[3];
			vertices[3] = vertexSwap;

		} else {
			*blockFlagsPtr = blockFlags | MAP3DBLOCK_FLAG_ROTATED;

			vertexSwap  = vertices[3];
			vertices[3] = vertices[2];
			vertices[2] = vertices[1];
			vertices[1] = vertices[0];
			vertices[0] = vertexSwap;
		}

		Gods98::Container_Mesh_SetVertices(map->mesh, groupID, 0, 4, vertices);
		Map3D_GenerateBlockPlaneNormals(map, bx, by);

		Map3D_SetBlockVertexModified(map, bx,     by);
		Map3D_SetBlockVertexModified(map, bx + 1, by);
		Map3D_SetBlockVertexModified(map, bx + 1, by + 1);
		Map3D_SetBlockVertexModified(map, bx,     by + 1);
	}
}

// <LegoRR.exe @0044efb0>
/// Flag a vertex (grid point) as modified, so its normals are recalculated on the next update.
void __cdecl LegoRR::Map3D_SetBlockVertexModified(Map3D* map, uint32 vx, uint32 vy)
{
	mapBlockValue(map, vx, vy).flags3D |= MAP3DBLOCK_FLAG_VERTEXMODIFIED;
	map->flagsMap |= MAP3D_FLAG_VERTEXMODIFIED;
}

// <LegoRR.exe @0044eff0>
/// Per-frame map update: refresh normals of modified vertices, animate UVs and fade transitions.
void __cdecl LegoRR::Map3D_Update(Map3D* map, real32 elapsedGame)
{
	if (map->flagsMap & MAP3D_FLAG_VERTEXMODIFIED) {
		for (uint32 y = 0; y < map->gridHeight; y++) {
			for (uint32 x = 0; x < map->gridWidth; x++) {
				if (mapBlockValue(map, x, y).flags3D & MAP3DBLOCK_FLAG_VERTEXMODIFIED) {
					Map3D_UpdateBlockNormals(map, x, y);
					mapBlockValue(map, x, y).flags3D &= ~MAP3DBLOCK_FLAG_VERTEXMODIFIED;
				}
			}
		}
		map->flagsMap &= ~MAP3D_FLAG_VERTEXMODIFIED;
	}

	Map3D_UpdateTextureUVs(map, elapsedGame);
	Map3D_UpdateFadeInTransitions(map, elapsedGame);
}

// <LegoRR.exe @0044f090>
/// Fade out the old textures of transition blocks, hiding each one once fully faded.
void __cdecl LegoRR::Map3D_UpdateFadeInTransitions(Map3D* map, real32 elapsedGame)
{
	Vertex vertices[4];

	for (uint32 i = 0; i < MAP3D_MAXTRANSITIONBLOCKS; i++) {
		Map3D_TransitionBlock* transBlock = &map->transBlocks[i];
		if (transBlock->flags & MAP3DTRANS_FLAG_USED) {
			// Copy the block's current vertices, with the old texture's UVs.
			Gods98::Container_Mesh_GetVertices(map->mesh, map->blockWidth * transBlock->blockPos.y + transBlock->blockPos.x, 0, 4, vertices);
			for (uint32 j = 0; j < 4; j++) {
				vertices[j].tu = transBlock->uvCoords[j].x;
				vertices[j].tv = transBlock->uvCoords[j].y;
			}
			Gods98::Container_Mesh_SetVertices(map->transMesh, transBlock->groupID, 0, 4, vertices);
			Gods98::Container_Mesh_SetColourAlpha(map->transMesh, transBlock->groupID, 1.0f, 1.0f, 1.0f, (1.0f - transBlock->timer));

			// -0.04f * elapsed: the timer counts up.
			transBlock->timer = transBlock->timer - elapsedGame * -0.04f;
			if (transBlock->timer > 1.0f) {
				Gods98::Container_Mesh_HideGroup(map->transMesh, transBlock->groupID, true);
				// Original stored flags as a 32-bit field.
				*(uint32*)&transBlock->flags &= ~(uint32)MAP3DTRANS_FLAG_USED;
			}
		}
	}
}

// <LegoRR.exe @0044f1a0>
/// Record that two textures may border each other (both directions), unless already recorded.
void __cdecl LegoRR::Map3D_AddTextureMapping(Map3D* map, SurfaceTexture texA, SurfaceTexture texB)
{
	const uint8 a = (uint8)texA;
	const uint8 b = (uint8)texB;

	for (uint32 i = 0; i < map->texsNum[a]; i++) {
		if (map->texsGrid[a][i] == b)
			return;
	}

	/// NOTE: Vanilla does not check bounds, or check B's list for duplicates.
	map->texsGrid[a][map->texsNum[a]] = b;
	map->texsNum[a]++;
	map->texsGrid[b][map->texsNum[b]] = a;
	map->texsNum[b]++;
}

// <LegoRR.exe @0044f220>
void __cdecl LegoRR::Map3D_SetTextureSet(Map3D* map, Detail_TextureSet* tset)
{
	map->textureSet = tset;
}

// <LegoRR.exe @0044f230>
/// Set a block's texture, and (unless the block wobbles) its UVs for the given direction.
void __cdecl LegoRR::Map3D_SetBlockTexture(Map3D* map, uint32 bx, uint32 by, SurfaceTexture newTexture, uint8 direction)
{
	if (bx < map->blockWidth && by < map->blockHeight) {
		const uint32 groupID = by * map->blockWidth + bx;
		const uint8 UVTABLE[4] = { 1, 3, 2, 0 };

		Gods98::Container_Texture* text = Detail_GetTexture(map->textureSet, newTexture);
		mapBlockValue(map, bx, by).texture = newTexture;
		if (mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) {
			direction++;
		}
		Gods98::Container_Mesh_SetTexture(map->mesh, groupID, text);

		if (!(mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_UVWOBBLES)) {
			Vertex vertices[4];
			Gods98::Container_Mesh_GetVertices(map->mesh, groupID, 0, 4, vertices);
			for (uint32 i = 0; i < 4; i++) {
				const uint8 uv = UVTABLE[(i - direction) & 0x3];
				vertices[i].tu = (real32)(sint32)(uv >> 1);
				vertices[i].tv = (real32)(sint32)(uv & 0x1);
			}
			Gods98::Container_Mesh_SetVertices(map->mesh, groupID, 0, 4, vertices);
		}
	}
}

// <LegoRR.exe @0044f380>
/// Move the 4 vertices around grid point (bx,by) by zDist (in the blocks that share it),
/// then regenerate plane normals of the surrounding blocks.
void __cdecl LegoRR::Map3D_MoveBlockVertices(Map3D* map, uint32 bx, uint32 by, real32 zDist)
{
	// Blocks sharing this vertex, and which of their corners it is (index = Direction).
	Point2F OFFSETS[4] = {
		{  0.0f,  0.0f },
		{ -1.0f,  0.0f },
		{ -1.0f, -1.0f },
		{  0.0f, -1.0f },
	};
	const Vector3F vertDist = { 0.0f, 0.0f, zDist };

	const real32 fx = (real32)bx;
	const real32 fy = (real32)by;
	for (uint32 i = 0; i < 4; i++) {
		OFFSETS[i].x = fx + OFFSETS[i].x;
		real32 y_val = OFFSETS[i].y;
		OFFSETS[i].y = y_val + fy;
	}

	for (uint32 i = 0; i < 4; i++) {
		Map3D_MoveBlockDirectionVertex(map, (sint32)OFFSETS[i].x, (sint32)OFFSETS[i].y, (Direction)i, &vertDist);
	}

	/// NOTE: Vanilla's unsigned loops skip everything when bx or by is 0.
	for (uint32 y = by - 1; y <= by; y++) {
		for (uint32 x = bx - 1; x <= bx; x++) {
			Map3D_GenerateBlockPlaneNormals(map, x, y);
		}
	}
}

// <LegoRR.exe @0044f490>
/// Turn perspective correction on or off for every block mesh group.
void __cdecl LegoRR::Map3D_SetPerspectiveCorrectionAll(Map3D* map, bool32 on)
{
	for (uint32 y = 0; y < map->blockHeight; y++) {
		for (uint32 x = 0; x < map->blockWidth; x++) {
			Gods98::Container_Mesh_SetPerspectiveCorrection(map->mesh, y * map->blockWidth + x, on);
		}
	}
}

// <LegoRR.exe @0044f4e0>
/// Set a block's highlight type and colour, returning the previous highlight.
LegoRR::WallHighlightType __cdecl LegoRR::Map3D_SetBlockHighlight(Map3D* map, sint32 bx, sint32 by, WallHighlightType highlightType)
{
	const WallHighlightType oldHighlight = (WallHighlightType)mapBlockValue(map, bx, by).highlight;
	mapBlockValue(map, bx, by).highlight = (uint8)highlightType;

	Map3D_Block_SetColour(map, bx, by, true,
		s_Map3D_HighlightColours[highlightType].r,
		s_Map3D_HighlightColours[highlightType].g,
		s_Map3D_HighlightColours[highlightType].b);
	return oldHighlight;
}

// <LegoRR.exe @0044f540>
LegoRR::WallHighlightType __cdecl LegoRR::Map3D_GetBlockHighlight(Map3D* map, sint32 bx, sint32 by)
{
	return static_cast<WallHighlightType>(map->blocks3D[mapBlockIndex(map, bx, by)].highlight);
}

// <LegoRR.exe @0044f570>
/// Remove a block's highlight colour.
void __cdecl LegoRR::Map3D_ClearBlockHighlight(Map3D* map, sint32 bx, sint32 by)
{
	Map3D_Block_SetColour(map, bx, by, false, 1.0f, 1.0f, 1.0f);
	mapBlockValue(map, bx, by).highlight = WALLHIGHLIGHT_NONE;
}

VC5_SYMPAD_Y(464, 697);
// <LegoRR.exe @0044f5c0>
/// Colour a block's mesh group, or reset it to white (also clearing the highlight).
void __cdecl LegoRR::Map3D_Block_SetColour(Map3D* map, sint32 bx, sint32 by, bool32 setColour, real32 r, real32 g, real32 b)
{
	const uint32 groupID = map->blockWidth * by + bx;
	if (setColour) {
		Gods98::Container_Mesh_SetColourAlpha(map->mesh, groupID, r, g, b, 1.0f);
	}
	else {
		Gods98::Container_Mesh_SetColourAlpha(map->mesh, groupID, 1.0f, 1.0f, 1.0f, 1.0f);
		mapBlockValue(map, bx, by).highlight = WALLHIGHLIGHT_NONE;
	}
}

// Three pad symbols for Map3D_GetWorldNormal and Map3D_ProjectToBlockEdge (see after Map3D_Create).
VC5_SYMPAD_Y(3, 900602);



// <LegoRR.exe @0044f640>
/// Get the world position of a block's centre.
bool32 __cdecl LegoRR::Map3D_BlockToWorldPos(Map3D* map, uint32 bx, uint32 by, OUT real32* xPos, OUT real32* yPos)
{
	if (bx < map->blockWidth && by < map->blockHeight) {
		real32 half = map->BlockSize * 0.5f;
		*xPos = ((real32)bx * map->BlockSize + map->worldDimensions_fnegx.width) + half;
		real32 py = (real32)by * map->BlockSize;
		half = map->BlockSize * 0.5f;
		*yPos = map->worldDimensions_fnegx.height - (py + half);
		return true;
	}
	return false;
}

// <LegoRR.exe @0044f6d0>
/// Get the block containing a world position.
bool32 __cdecl LegoRR::Map3D_WorldToBlockPos_NoZ(Map3D* map, real32 xPos, real32 yPos, OUT sint32* bx, OUT sint32* by)
{
	real32 unusedZ;
	return Map3D_WorldToBlockPos(map, xPos, yPos, bx, by, &unusedZ);
}

// <LegoRR.exe @0044f700>
/// Get the block containing a world position. The optional third output is the distance to
/// the nearest block edge, in half-block units (1.0 at the centre, 0.0 at an edge).
bool32 __cdecl LegoRR::Map3D_WorldToBlockPos(Map3D* map, real32 xPos, real32 yPos, OUT sint32* bx, OUT sint32* by, OUT real32* unk_zPos)
{
	const sint32 x = (sint32)((xPos - map->worldDimensions_fnegx.width) / map->BlockSize);
	const sint32 y = (sint32)((map->worldDimensions_fnegx.height - yPos) / map->BlockSize);

	if (bx) *bx = x;
	if (by) *by = y;

	if (x >= 0 && x < (sint32)map->blockWidth && y >= 0 && y < (sint32)map->blockHeight) {
		if (unk_zPos) {
			const real32 halfSize = map->BlockSize * 0.5f;
		real32 u = (xPos - ((real32)x * map->BlockSize + map->worldDimensions_fnegx.width)) / halfSize;
		real32 v = -((yPos - (map->worldDimensions_fnegx.height - ((real32)y * map->BlockSize))) / halfSize); // parentheses: stock x87 schedule
			if (u > 1.0f) u = 2.0f - u;
			if (v > 1.0f) v = 2.0f - v;
			*unk_zPos = (u < v ? u : v);
		}
		return true;
	}
	return false;
}

// <LegoRR.exe @0044f810>
/// Get the block containing a world position, clamped to the map.
void __cdecl LegoRR::Map3D_WorldToBlockPos_Clamped(Map3D* map, real32 xPos, real32 yPos, OUT sint32* bx, OUT sint32* by)
{
	sint32 x = (sint32)((xPos - map->worldDimensions_fnegx.width) / map->BlockSize);
	sint32 y = (sint32)((map->worldDimensions_fnegx.height - yPos) / map->BlockSize);

	if (x < 0) x = 0;
	if (x >= (sint32)map->blockWidth) x = map->blockWidth - 1;
	if (y < 0) y = 0;
	if (y >= (sint32)map->blockHeight) y = map->blockHeight - 1;

	if (bx) *bx = x;
	if (by) *by = y;
}

// <LegoRR.exe @0044f870>
/// Get a world position's block (as floats) and its position within the block (in blocks,
/// 0..1). Always returns false.
bool32 __cdecl LegoRR::Map3D_WorldToBlockOffset(Map3D* map, const Point2F* wPos2D, OPTIONAL OUT Point2F* blockPosf, OPTIONAL OUT Point2F* centerDir)
{
	sint32 bx, by;
	
	if (Map3D_WorldToBlockPos_NoZ(map, wPos2D->x, wPos2D->y, &bx, &by)) {
		if (blockPosf) {
			blockPosf->x = (real32)(sint64)(uint32)bx;
			blockPosf->y = (real32)(sint64)(uint32)by;
		}

		if (centerDir) {
			Point2F center;
			Map3D_BlockToWorldPos(map, bx, by, &center.x, &center.y);
			
			real32 invBlockSize = 1.0f;
			centerDir->x = wPos2D->x - center.x;
			centerDir->y = wPos2D->y - center.y;
			invBlockSize = invBlockSize / map->BlockSize;
			
			centerDir->x = invBlockSize * centerDir->x - (-0.5f);
			centerDir->y = invBlockSize * centerDir->y - (-0.5f);
		}
	}
	
	return false;
}

// <LegoRR.exe @0044f940>
/// Get the terrain height at a world position, interpolating over the block's quad (with the
/// far corner of the triangle not containing the point replaced so both halves are planar).
real32 __cdecl LegoRR::Map3D_GetWorldZ(LegoRR::Map3D* map, real32 xPos, real32 yPos)
{
	sint32 bx, by;
	volatile real32 z = 0.0f;
	Vector3F v[4];

	if (Map3D_WorldToBlockPos_NoZ(map, xPos, yPos, &bx, &by)) {
		if (!Map3D_GetBlockVertexPositions(map, bx, by, v)) {
			if ((xPos - v[0].x) + (v[0].y - yPos) < map->BlockSize) {
				v[2].z = ((v[1].z - v[0].z) + (v[3].z - v[0].z)) + v[0].z;
			}
			else {
				v[0].z = ((v[1].z - v[2].z) + (v[3].z - v[2].z)) + v[2].z;
			}
		}
		else {
			if ((v[1].x - xPos) + (v[1].y - yPos) < map->BlockSize) {
				v[3].z = ((v[0].z - v[1].z) + (v[2].z - v[1].z)) + v[1].z;
			}
			else {
				v[1].z = ((v[0].z - v[3].z) + (v[2].z - v[3].z)) + v[3].z;
			}
		}

		real32 tB = (xPos - v[3].x) / (v[2].x - v[3].x);
		real32 tA = (xPos - v[0].x) / (v[1].x - v[0].x);
		real32 s  = (yPos - v[3].y) / (v[0].y - v[3].y);
		real32 zB = (v[2].z - v[3].z) * tB + v[3].z;
		return (((v[1].z - v[0].z) * tA + v[0].z) - zB) * s + zB;
	}
	return z;
}

VC5_SYMPAD_Y(128, 900736); VC5_SYMPAD_Y(130, 950736);

// <LegoRR.exe @0044fab0>
/// Get the plane normal of the block triangle under a world position.
void __cdecl LegoRR::Map3D_GetWorldNormal(Map3D* map, real32 xPos, real32 yPos, OUT Vector3F* vector)
{
	Vector3F v[4];
	sint32 bx, by;

	if (Map3D_WorldToBlockPos_NoZ(map, xPos, yPos, &bx, &by)) {
		if (!Map3D_GetBlockVertexPositions(map, bx, by, v)) {
			// GetBlockVertexPositions returned false
			const real32 gridWidth = (real32)map->gridWidth;
			if ((xPos - v[0].x) + (v[0].y - yPos) < map->BlockSize) {
				// use normalA
				const uint32 idx = (uint32)map->gridWidth * by + bx;
				const Map3D_Block* block = &mapBlockValue(map, bx, by);
				*vector = block->normalA;
			} else {
				// use normalB
				const uint32 idx = (uint32)map->gridWidth * by + bx;
				const Map3D_Block* block = &mapBlockValue(map, bx, by);
				*vector = block->normalB;
			}
		}
		else {
			// GetBlockVertexPositions returned true
			if ((v[1].x - xPos) + (v[1].y - yPos) < map->BlockSize) {
				// use normalB
				const uint32 idx = (uint32)map->gridWidth * by + bx;
				const Map3D_Block* block = &mapBlockValue(map, bx, by);
				*vector = block->normalB;
			} else {
				// use normalA
				const uint32 idx = (uint32)map->gridWidth * by + bx;
				const Map3D_Block* block = &mapBlockValue(map, bx, by);
				*vector = block->normalA;
			}
		}
	}
}

VC5_SYMPAD_Y(128, 900778); VC5_SYMPAD_Y(128, 950778);

// <LegoRR.exe: address not established>
/// Project a world position onto the nearest block edge facing along the surface normal
/// (or a diagonal edge), then step back by unkMultiplier block sizes against the normal.

VC5_SYMPAD_Y(3, 895);
bool32 __cdecl LegoRR::Map3D_ProjectToBlockEdge(Map3D* map, real32 xPos, real32 yPos, bool32 diagonal, real32 unkMultiplier, OUT real32* xOut, OUT real32* yOut)
{
	sint32 bx, by;
	Vector3F v[4];
	Vector3F normal;

	if (Map3D_WorldToBlockPos_NoZ(map, xPos, yPos, &bx, &by)) {

	const bool32 rotated = Map3D_GetBlockVertexPositions(map, bx, by, v);
	if (!rotated) {
		if ((v[0].y - yPos) + (xPos - v[0].x) < map->BlockSize)
			normal = mapBlockValue(map, bx, by).normalA;
		else
			normal = mapBlockValue(map, bx, by).normalB;
	}
	else {
		if ((v[1].y - yPos) + (v[1].x - xPos) < map->BlockSize)
			normal = mapBlockValue(map, bx, by).normalB;
		else
			normal = mapBlockValue(map, bx, by).normalA;
	}

	uint32 i1, i2;
	if (diagonal) {
		if (rotated) { i1 = 0; i2 = 2; }
		else         { i1 = 1; i2 = 3; }
	}
	else if (fabs(normal.x) > fabs(normal.y)) {
		if (normal.x < 0.0f) { i1 = 0; i2 = 3; }
		else                 { i1 = 1; i2 = 2; }
	}
	else {
		if (normal.y < 0.0f) { i1 = 2; i2 = 3; }
		else                 { i1 = 0; i2 = 1; }
	}

	Point2F edgeStart, edgeDir, pos, dir2D, intersection;
	Gods98::Maths_Vector3DMake2D(&edgeStart, &v[i1]);
	Gods98::Maths_Vector3DMake2D(&edgeDir, &v[i2]);
	pos.x = xPos;
	pos.y = yPos;
	Gods98::Maths_Vector2DSubtract(&edgeDir, &edgeDir, &edgeStart);
	Gods98::Maths_Vector3DMake2D(&dir2D, &normal);
	Gods98::Maths_Vector2DIntersection(&intersection, &edgeStart, &edgeDir, &pos, &dir2D);

	const real32 dist = unkMultiplier * map->BlockSize;
	Gods98::Maths_Vector2DNormalize(&dir2D);
	Gods98::Maths_Vector2DScale(&dir2D, &dir2D, dist);
	*xOut = intersection.x - dir2D.x;
	*yOut = intersection.y - dir2D.y;
	return true;
	}
	return false;
}

// <LegoRR.exe @0044fe70>
/// Like Map3D_GetWorldZ, but uses the raw height map values (ignoring vertex edits and the
/// block's rotation) and always splits along the rotated diagonal.
real32 __cdecl LegoRR::Map3D_GetWorldZ_RawHeight(Map3D* map, real32 xPos, real32 yPos)
{
	sint32 bx, by;
	volatile real32 z = 0.0f;
	Vector3F v[4];

	if (Map3D_WorldToBlockPos_NoZ(map, xPos, yPos, &bx, &by)) {
		Point2F OFFSETS[4] = {
			{ 0.0f, 0.0f },
			{ 1.0f, 0.0f },
			{ 1.0f, 1.0f },
			{ 0.0f, 1.0f },
		};
		for (uint32 i = 0; i < 4; i++) {
			v[i].x = (OFFSETS[i].x + (real32)(uint32)bx) * map->BlockSize + map->worldDimensions_fnegx.width;
			v[i].y = map->worldDimensions_fnegx.height - (OFFSETS[i].y + (real32)(uint32)by) * map->BlockSize;
			v[i].z = -((real32)map->blocks3D[(by + (sint32)OFFSETS[i].y) * map->gridWidth + bx + (sint32)OFFSETS[i].x].heightValue * map->RoughLevel);
		}

		if ((v[1].x - xPos) + (v[1].y - yPos) < map->BlockSize) {
			v[3].z = ((v[0].z - v[1].z) + (v[2].z - v[1].z)) + v[1].z;
		}
		else {
			v[1].z = ((v[0].z - v[3].z) + (v[2].z - v[3].z)) + v[3].z;
		}

		real32 tB = (xPos - v[3].x) / (v[2].x - v[3].x);
		real32 tA = (xPos - v[0].x) / (v[1].x - v[0].x);
		real32 s  = (yPos - v[3].y) / (v[0].y - v[3].y);
		real32 zB = (v[2].z - v[3].z) * tB + v[3].z;
		return (((v[1].z - v[0].z) * tA + v[0].z) - zB) * s + zB;
	}
	return z;
}

// <LegoRR.exe @00450060>
/// Get the position of a block mesh's first vertex (the one at grid point vx,vy).
void __cdecl LegoRR::Map3D_GetBlockFirstVertexPosition(Map3D* map, sint32 vx, sint32 vy, OUT Vector3F* vector)
{

	Vertex vertex;
	uint32 index;
	uint32 groupID = vy * map->blockWidth + vx;
	if (mapBlockValue(map, vx, vy).flags3D & MAP3DBLOCK_FLAG_ROTATED) index = 1;
	else index = 0;
	Gods98::Container_Mesh_GetVertices(map->mesh, groupID, index, 1, &vertex);
	*vector = vertex.position;

}

// <LegoRR.exe @004500d0>
/// Get a block's 4 vertex positions in grid order (undoing the rotated vertex order).
/// Returns true if the block is rotated.
bool32 __cdecl LegoRR::Map3D_GetBlockVertexPositions(Map3D* map, uint32 bx, uint32 by, OUT Vector3F* vertPoses)
{
	/// NOTE: Vanilla returns map->blockWidth (non-zero) for out-of-range blocks, without writing vertPoses.
	if (bx >= map->blockWidth || by >= map->blockHeight)
		return map->blockWidth;

	Vertex vertices[4];
	Gods98::Container_Mesh_GetVertices(map->mesh, by * map->blockWidth + bx, 0, 4, vertices);
	if (mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) {
		vertPoses[0] = vertices[1].position;
		vertPoses[1] = vertices[2].position;
		vertPoses[2] = vertices[3].position;
		vertPoses[3] = vertices[0].position;
		return true;
	}
	else {
		vertPoses[0] = vertices[0].position;
		vertPoses[1] = vertices[1].position;
		vertPoses[2] = vertices[2].position;
		vertPoses[3] = vertices[3].position;
		return false;
	}
}

VC5_SYMPAD_Y(128, 900920); VC5_SYMPAD_Y(128, 950920); VC5_SYMPAD_Y(128, 1000920); VC5_SYMPAD_Y(126, 1050920);

// <LegoRR.exe @00450220>
/// Get a block's 4 vertex positions in mesh order.
void __cdecl LegoRR::Map3D_GetBlockVertexPositions_NoRot(Map3D* map, uint32 bx, uint32 by, OUT Vector3F* vertPoses)
{
	Vertex vertices[4];
	Gods98::Container_Mesh_GetVertices(map->mesh, by * map->blockWidth + bx, 0, 4, vertices);
	vertPoses[0] = vertices[0].position;
	vertPoses[1] = vertices[1].position;
	vertPoses[2] = vertices[2].position;
	vertPoses[3] = vertices[3].position;
}

// <LegoRR.exe @004502c0>
bool32 __cdecl LegoRR::Map3D_IsInsideDimensions(Map3D* map, uint32 bx, uint32 by)
{
	if (bx >= map->blockWidth) {
		return false;
	}
	return (by < map->blockHeight);
}

// <LegoRR.exe @004502e0>
/// Find the block under the mouse: march the mouse ray across the terrain, then test the
/// projected quads of the 5x5 blocks around the hit for one containing the mouse.

bool32 __cdecl LegoRR::Map3D_GetIntersections(Map3D* map, Gods98::Viewport* view, uint32 mouseX, uint32 mouseY, OUT uint32* bx, OUT uint32* by, OUT Vector3F* vector)
{
	Point2F mousePos;
	Vector4F xformMouseZ0, xformMouseZ1;
	Vector3F rayOrigin, rayEnd;
	Point2I blockPos;

	mousePos.x = (real32)mouseX;
	mousePos.y = (real32)mouseY;
	xformMouseZ0.x = mousePos.x;
	xformMouseZ0.y = mousePos.y;
	xformMouseZ0.z = 0.0f;
	xformMouseZ0.w = 1.0f;
	xformMouseZ1.x = mousePos.x;
	xformMouseZ1.y = mousePos.y;
	xformMouseZ1.z = 1.0f;
	xformMouseZ1.w = 1.0f;

	Gods98::Viewport_InverseTransform(view, &rayOrigin, &xformMouseZ0);
	Gods98::Viewport_InverseTransform(view, &rayEnd, &xformMouseZ1);

	Gods98::Maths_Vector3DSubtract(&rayEnd, &rayEnd, &rayOrigin);
	Gods98::Maths_Vector3DNormalize(&rayEnd);

	if (!Map3D_RayTerrainIntersectApprox(map, &rayOrigin, &rayEnd, vector, &blockPos, 20))
		return false;

	Vector3F vertPoses[4];
	Point2F polyPoints[5];
	Vector4F xformPoly;
	Point2I off;
	for (off.y = -2; off.y <= 2; off.y++) {
		for (off.x = -2; off.x <= 2; off.x++) {
			if ((uint32)(off.x + blockPos.x) < map->blockWidth && (uint32)(blockPos.y + off.y) < map->blockHeight) {
				Map3D_GetBlockVertexPositions(map, off.x + blockPos.x, blockPos.y + off.y, vertPoses);
				for (uint32 i = 0; i < 4; i++) {
					Gods98::Viewport_Transform(view, &xformPoly, &vertPoses[i]);
					polyPoints[i].x = xformPoly.x / xformPoly.w;
					polyPoints[i].y = xformPoly.y / xformPoly.w;
				}
				polyPoints[4] = polyPoints[0];

				if (Gods98::Maths_PointInsidePoly(&mousePos, polyPoints, polyPoints + 1, 4)) {
					*bx = off.x + blockPos.x;
					*by = blockPos.y + off.y;
					Map3D_RayBlockIntersection(map, *bx, *by, &rayOrigin, &rayEnd, vector);
					return true;
				}
			}
		}
	}
	return false;
}

// <LegoRR.exe @00450560>
/// Approximate where a ray hits the terrain: repeatedly intersect it with a horizontal plane
/// at the terrain height of the previous hit (starting at z = -50).
bool32 __cdecl LegoRR::Map3D_RayTerrainIntersectApprox(Map3D* map, const Vector3F* rayOrigin, const Vector3F* ray, OUT Vector3F* endPoint, OUT Point2I* blockPos, sint32 unkCount)
{
	Vector3F planePoint  = { 0.0f, 0.0f, -50.0f };
	const Vector3F planeNormal = { 0.0f, 0.0f, -1.0f };

	for (uint32 i = (uint32)unkCount; i > 0; i--) {
		Gods98::Maths_RayPlaneIntersection(endPoint, rayOrigin, ray, &planePoint, &planeNormal);
		planePoint.z = Map3D_GetWorldZ(map, endPoint->x, endPoint->y);
	}

	return Map3D_WorldToBlockPos_NoZ(map, endPoint->x, endPoint->y, &blockPos->x, &blockPos->y);
}

// <LegoRR.exe @00450600>
/// Show all blocks within a circular radius (adding them to the visible list), calling
/// the optional callback for each.
void __cdecl LegoRR::Map3D_AddVisibleBlocksInRadius_AndDoCallbacks(Map3D* map, sint32 bx, sint32 by, sint32 radius, OPTIONAL XYCallback callback)
{
	sint32 dx, dy;
	sint32 radiusSq = radius * radius;

	for (dy = -radius; dy <= radius; dy++) {
		sint32 dd = dy * dy;
		for (dx = -radius; dx <= radius; dx++) {
			if (dx * dx + dd <= radiusSq &&
				dx + bx >= 0 && dx + bx < (sint32)map->blockWidth && dy + by >= 0 && dy + by < (sint32)map->blockHeight)
			{
				Map3D_HideBlock(map, dx + bx, dy + by, false);
				if (callback) callback(dx + bx, dy + by);

				map->visibleBlocksTable[map->visibleBlocksNum].x = (uint16)(dx + bx);
				map->visibleBlocksTable[map->visibleBlocksNum].y = (uint16)(dy + by);
				map->visibleBlocksNum++;
			}
		}
	}
}

// 384 pad symbols (255 + 1 + 120 + 8): the phase of VC5's symbol counter where Map3D_HideBlock
// loads `by` into a register and multiplies it by map->blockWidth from memory, as the original
// does (the cycle here is 512; 256 also gives that code but changes Map3D_UpdateTextureUVs).
VC5_SYMPAD_Y(128, 901045); VC5_SYMPAD_Y(128, 951045); VC5_SYMPAD_Y(128, 1001045);



// <LegoRR.exe @00450700>
void __cdecl LegoRR::Map3D_HideBlock(Map3D* map, sint32 bx, sint32 by, bool32 hide)
{
	Gods98::Container_Mesh_HideGroup(map->mesh, by * map->blockWidth + bx, hide);
}

// 128 more bring the 384 above up to a full cycle of 512, so the functions below keep their phase.
VC5_SYMPAD_Y(128, 901056);

// <LegoRR.exe @00450730>
/// Show a block and add it to the visible list.
void __cdecl LegoRR::Map3D_AddVisibleBlock(Map3D* map, sint32 bx, sint32 by)
{
	Map3D_HideBlock(map, bx, by, false);
	/// NOTE: Vanilla does not check visibleBlocksNum against the 500-entry table.
	map->visibleBlocksTable[map->visibleBlocksNum].x = (uint16)bx;
	map->visibleBlocksTable[map->visibleBlocksNum].y = (uint16)by;
	map->visibleBlocksNum++;
}

// <LegoRR.exe @00450780>
/// Hide every block in the visible list and clear it.
void __cdecl LegoRR::Map3D_HideVisibleBlocksList(Map3D* map)
{
	for (uint32 i = 0; i < map->visibleBlocksNum; i++) {
		Map3D_HideBlock(map, map->visibleBlocksTable[i].x, map->visibleBlocksTable[i].y, true);
	}
	map->visibleBlocksNum = 0;
}

// <LegoRR.exe @004507d0>
/// Get the world position of a grid vertex (bx,by may be on the far map edges).
void __cdecl LegoRR::Map3D_BlockVertexToWorldPos(Map3D* map, uint32 bx, uint32 by, OUT real32* xPos, OUT real32* yPos, OUT real32* zPos)
{
	if (bx < map->gridWidth && by < map->gridHeight) {
		sint32 index = 0;
		if (bx == map->blockWidth && by == map->blockHeight) {
			bx--;
			by--;
			index = 2;
		}
		else if (bx == map->blockWidth) {
			bx--;
			index = 1;
		}
		else if (by == map->blockHeight) {
			by--;
			index = -1;
		}

		if (mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) {
			index++;
		}
		if (index == -1) {
			index = 3;
		}

		Vertex vertex;
		Gods98::Container_Mesh_GetVertices(map->mesh, by * map->blockWidth + bx, index, 1, &vertex);
		*xPos = vertex.position.x;
		*yPos = vertex.position.y;
		*zPos = vertex.position.z;
	}
}

// <LegoRR.exe @00450890>
real32 __cdecl LegoRR::Map3D_BlockSize(Map3D* map)
{
	return map->BlockSize;
}

// <LegoRR.exe @004508a0>
sint32 __cdecl LegoRR::Map3D_CheckRoutingComparison(sint32 x1, sint32 y1, sint32 x2, sint32 y2)
{
	sint32 result = -1;
	if (x1 == x2) {
		if (y1 - 1 == y2) return 0;
		if (y1 + 1 == y2) return 2;
	}
	else if (y1 == y2) {
		if (x1 + 1 == x2) return 1;
		if (x1 - 1 == x2) return 3;
	}
	else {
		if (x1 + 1 == x2 && y1 - 1 == y2) return 4;
		if (x1 + 1 == x2 && y1 + 1 == y2) return 5;
		if (x1 - 1 == x2 && y1 + 1 == y2) return 6;
		if (x1 - 1 == x2 && y1 - 1 == y2) result = 7;
	}
	return result;
}

// <LegoRR.exe @00450960>
/// Add or remove a block from the list of blocks whose UVs wobble (animated water/lava etc).
void __cdecl LegoRR::Map3D_SetBlockUVWobbles(LegoRR::Map3D* map, uint32 bx, uint32 by, bool32 on)
{
	if (on) {
		if (!(mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_UVWOBBLES)) {
			/// NOTE: Vanilla does not check uvBlocksNum against the 2500-entry table.
			map->uvBlocksTable[map->uvBlocksNum].x = (uint16)bx;
			map->uvBlocksTable[map->uvBlocksNum].y = (uint16)by;
			map->uvBlocksNum++;
			mapBlockValue(map, bx, by).flags3D |= MAP3DBLOCK_FLAG_UVWOBBLES;
		}
	}
	else if (mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_UVWOBBLES) {
		for (uint32 i = 0; i < map->uvBlocksNum; i++) {
			if ((uint32)map->uvBlocksTable[i].x == bx && (uint32)map->uvBlocksTable[i].y == by) {
				// Replace with the last entry.
				map->uvBlocksNum--;
				map->uvBlocksTable[i].x = map->uvBlocksTable[map->uvBlocksNum].x;
				map->uvBlocksTable[i].y = map->uvBlocksTable[map->uvBlocksNum].y;
				mapBlockValue(map, bx, by).flags3D &= ~MAP3DBLOCK_FLAG_UVWOBBLES;
				return;
			}
		}
	}
}

// <LegoRR.exe @00450a80>
/// Turn the emissive glow (0.3) of all UV-wobbling blocks on or off.
void __cdecl LegoRR::Map3D_SetEmissive(Map3D* map, bool32 on)
{
	if (on && !(map->flagsMap & MAP3D_FLAG_EMISSIVE_4)) {
		for (uint32 i = 0; i < map->uvBlocksNum; i++) {
			const uint32 groupID = map->uvBlocksTable[i].y * map->blockWidth + map->uvBlocksTable[i].x;
			Gods98::Container_Mesh_SetEmissive(map->mesh, groupID, 0.3f, 0.3f, 0.3f);
		}
		map->flagsMap |= MAP3D_FLAG_EMISSIVE_4;
	}
	else if (!on && (map->flagsMap & MAP3D_FLAG_EMISSIVE_4)) {
		for (uint32 i = 0; i < map->uvBlocksNum; i++) {
			const uint32 groupID = map->uvBlocksTable[i].y * map->blockWidth + map->uvBlocksTable[i].x;
			Gods98::Container_Mesh_SetEmissive(map->mesh, groupID, 0.0f, 0.0f, 0.0f);
		}
		map->flagsMap &= ~MAP3D_FLAG_EMISSIVE_4;
	}
}

// <LegoRR.exe @00450b60>
/// Animate the UVs of wobbling blocks: each corner UV eases towards a per-vertex random target,
/// which is re-randomised once reached.
void __cdecl LegoRR::Map3D_UpdateTextureUVs(Map3D* map, real32 elapsedGame)
{

	if (elapsedGame > 0.001f) {
		const Point2F OFFSETS_F[4] = {
			{ 0.0f, 1.0f },
			{ 1.0f, 1.0f },
			{ 1.0f, 0.0f },
			{ 0.0f, 0.0f },
		};
		const Point2I OFFSETS_I[4] = {
			{ 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 },
		};
		Vertex vertices[4];
		Point2F target;
		Point2F tuv;
		Point2F uv;
		uint32 t, i, sx, sy, groupID, dirOff;
		bool32 rotated;
		real32 k, factor, dist;
		const Point2I* oi;

		for (t = 0; t < map->uvBlocksNum; t++) {
			k = 50.0f / elapsedGame;
			factor = 1.0f / (k - -1.0f); // 1 / (k + 1)
			sx = map->uvBlocksTable[t].x;
			sy = map->uvBlocksTable[t].y;
			groupID = map->blockWidth * sy + sx;
			rotated = (mapBlockValue(map, sx, sy).flags3D & MAP3DBLOCK_FLAG_ROTATED);
			Gods98::Container_Mesh_GetVertices(map->mesh, groupID, 0, 4, vertices);

			for (i = 0; i < 4; i++) {
				dirOff = i;
				if (rotated) dirOff = (i + 1) & 0x3;

				oi = &OFFSETS_I[i];
				uv = mapBlockValue(map, sx + oi->x, sy + oi->y).uvCoord;
				Gods98::Maths_Vector2DAdd(&target, &uv, &OFFSETS_F[i]);
				tuv.x = vertices[dirOff].tu;
				tuv.y = vertices[dirOff].tv;
				dist = Gods98::Maths_Vector2DDistance(&tuv, &target);
				if (dist > 0.36f) {
					tuv = target;
				}
				else if (dist < 0.05f) {
					Gods98::Maths_Vector2DRandom(&uv);
					Gods98::Maths_Vector2DAdd(&uv, &mapBlockValue(map, sx + oi->x, sy + oi->y).uvCoord, &uv);
					Gods98::Maths_Vector2DScale(&uv, &uv, 0.3f);
					Gods98::Maths_Vector2DAdd(&target, &uv, &OFFSETS_F[i]);
					mapBlockValue(map, sx + oi->x, sy + oi->y).uvCoord = uv;
				}
				// dist is dead here; a volatile copy of k makes the Scale argument a temporary VC5 cannot trace back
				// to k (stock loads k once and copies it) and keeps target in memory as stock.
				dist = *(volatile real32*)&k;
				Gods98::Maths_Vector2DScale(&tuv, &tuv, dist);
				Gods98::Maths_Vector2DAdd(&tuv, &tuv, &target);
				vertices[dirOff].tu = factor * tuv.x;
				vertices[dirOff].tv = factor * tuv.y;
			}

			Gods98::Container_Mesh_SetVertices(map->mesh, groupID, 0, 4, vertices);
		}
	}

}

// <LegoRR.exe @00450f30>
/// Recalculate the shared vertex normal at grid point (bx,by), averaging the normals of the
/// surrounding blocks that don't have a texture match with each other.

void __cdecl LegoRR::Map3D_UpdateBlockNormals(Map3D* map, uint32 bx, uint32 by)
{
	// Blocks sharing this vertex, and which of their corners it is (index = Direction).
	Point2F blockOffsets[4] = {
		{  0.0f,  0.0f },
		{ -1.0f,  0.0f },
		{ -1.0f, -1.0f },
		{  0.0f, -1.0f },
	};
	Vector3F vertNormalsOut[4] = {
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	};
	Vector3F vertNormalsIn[4];

	const real32 fx = (real32)bx;
	const real32 fy = (real32)by;
	for (uint32 i = 0; i < 4; i++) {
		real32 ox0 = blockOffsets[i].x;
		blockOffsets[i].x = ox0 + fx;
		blockOffsets[i].y += fy;
	}

	for (uint32 i = 0; i < 4; i++) {
		Map3D_GetBlockDirectionNormal(map, (sint32)blockOffsets[i].x, (sint32)blockOffsets[i].y, (Direction)i, &vertNormalsIn[i]);
	}

	for (uint32 o = 0; o < 4; o++) {
		const sint32 oy = (sint32)blockOffsets[o].y;
		const sint32 ox = (sint32)blockOffsets[o].x;
		for (uint32 n = 0; n < 4; n++) {
			const sint32 ny = (sint32)blockOffsets[n].y;
			const sint32 nx = (sint32)blockOffsets[n].x;
			if (!Map3D_BlockPairHasTextureMatch(map, ox, oy, nx, ny)) {
				Gods98::Maths_Vector3DAdd(&vertNormalsOut[o], &vertNormalsIn[n], &vertNormalsOut[o]);
			}
		}

		Gods98::Maths_Vector3DNormalize(&vertNormalsOut[o]);
	}

	for (uint32 i = 0; i < 4; i++) {
		Map3D_SetBlockDirectionNormal(map, (sint32)blockOffsets[i].x, (sint32)blockOffsets[i].y, (Direction)i, &vertNormalsOut[i]);
	}
}

// <LegoRR.exe @00451180>
/// Can these two (different, in-range) blocks' textures border each other (from the texture mapping table)?
bool32 __cdecl LegoRR::Map3D_BlockPairHasTextureMatch(Map3D* map, uint32 bx1, uint32 by1, uint32 bx2, uint32 by2)
{
	if (by1 == by2 && bx1 == bx2)
		return false;
	if (bx1 >= map->blockWidth || by1 >= map->blockHeight || bx2 >= map->blockWidth || by2 >= map->blockHeight)
		return false;

	const uint8 tex1 = (uint8)mapBlockValue(map, bx1, by1).texture;
	const uint8 tex2 = (uint8)mapBlockValue(map, bx2, by2).texture;
	if (tex1 == 0xff || tex2 == 0xff)
		return false;

	for (uint32 i = 0; i < map->texsNum[tex1]; i++) {
		if (map->texsGrid[tex1][i] == tex2)
			return true;
	}
	return false;
}

// <LegoRR.exe @00451230>
/// Set the normal of one corner vertex of a block.
void __cdecl LegoRR::Map3D_SetBlockDirectionNormal(Map3D* map, uint32 bx, uint32 by, Direction direction, const Vector3F* normal)
{
	const uint32 groupID = by * map->blockWidth + bx;
	if (bx < map->blockWidth && by < map->blockHeight) {
		const uint32 index = ((mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) ? ((direction + 1) & 0x3) : direction);
		Vertex vertex;
		Gods98::Container_Mesh_GetVertices(map->mesh, groupID, index, 1, &vertex);
		vertex.normal = *normal;
		Gods98::Container_Mesh_SetVertices(map->mesh, groupID, index, 1, &vertex);
	}
}

// <LegoRR.exe @004512d0>
/// Get the face normal at one corner of a block: the triangle's plane normal, or the
/// normalised sum of both for the corners on the shared diagonal.

bool32 __cdecl LegoRR::Map3D_GetBlockDirectionNormal(Map3D* map, uint32 bx, uint32 by, Direction direction, OUT Vector3F* normal)
{
	if (bx < map->blockWidth && by < map->blockHeight) {
		if (mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) {
			direction = (Direction)((direction + 1) & 0x3);
		}

		if (direction == 0) {
			*normal = mapBlockValue(map, bx, by).normalA;
		}
		if (direction == 2) {
			*normal = mapBlockValue(map, bx, by).normalB;
		}
		if (direction == 1 || direction == 3) {
			*normal = mapBlockValue(map, bx, by).normalA;
			Gods98::Maths_Vector3DAdd(normal, &mapBlockValue(map, bx, by).normalB, normal);
			Gods98::Maths_Vector3DNormalize(normal);
		}
		return true;
	}
	normal->x = normal->y = normal->z = 0.0f;
	return false;
}

// <LegoRR.exe @00451450>
/// Move one corner vertex of a block by a vector.
void __cdecl LegoRR::Map3D_MoveBlockDirectionVertex(Map3D* map, uint32 bx, uint32 by, Direction direction, const Vector3F* vertDist)
{
	const uint32 groupID = by * map->blockWidth + bx;
	if (bx < map->blockWidth && by < map->blockHeight) {
		const uint32 index = ((mapBlockValue(map, bx, by).flags3D & MAP3DBLOCK_FLAG_ROTATED) ? ((direction + 1) & 0x3) : direction);
		Vertex vertex;
		Gods98::Container_Mesh_GetVertices(map->mesh, groupID, index, 1, &vertex);
		real32 vx = vertDist->x;
		vertex.position.x = vx + vertex.position.x;
		vertex.position.y = vertDist->y + vertex.position.y;
		vertex.position.z = vertDist->z + vertex.position.z;
		Gods98::Container_Mesh_SetVertices(map->mesh, groupID, index, 1, &vertex);
	}
}

// <LegoRR.exe @004514f0>
/// Recalculate a block's two triangle plane normals from its mesh vertices.

void __cdecl LegoRR::Map3D_GenerateBlockPlaneNormals(Map3D* map, uint32 bx, uint32 by)
{
	Vertex vertices[4];

	if ((bx < map->blockWidth) && (by < map->blockHeight)) {
		Gods98::Container_Mesh_GetVertices(map->mesh, by * map->blockWidth + bx, 0, 4, vertices);
		Gods98::Maths_PlaneNormal(&map->blocks3D[by * map->gridWidth + bx].normalA, &vertices[0].position, &vertices[1].position, &vertices[3].position);
		Gods98::Maths_PlaneNormal(&map->blocks3D[by * map->gridWidth + bx].normalB, &vertices[1].position, &vertices[2].position, &vertices[3].position);
	}
}

// <LegoRR.exe @004515a0>
/// Get the grid dimensions from a loaded map file.
void __cdecl LegoRR::Map3D_MapFileGetSpecs(const MapFileInfo* mapFileInfo, OUT uint32* width, OUT uint32* height)
{
	*width = mapFileInfo->width;
	*height = mapFileInfo->height;
}

// <LegoRR.exe @004515c0>
/// Get a block value from a loaded map file.
uint16 __cdecl LegoRR::Map3D_MapFileBlockValue(const MapFileInfo* mapFile, uint32 bx, uint32 by, uint32 gridWidth)
{
	return mapFile->blocks[gridWidth * by + bx];
}

// <LegoRR.exe @004515e0>
/// Intersect a ray with a block's two triangles, returning the nearer hit (if any).

bool32 __cdecl LegoRR::Map3D_RayBlockIntersection(Map3D* map, uint32 bx, uint32 by, const Vector3F* rayOrigin, const Vector3F* ray, OUT Vector3F* vector)
{
	Vector3F v[4];
	Vector3F normal;
	Vector3F hit[2];
	Vector3F diffA, diffB;
	Point2F poly[4];
	Point2F point;
	bool32 rotated, insideA, insideB;

	rotated = Map3D_GetBlockVertexPositions(map, bx, by, v);
	insideA = false;
	insideB = false;

	normal = mapBlockValue(map, bx, by).normalA;
	if (Gods98::Maths_RayPlaneIntersection(&hit[0], rayOrigin, ray, &v[0], &normal)) {
		if (!rotated) {
			poly[0].x = v[0].x; poly[0].y = v[0].y;
			poly[1].x = v[1].x; poly[1].y = v[1].y;
			poly[2].x = v[3].x; poly[2].y = v[3].y;
			poly[3].x = v[0].x; poly[3].y = v[0].y;
		} else {
			poly[0].x = v[0].x; poly[0].y = v[0].y;
			poly[1].x = v[2].x; poly[1].y = v[2].y;
			poly[2].x = v[3].x; poly[2].y = v[3].y;
			poly[3].x = v[0].x; poly[3].y = v[0].y;
		}
		point.x = hit[0].x;
		point.y = hit[0].y;
		if (Gods98::Maths_PointInsidePoly(&point, &poly[0], &poly[1], 3)) {
			insideA = true;
		}
	}

	normal = mapBlockValue(map, bx, by).normalB;
	if (Gods98::Maths_RayPlaneIntersection(&hit[1], rayOrigin, ray, &v[2], &normal)) {
		if (!rotated) {
			poly[0].x = v[1].x; poly[0].y = v[1].y;
			poly[1].x = v[2].x; poly[1].y = v[2].y;
			poly[2].x = v[3].x; poly[2].y = v[3].y;
			poly[3].x = v[1].x; poly[3].y = v[1].y;
		} else {
			poly[0].x = v[0].x; poly[0].y = v[0].y;
			poly[1].x = v[1].x; poly[1].y = v[1].y;
			poly[2].x = v[2].x; poly[2].y = v[2].y;
			poly[3].x = v[0].x; poly[3].y = v[0].y;
		}
		point.x = hit[1].x;
		point.y = hit[1].y;
		if (Gods98::Maths_PointInsidePoly(&point, &poly[0], &poly[1], 3)) {
			insideB = true;
		}
	}

	if (!insideA && !insideB)
		return false;

	if (insideA && insideB) {
		Gods98::Maths_Vector3DSubtract(&diffA, &hit[0], rayOrigin);
		Gods98::Maths_Vector3DSubtract(&diffB, &hit[1], rayOrigin);
		if (!(Gods98::Maths_Vector3DModulus(&diffA) < Gods98::Maths_Vector3DModulus(&diffB))) {
			*vector = hit[1];
			return true;
		}
		*vector = hit[0];
		return true;
	}
	else if (insideA) {
		*vector = hit[0];
		return true;
	}
	*vector = hit[1];
	return true;
}

#pragma endregion
