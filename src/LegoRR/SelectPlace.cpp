// SelectPlace.cpp : 
//

#include "Lego.h"

#include "Map3D.h"
#include "SelectPlace.h"

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define SELECTPLACE_TRIANGLEARROW	true	// Use a triangle instead of an arrow.

#if !SELECTPLACE_TRIANGLEARROW
// VERTPOSES are used as both the Vertex 2D points and UVs.
static constexpr const Point2F SELECTPLACE_ARROW_VERTPOSES[7] = {
	{ 0.50f, 0.0f }, //                .0     //
	{ 0.00f, 0.5f }, // Arrow head    / \     //
	{ 1.00f, 0.5f }, //            1/_4 3_\2  //
	{ 0.70f, 0.5f }, // Arrow tail    | |     //
	{ 0.30f, 0.5f }, //               |_|     //
	{ 0.30f, 1.0f }, //               5 6     //
	{ 0.70f, 1.0f } };

static constexpr const uint32 SELECTPLACE_ARROW_FACEDATA[9] = { 0, 1, 2,
																		  3, 4, 6,
																		  4, 5, 6 };

// Size to scale the arrow by.
static constexpr const Size2F SELECTPLACE_ARROW_SCALE = { 0.5f, 0.5f };

// Offset to draw the arrow at relative to the center of the block. Applied after SIZE.
static constexpr const Point2F SELECTPLACE_ARROW_OFFSET = { 0.0f, -0.1f };

// The arrow will align itself with the world Z at each of its vertex points, instead of using the highest Z value.
static constexpr const bool SELECTPLACE_ARROW_USEWORLDZ = false;

#else
static const Point2F SELECTPLACE_ARROW_VERTPOSES[3] = {
	{ 0.50f, 0.0f }, //                 /\0   //
	{ 0.00f, 1.0f }, // Triangle head  /  \   //
	{ 1.00f, 1.0f }  //              1/____\2 //
};

static const uint32 SELECTPLACE_ARROW_FACEDATA[3] = { 0, 1, 2 };

static constexpr const Size2F SELECTPLACE_ARROW_SCALE = { 0.38f, 0.25f };

static constexpr const Point2F SELECTPLACE_ARROW_OFFSET = { 0.00f, -0.30f };

static constexpr const bool SELECTPLACE_ARROW_USEWORLDZ = true;

#endif

// Height to draw above the select place tile mesh.
static constexpr const real32 SELECTPLACE_ARROW_DEPTH = 0.1f;

static constexpr const ColourRGBAF SELECTPLACE_ARROW_COLOUR = { 1.0f, 1.0f, 1.0f, 0.4f };

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @005013c8>
Point2I s_TransformShapePoints[SELECTPLACE_MAXSHAPEPOINTS];
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// `tileDepth` is the Z height of each coloured square when drawing the building placement grid.
// <LegoRR.exe @00463f00>

