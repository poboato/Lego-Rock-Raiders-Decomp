// Materials.cpp : 
//

#include "../platform/d3drm.h"

#include "Errors.h"
#include "Graphics.h"

#include "Materials.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004894c0>
Gods98::Material* __cdecl Gods98::Material_Create(real32 emissiveRed, real32 emissiveGreen, real32 emissiveBlue,
									real32 specularRed, real32 specularGreen, real32 specularBlue, real32 power)
{

	IDirect3DRMMaterial2* mat;

	if (lpD3DRM()->CreateMaterial(power, &mat) == D3DRM_OK) {
		mat->SetEmissive(emissiveRed, emissiveGreen, emissiveBlue);
		mat->SetSpecular(specularRed, specularGreen, specularBlue);
		return (Material*) mat;
	}

	return nullptr;
}

#pragma endregion
