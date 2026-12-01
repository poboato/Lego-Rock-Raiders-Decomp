// Debug.h : 
//

#pragma once

#include "GameCommon.h"
#include "Lego.h"

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum class Debug_RouteVisualAuto
{
	None,
	TrackedOnRadar,
	AllFriendly,
	All,
};

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct Debug_RouteVisual
{
	LegoObject* object;
	Gods98::Container* contMeshLines; // Block-to-block lines for the full route.
	Gods98::Container* contMeshCurve; // Between-block curve lines for the current block section.
	bool autoAdded; // Auto-added units can be removed during UpdateAll (manually adding overwrites this).
};

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions




#pragma region RouteVisual






























#pragma endregion

#pragma endregion

}