LegoRR::SelectPlace* __cdecl LegoRR::SelectPlace_Create(Gods98::Container* contRoot, real32 tileDepth)
{
	SelectPlace* selectPlace = (SelectPlace*)Gods98::Mem_Alloc(8);
	if (selectPlace != nullptr) {
		std::memset(selectPlace, 0, 8);

		if ((selectPlace->contMesh = Gods98::Container_MakeMesh2(contRoot, Gods98::Container_MeshType::Transparent)) != nullptr) {
			real32 tuList[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
			real32 tvList[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
			Vector3F normals[5] = {
				{  0.0f,  0.0f, -1.0f },
				{  0.0f,  1.0f,  0.0f },
				{  1.0f,  0.0f,  0.0f },
				{  0.0f, -1.0f,  0.0f },
				{ -1.0f,  0.0f,  0.0f },
			};
			uint32 faceInit[6] = { 0, 1, 3, 1, 2, 3 };
			uint32 faceData[30];
			Vertex vertices[4];
			uint32 groupID, i, j;

			for (i = 0; i < 5; i++) {
				for (j = 0; j < 6; j++) {
					faceData[(i * 6) + j] = faceInit[j] + (i * 4);
				}
			}

			selectPlace->tileDepth = tileDepth;

			for (groupID = 0; groupID < SELECTPLACE_MAXSHAPETILES; groupID++) {
				Gods98::Container_Mesh_AddGroup(selectPlace->contMesh, 20, 10, 3, faceData);
				for (i = 0; i < 5; i++) {
					for (j = 0; j < 4; j++) {
						vertices[j].normal = normals[i];
						vertices[j].colour = 0xffffffff;
						vertices[j].tu = tuList[j];
						vertices[j].tv = tvList[j];
					}
					Gods98::Container_Mesh_SetVertices(selectPlace->contMesh, groupID, (i * 4), 4, vertices);
				}
				Gods98::Container_Mesh_SetQuality(selectPlace->contMesh, groupID, Gods98::Container_Quality::Gouraud);
			}

			Gods98::Container_Hide(selectPlace->contMesh, true);
			return selectPlace;
		}
		Gods98::Mem_Free(selectPlace);
	}
	return nullptr;
}

// Returns a temporary list of transformed points. This value is valid until the next function call.
// <LegoRR.exe @00464110>
const Point2I* __cdecl LegoRR::SelectPlace_TransformShapePoints(const Point2I* translation, const Point2I* shapePoints, uint32 shapeCount, Direction rotation)
{

	sint32 t;
	if (shapeCount > 0) {
		Point2I* dst = s_TransformShapePoints;
		const Point2I* src = shapePoints;
		do {
			// Whole-struct copy: VC5 then bases the cursor on dst->x, as stock does (member copies bias it to dst->y).
			*dst = *src;
			switch (((sint32)rotation + 0x8000) % 4) {
			case DIRECTION_UP:
				break;
			case DIRECTION_RIGHT:
				t = dst->x;
				dst->x = -dst->y;
				dst->y = t;
				break;
			case DIRECTION_DOWN:
				dst->x = -dst->x;
				dst->y = -dst->y;
				break;
			case DIRECTION_LEFT:
				t = dst->x;
				dst->x = dst->y;
				dst->y = -t;
				break;
			}
			dst->x += translation->x;
			dst->y += translation->y;
			dst++;
			src++;
		} while (--shapeCount != 0);
	}
	return s_TransformShapePoints;

}

// Checks the validity of a selection placement and updates the render state of the SelectPlace tiles.
// Returns the temporary result of SelectPlace_TransformShapePoints, or null.
// `waterEntrances` is a signed int, because a value of `-1` (or lower) is required to define the origin tile as a Yellow Path tile.
// <LegoRR.exe: address not established>

namespace LegoRR {
// Stock compares a shape tile with the next one through a single &pShape[i + 1] (both fields read from
// one pointer), as an inline helper gives.
static __inline bool32 SelectPlace_SamePoint(const Point2I* a, const Point2I* b)
{
	return (a->x == b->x && a->y == b->y);
}
// Same compare with the parameters swapped, for the first loop: VC5 creates the strength-reduced pointers in
// argument-evaluation order (right to left), so this order gives stock's pointer increments.
static __inline bool32 SelectPlace_SamePoint2(const Point2I* b, const Point2I* a)
{
	return (a->x == b->x && a->y == b->y);
}
}





namespace LegoRR {
static __inline bool32 SelectPlace_PathConnection(const Point2I* pShape, uint32 shapeCount)
{
	bool32 nonSolidConnection, anyConnection, shapeHasPath, adjacentPath;
	uint32 i = 0, dir;
	nonSolidConnection = false;
	anyConnection = false;
	shapeHasPath = false;
	for (; i < shapeCount; i++) {
		// Declared in the loop: VC5 hoists the initialisation to just before the loop, as stock does.
		const Point2I DIRECTIONS[DIRECTION__COUNT] = {
			{  0, -1 },
			{  1,  0 },
			{  0,  1 },
			{ -1,  0 },
		};
		Point2I pos; // block scope: stock reuses its slot for shapeCount - 1 in the second loop
		adjacentPath = false;
		// y and the current point of the compare read through a pointer, x through the array: VC5 then keeps
		// pShape alone in ebx before the loop and updates it in place for the y cursor, as stock does.
		const Point2I* cur = &pShape[i];
		for (dir = 0; dir < DIRECTION__COUNT; dir++) {
			pos.x = DIRECTIONS[dir].x + pShape[i].x;
			pos.y = cur->y + DIRECTIONS[dir].y;
			if (Level_Block_IsPath(&pos) && !Level_Block_IsPathBuilding(&pos)) {
				anyConnection = true;
				adjacentPath = true;
			}
		}
		if (i < shapeCount - 1 && SelectPlace_SamePoint2(&pShape[i + 1], cur)) {
			if (adjacentPath) nonSolidConnection = true;
			shapeHasPath = true;
			i++;
		}
	}
	if (shapeHasPath) anyConnection = nonSolidConnection;
	return anyConnection;
}
}
const Point2I* __cdecl LegoRR::SelectPlace_CheckAndUpdate(SelectPlace* selectPlace, const Point2I* blockPos, const Point2I* shapePoints, uint32 shapeCount, Direction direction, Map3D* map, sint32 waterEntrances)
{
	Vector3F selectVertPoses[8];
	Vertex vertices[20];
	// Plain locals (with loop 1 in the inline helper) give stock's frame order tileIndex 0x28, canPlace 0x2c,
	// pShape 0x30, anyConnection 0x34.
	bool32 canPlace;
	const Point2I* pShape;
	bool32 okRoughness, anyConnection;
	bool32 isRepeatedPath, isWaterEntrance;
	real32 r, g, b;
	uint32 j, k;
	uint32 i;
	uint32 tileIndex = 0;
	const uint32 VERT_INDEX[20] = {
		0, 1, 2, 3, 0, 4, 5, 1, 1, 5, 6, 2, 2, 6, 7, 3, 3, 7, 4, 0,
	};

	canPlace = true; // set here, not at the declaration: stock's prologue constant order
	pShape = SelectPlace_TransformShapePoints(blockPos, shapePoints, shapeCount, direction);
	okRoughness = Map3D_CheckBuildingTolerance(Lego_GetMap(), pShape, shapeCount, Lego_GetLevel()->BuildingTolerance, Lego_GetLevel()->BuildingMaxVariation);
	// A no-code accessor call: one more inline expansion keeps the module's $T/$L numbering unchanged after
	// the shapePoints cursor below.
	Lego_GetLevel();

	anyConnection = SelectPlace_PathConnection(pShape, shapeCount);

	for (i = 0; i < shapeCount; i++) {
		// The current point goes through a cursor (the dead shapePoints parameter) at every use: VC5 then steps
		// i, the cursor and the &pShape[i + 1] pointer in stock's order at both increments of i.
		shapePoints = &pShape[i];
		// Plain if/else flags: VC5 threads the isRepeatedPath = false arm out of line after the ret, as stock does.
		if (i < shapeCount - 1 && SelectPlace_SamePoint(shapePoints, &pShape[i + 1])) isRepeatedPath = true;
		else isRepeatedPath = false;
		if (isRepeatedPath && tileIndex < waterEntrances + 1) isWaterEntrance = true;
		else isWaterEntrance = false;

		if (!Level_CanBuildOnBlock(shapePoints->x, shapePoints->y, isRepeatedPath, isWaterEntrance) || !anyConnection || Level_BlockPointerCheck(blockPos)) {
			canPlace = false;
			r = 0.6f; g = 0.0f; b = 0.0f;
		}
		else if (isWaterEntrance) {
			r = 0.0f; g = 0.7f; b = 0.9f;
		}
		else if (isRepeatedPath) {
			r = 0.7f; g = 0.7f; b = 0.0f;
		}
		else if (!okRoughness) {
			canPlace = false;
			r = 0.7f; g = 0.0f; b = 0.7f;
		}
		else {
			r = 0.0f; g = 0.7f; b = 0.1f;
		}
		Gods98::Container_Mesh_SetColourAlpha(selectPlace->contMesh, tileIndex, r, g, b, 0.2f);
		Gods98::Container_Mesh_SetEmissive(selectPlace->contMesh, tileIndex, r * 0.5f, g * 0.5f, b * 0.5f);

		if (Map3D_IsInsideDimensions(map, shapePoints->x, shapePoints->y)) {
			Map3D_GetBlockVertexPositions_NoRot(map, shapePoints->x, shapePoints->y, selectVertPoses);
			for (j = 0; j < 4; j++) {
				selectVertPoses[j + 4] = selectVertPoses[j];
				selectVertPoses[j].z -= selectPlace->tileDepth;
			}
			Gods98::Container_Mesh_GetVertices(selectPlace->contMesh, tileIndex, 0, 20, vertices);
			for (j = 0; j < 5; j++) {
				for (k = 0; k < 4; k++) {
					vertices[(j * 4) + k].position = selectVertPoses[VERT_INDEX[(j * 4) + k]];
				}
			}
			Gods98::Container_Mesh_SetVertices(selectPlace->contMesh, tileIndex, 0, 20, vertices);
			Gods98::Container_Mesh_HideGroup(selectPlace->contMesh, tileIndex, false);
		}
		else {
			Gods98::Container_Mesh_HideGroup(selectPlace->contMesh, tileIndex, true);
		}
		tileIndex++;
		if (isRepeatedPath) i++;
	}

	for (; tileIndex < SELECTPLACE_MAXSHAPETILES; tileIndex++) {
		Gods98::Container_Mesh_HideGroup(selectPlace->contMesh, tileIndex, true);
	}
	return (canPlace ? pShape : nullptr);
}

// <LegoRR.exe @00464720>
void __cdecl LegoRR::SelectPlace_Hide(SelectPlace* selectPlace, bool32 hide)
{
	Gods98::Container_Hide(selectPlace->contMesh, hide);

}

#pragma endregion
