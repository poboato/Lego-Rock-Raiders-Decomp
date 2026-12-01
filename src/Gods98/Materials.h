// Materials.h : 
//
/// APIS: IDirect3DRM3, IDirect3DRMMaterial[12]
/// DEPENDENCIES: Main, (Errors)
/// DEPENDENTS: Map3D

#pragma once

#include "../common.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

// Essentially a typedef pointer to IDirect3DRMMaterial2 (when treated as Material*)
struct Material
{
	uint32 dummy;
};
assert_sizeof_at(Material, 0x4, 26);

/// ALT: Similar to the Movie/Animation C wrapper typedefs
//typedef void Material;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004894c0>
Material* __cdecl Material_Create(real32 emissiveRed, real32 emissiveGreen, real32 emissiveBlue,
								  real32 specularRed, real32 specularGreen, real32 specularBlue, real32 power);










#pragma endregion

}
