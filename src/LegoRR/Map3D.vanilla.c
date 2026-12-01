/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
/* <windows.h> first: without it VC5 /TC keeps the constant 0 in edi and x in ebp for
   Map3D_InitRoughness (70/403); with it the register roles are stock's. */
#include <windows.h>
#include "vanilla_c.h"

/* Map3D_InitRoughness: only the fields it touches, at their offsets. */
typedef struct Container Container;
typedef struct IR_Point2F { real32 x, y; } IR_Point2F;
typedef struct IR_Vector3F { real32 x, y, z; } IR_Vector3F;
typedef struct IR_Vertex { IR_Vector3F position; IR_Vector3F normal; real32 tu, tv; uint32 colour; } IR_Vertex;
typedef struct IR_Block { char pad0[0x1a]; uint8 heightValue; char pad1[0x28 - 0x1b]; } IR_Block;
typedef struct IR_Size2F { real32 width, height; } IR_Size2F;
typedef struct IR_Map3D {
	uint32 blockWidth, blockHeight, gridWidth, pad0c;
	real32 BlockSize, RoughLevel;
	IR_Size2F worldDimensions_fnegx;
	real32 peakZ;
	Container* mesh;
	IR_Block* blocks3D;
} IR_Map3D;

/* vcmatch-c @0044e790 */
// <LegoRR.exe @0044e4d0>
void __cdecl Map3D_InitRoughness(IR_Map3D* map)
{
	extern uint32 __cdecl Container_Mesh_SetVertices(Container* cont, uint32 groupID, uint32 index, uint32 count, IR_Vertex* values);
	IR_Point2F offsets[4];
	real32 roughLevel;
	IR_Vertex vertices[4];
	uint32 x, y, i;

	offsets[0].x = 0.0f; offsets[0].y = 0.0f;
	offsets[1].x = 1.0f; offsets[1].y = 0.0f;
	offsets[2].x = 1.0f; offsets[2].y = 1.0f;
	offsets[3].x = 0.0f; offsets[3].y = 1.0f;
	roughLevel = map->RoughLevel;

	for (y = 0; y < map->blockHeight; y++) {
		for (x = 0; x < map->blockWidth; x++) {
			for (i = 0; i < 4; i++) {
				/* The casts are written in the expressions: VC5 hoists (real32)y to the x-loop
				   preheader and (real32)x to the x-loop body, as stock does. */
				vertices[i].position.x = ((real32)x + offsets[i].x) * map->BlockSize + map->worldDimensions_fnegx.width;
				vertices[i].position.y = map->worldDimensions_fnegx.height - (offsets[i].y + (real32)y) * map->BlockSize;
				/* Stored, then compared and copied through the vertex: stock keeps two copies of z. */
				vertices[i].position.z = -((real32)map->blocks3D[(y + (sint32)offsets[i].y) * map->gridWidth + x + (sint32)offsets[i].x].heightValue * roughLevel);
				if (vertices[i].position.z < map->peakZ) map->peakZ = vertices[i].position.z;
			}
			Container_Mesh_SetVertices(map->mesh, y * map->blockWidth + x, 0, 4, vertices);
		}
	}
}
/* end @0044e790 */
