// Vehicle.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Activities.h"
#include "MeshLOD.h"
#include "LegoObject.h"
#include "Upgrade.h"
#include "Weapons.h"

#include "Vehicle.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0046c3d0>
bool32 __cdecl LegoRR::Vehicle_IsCameraFlipDir(VehicleModel* vehicle)
{

	return vehicle->cameraFlipDir == BoolTri::BOOL3_TRUE;
}

// <LegoRR.exe @0046c3f0>

bool32 __cdecl LegoRR::Vehicle_SetActivity(VehicleModel* vehicle, const char* activityName, real32 elapsed)
{
	MeshLOD_RemoveTargets(vehicle->polyMedium1);

	vehicle->drillNull = nullptr;
	vehicle->depositNull = nullptr;
	vehicle->driverNull = nullptr;
	for (uint32 i = 0; i < vehicle->cameraNullFrames; i++) {
		vehicle->cameraNulls[i] = nullptr;
	}
	for (uint32 i = 0; i < vehicle->carryNullFrames; i++) {
		vehicle->carryNulls[i] = nullptr;
	}

	bool32 success = Gods98::Container_SetActivity(vehicle->contAct1, activityName);
	vehicle->flags &= ~VEHICLE_FLAG_NOACTIVITY1;

	if (!success && (vehicle->flags & VEHICLE_FLAG_HOLDMISSING)) {
		if (!Gods98::Container_IsCurrentActivity(vehicle->contAct1, activityName)) {
			vehicle->flags |= VEHICLE_FLAG_NOACTIVITY1;
		}
	}
	if (vehicle->contAct2 != nullptr) {
		bool32 success2 = Gods98::Container_SetActivity(vehicle->contAct2, activityName);
		success |= success2;
	}

	if (!(vehicle->flags & VEHICLE_FLAG_NOACTIVITY1)) {
		Gods98::Container_SetAnimationTime(vehicle->contAct1, elapsed);
	}
	if (vehicle->contAct2 != nullptr) {
		Gods98::Container_SetAnimationTime(vehicle->contAct2, elapsed);
	}
	Vehicle_PopulateWheelNulls(vehicle);
	Vehicle_SetUpgradeActivity(vehicle, activityName);
	return success;
}

// <LegoRR.exe @0046c510>

void __cdecl LegoRR::Vehicle_SetUpgradeActivity(VehicleModel* vehicle, OPTIONAL const char* activityName)
{
	LegoObject* upg;
	Upgrade_PartModel* upgradePart;
	Upgrade_PartInfo* partInfo;
	Gods98::Container* partParentCont;
	Gods98::Container* partChildCont;
	const char* partName;
	uint32 i, j, index, zero;

	upg = vehicle->upgrades.firstObject;

	for (i = 0; i < WEAPON_MAXWEAPONS; i++) {
		vehicle->weapons.weaponParts[i] = nullptr;
		vehicle->weapons.yPivotNulls[i] = nullptr;
		vehicle->weapons.xPivotNulls[i] = nullptr;
		for (j = 0; j < WEAPON_MAXFIRES; j++) {
			vehicle->weapons.fireNullPairs[i][j] = nullptr;
		}
	}

	vehicle->weapons.weaponCount = 0;

	for (; upg != nullptr; upg = upgradePart->nextObject) {

		upgradePart = upg->upgradePart;
		partInfo = upgradePart->partInfo;

		partParentCont = Vehicle_FindNull(vehicle, partInfo->nullObjectName, partInfo->nullFrameNo);
		partChildCont = Upgrade_Part_GetActivityContainer(upgradePart);
		Gods98::Container_SetParent(partChildCont, partParentCont);
		Gods98::Container_ClearTransform(partChildCont);
		if (activityName != nullptr) {
			Upgrade_Part_SetActivity(upgradePart, activityName);
		}
		else {
			const char* standName = objectGlobs.activityName[Activity_Stand];
			Gods98::Container_SetActivity(upgradePart->cont, standName);
		}

		if (partInfo->weaponName != nullptr) {
			index = vehicle->weapons.weaponCount;
			zero = 0;

			vehicle->weapons.fireNullPairFrames[index] = 0;

			for (j = 0; j < WEAPON_MAXFIRES; j++) {
				vehicle->weapons.fireNullPairs[index][j] = nullptr;
				partName = Gods98::Container_FormatPartName(vehicle->contAct1, vehicle->fireNullName, &vehicle->weapons.fireNullPairFrames[index]);
				vehicle->weapons.fireNullPairs[index][vehicle->weapons.fireNullPairFrames[index]] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
				if (vehicle->weapons.fireNullPairs[index][vehicle->weapons.fireNullPairFrames[index]++] == nullptr) break;
			}

			partName = Gods98::Container_FormatPartName(vehicle->contAct1, vehicle->xPivot, &zero);
			vehicle->weapons.xPivotNulls[index] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);

			partName = Gods98::Container_FormatPartName(vehicle->contAct1, vehicle->yPivot, &zero);
			vehicle->weapons.yPivotNulls[index] = Gods98::Container_SearchTree(partChildCont, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);

			vehicle->weapons.weaponParts[index] = partInfo;
			vehicle->weapons.weaponCount++;
		}
	}
}

// <LegoRR.exe @0046c6f0>
bool32 __cdecl LegoRR::Vehicle_Load(OUT VehicleModel* vehicle, LegoObject_ID objID, Gods98::Container* root, const char* filename, const char* gameName)
{
	std::memset(vehicle, 0, sizeof(VehicleModel));

	char* pathParts[100];
	char baseDir[1024];
	char fullNameBuff[1024];

	char* actFileNames[10]; // stock frame size; Util_Tokenise has no upper limit

	char inputBuff[1024];

	char wheelFileName[1024]; // stock builds the wheel mesh path in its own buffer

	std::strcpy(inputBuff, filename); // Copy filename to a buffer so we can modify the string.

	uint32 numParts = Gods98::Util_Tokenise(inputBuff, actFileNames, ",");

	vehicle->contAct1 = Gods98::Container_Load(root, actFileNames[0], "ACT", true);
	if (vehicle->contAct1 != nullptr) {
		if (numParts == 2) {
			vehicle->contAct2 = Gods98::Container_Load(vehicle->contAct1, actFileNames[1], "ACT", true);
		}
		else {
			vehicle->contAct2 = nullptr;
			Error_Warn((numParts != 1), "Vehicle definition must have either 0 or 1 commas!");
		}

		// Preserve the stock path tokenisation and separator restoration sequence.
		const char* name = actFileNames[0];
		std::strcpy(baseDir, actFileNames[0]);

		numParts = Gods98::Util_Tokenise(baseDir, pathParts, "\\");

		for (uint32 i = 1; i < numParts; i++) {
			pathParts[i][-1] = '\\';
		}
		std::sprintf(fullNameBuff, "%s\\%s.%s", baseDir, pathParts[numParts - 1], ACTIVITY_FILESUFFIX);

		Gods98::Config* config1 = Gods98::Config_Load(fullNameBuff);
		if (config1 != nullptr) {

			vehicle->cameraNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "CameraNullName"));
			if (vehicle->cameraNullName != nullptr) {
				vehicle->cameraNullFrames = Config_GetIntValue(config1, Config_ID(gameName, "CameraNullFrames"));
				vehicle->cameraFlipDir = Gods98::Config_GetBoolValue(config1, Config_ID(gameName, "CameraFlipDir"));
			}
			else {
				vehicle->cameraNullFrames = 0;
			}

			vehicle->carryNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "CarryNullName"));
			if (vehicle->carryNullName != nullptr) {
				vehicle->carryNullFrames = Config_GetIntValue(config1, Config_ID(gameName, "CarryNullFrames"));
			}
			else {
				vehicle->carryNullFrames = 0;
			}

			vehicle->drillNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "DrillNullName"));
			vehicle->depositNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "DepositNullName"));
			vehicle->driverNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "DriverNullName"));
			vehicle->fireNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "FireNullName"));

			vehicle->yPivot = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "yPivot"));
			vehicle->xPivot = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "xPivot"));

			// 0.0f is a valid value, so we need to properly check for the property's existence.
			if (Gods98::Config_GetTempStringValue(config1, Config_ID(gameName, "PivotMaxZ")) != nullptr) {
				vehicle->weapons.pivotMaxZ = Config_GetRealValue(config1, Config_ID(gameName, "PivotMaxZ"));
			}
			else {
				vehicle->weapons.pivotMaxZ = 1.0f;
			}
			// 0.0f is a valid value, so we need to properly check for the property's existence.
			if (Gods98::Config_GetTempStringValue(config1, Config_ID(gameName, "PivotMinZ")) != nullptr) {
				vehicle->weapons.pivotMinZ = Config_GetRealValue(config1, Config_ID(gameName, "PivotMinZ"));
			}
			else {
				vehicle->weapons.pivotMinZ = -1.0f;
			}
			
			Upgrade_Load(&vehicle->upgrades, config1, gameName);

			// The game expects all vehicles to have wheels defined for them, even if none are visible.

			// Stock reads an allocated copy, builds the path from baseDir and frees the copy.
			char* wheelMeshName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "WheelMesh"));
			if (wheelMeshName != nullptr) {
				std::sprintf(wheelFileName, "%s\\%s", baseDir, wheelMeshName);
				Gods98::Mem_Free(wheelMeshName);

				vehicle->wheelNullName = Gods98::Config_GetStringValue(config1, Config_ID(gameName, "WheelNullName"));
				if (vehicle->wheelNullName != nullptr) {

					// Stock clears contWheels before the wheel load and wheelNulls after it, reads the
					// container type directly and clears the other wheels again on failure.
					std::memset(vehicle->contWheels, 0, sizeof(vehicle->contWheels));
					vehicle->contWheels[0] = Gods98::Container_Load(vehicle->contAct1, wheelFileName, "LWO", false);
					vehicle->wheelNullFrames = 1;
					for (uint32 i = 0; i < VEHICLE_MAXWHEELS; i++) {
						vehicle->wheelNulls[i] = nullptr;
					}
					if (vehicle->contWheels[0] != nullptr) {
						if (0.0f == (vehicle->wheelRadius = Config_GetRealValue(config1, Config_ID(gameName, "WheelRadius")))) {
							if (vehicle->contWheels[0]->type == Gods98::Container_Type::Mesh) {
								Box3F box;
								Gods98::Container_Mesh_GetBox(vehicle->contWheels[0], &box);
								vehicle->wheelRadius = (box.max.y - box.min.y) * 0.5f;
								Gods98::Container_Mesh_SetQuality(vehicle->contWheels[0], 0, Gods98::Container_Quality::Gouraud);
							}
							else {
								vehicle->wheelRadius = 3.0f;
							}
						}
					}
					else {
						vehicle->wheelRadius = 0.0f;
						for (uint32 i = 1; i < VEHICLE_MAXWHEELS; i++) {
							vehicle->contWheels[i] = nullptr;
						}
					}

					vehicle->polyMedium1 = LegoObject_LoadMeshLOD(config1, gameName, actFileNames[0], LOD_MediumPoly, 1);

					if (vehicle->contAct2 != nullptr) {
						// Get the filename from the path so we can build our desired path: e.g. "path\to\myObject\myObject.ae"
						// Note that Container_Load already does this for "ACT" type files,
						//  but we need the path for things not handled by Container.
						name = actFileNames[1];
						std::strcpy(baseDir, actFileNames[1]);

						numParts = Gods98::Util_Tokenise(baseDir, pathParts, "\\");

						for (uint32 i = 1; i < numParts; i++) {
							pathParts[i][-1] = '\\';
						}
						std::sprintf(fullNameBuff, "%s\\%s.%s", baseDir, pathParts[numParts - 1], ACTIVITY_FILESUFFIX);

						Gods98::Config* config2 = Gods98::Config_Load(fullNameBuff);
						if (config2 != nullptr) {
							vehicle->polyMedium2 = LegoObject_LoadMeshLOD(config2, gameName, actFileNames[1], LOD_MediumPoly, 1);

						}
					}

					vehicle->flags = VEHICLE_FLAG_SOURCE;
					if (Config_GetBoolOrFalse(config1, Config_ID(gameName, "HoldMissing"))) {
						vehicle->flags |= VEHICLE_FLAG_HOLDMISSING;
					}

					vehicle->wheelLastUp.x = vehicle->wheelLastUp.y = 0.0f;
					vehicle->wheelLastUp.z = -1.0f;

					vehicle->objID = objID;
					Gods98::Config_Free(config1);
					return true;
				}
				/// TODO: Free WheelNullName allocated string on failure.
			}
			/// TODO: Free all allocated strings on failure.
			/// TODO: We need a function to free the upgrade model on failure.
			Gods98::Config_Free(config1);
		}
		/// TODO: Remove container on failure.
	}
	return false;
}

// Similar to `Vehicle_Load`, this does not free the passed pointer.
// <LegoRR.exe @0046ce10>

void __cdecl LegoRR::Vehicle_Remove(VehicleModel* vehicle)
{
	Vehicle_SetUpgradeLevel(vehicle, -1);

	if (vehicle->flags & VEHICLE_FLAG_SOURCE) {
		if (vehicle->cameraNullName != nullptr) {
			Gods98::Mem_Free(vehicle->cameraNullName);
		}
		if (vehicle->wheelNullName != nullptr) {
			Gods98::Mem_Free(vehicle->wheelNullName);
		}
		if (vehicle->drillNullName != nullptr) {
			Gods98::Mem_Free(vehicle->drillNullName);
		}
		if (vehicle->fireNullName != nullptr) {
			Gods98::Mem_Free(vehicle->fireNullName);
		}
	}

	{
		Gods98::Container** pWheelRef = vehicle->wheelNulls;
		int i = 6;
		do {
			if (pWheelRef[-6] != nullptr) {
				Gods98::Container_Remove(pWheelRef[-6]);
			}
			if (*pWheelRef != nullptr) {
				Gods98::Container_Remove(*pWheelRef);
			}
			pWheelRef++;
			i--;
		} while (i != 0);
	}

	Gods98::Container_Remove(vehicle->contAct1);
	if (vehicle->contAct2 != nullptr) {
		Gods98::Container_Remove(vehicle->contAct2);
	}

}

// <LegoRR.exe @0046ced0>
void __cdecl LegoRR::Vehicle_SwapPolyMedium(VehicleModel* vehicle, bool32 swap)
{

	MeshLOD_SwapTarget(vehicle->polyMedium1, vehicle->contAct1, !swap, 0);
	if (vehicle->contAct2 != nullptr && vehicle->polyMedium2 != nullptr)
	{
		MeshLOD_SwapTarget(vehicle->polyMedium2, vehicle->contAct2, !swap, 0);
	}
}

// <LegoRR.exe @0046cf20>
void __cdecl LegoRR::Vehicle_SwapPolyHigh(VehicleModel* vehicle, bool32 swap)
{

	Vehicle_SwapPolyMedium(vehicle, swap);
}

// <LegoRR.exe @0046cf40>
bool32 __cdecl LegoRR::Vehicle_CanUpgradeType(VehicleModel* vehicle, LegoObject_UpgradeType upgradeType, bool32 current)
{

	const LegoObject_UpgradeFlags mask = LegoObject_UpgradeToFlag(upgradeType);

	if (current && (Vehicle_GetUpgradeLevel(vehicle) & mask)) {
		// This type is currently upgraded, can't upgrade again.
		return false;
	}
	// Fallback to checking upgrade capabilities, if not currently upgraded.
	return (vehicle->upgrades.levelFlags & mask);
}

// <LegoRR.exe @0046cf80>
uint32 __cdecl LegoRR::Vehicle_GetUpgradeLevel(VehicleModel* vehicle)
{

	return vehicle->upgrades.currentLevel;
}

// <LegoRR.exe @0046cf90>
void __cdecl LegoRR::Vehicle_SetUpgradeLevel(VehicleModel* vehicle, uint32 objLevel)
{
	log_firstcall();

	Upgrade_SetUpgradeLevel(&vehicle->upgrades, objLevel);
	Vehicle_SetUpgradeActivity(vehicle, nullptr);
}

// <LegoRR.exe @0046cfc0>

void __cdecl LegoRR::Vehicle_HideWheels(VehicleModel* vehicle, bool32 hide)
{
	Gods98::Container** pWheel;
	int i;
	
	pWheel = vehicle->contWheels;
	i = 6;
	do {
		if (*pWheel != nullptr) {
			Gods98::Container_Hide(*pWheel, hide);
		}
		pWheel++;
		i--;
	} while (i != 0);
}

// <LegoRR.exe @0046cff0>
bool32 __cdecl LegoRR::Vehicle_Clone(IN VehicleModel* srcVehicle, OUT VehicleModel* destVehicle)
{
	log_firstcall();

	// Directly copy data from source model.
	*destVehicle = *srcVehicle;

	// This is a cloned model, and doesn't own string memory allocations.
	destVehicle->flags &= ~VEHICLE_FLAG_SOURCE;

	// Clone activity containers.
	destVehicle->contAct1 = Gods98::Container_Clone(srcVehicle->contAct1);
	if (destVehicle->contAct1 != nullptr) {
		// Clone and parent second activity container.
		if (srcVehicle->contAct2 != nullptr) {
			destVehicle->contAct2 = Gods98::Container_Clone(srcVehicle->contAct2);
			Gods98::Container_SetParent(destVehicle->contAct2, destVehicle->contAct1);
			Gods98::Container_SetPosition(destVehicle->contAct2, destVehicle->contAct1, 0.0f, 0.0f, 0.0f);
			Gods98::Container_SetOrientation(destVehicle->contAct2, destVehicle->contAct1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
			Gods98::Container_SetPerspectiveCorrection(destVehicle->contAct2, true);
		}

		// Clone MeshLODs.
		destVehicle->polyMedium1 = MeshLOD_Clone(srcVehicle->polyMedium1);
		if (srcVehicle->polyMedium2 != nullptr) {
			destVehicle->polyMedium2 = MeshLOD_Clone(srcVehicle->polyMedium2);
		}

		Gods98::Container_SetPerspectiveCorrection(destVehicle->contAct1, true);

		// Clone wheel mesh containers.
		Vehicle_PopulateWheelNulls(destVehicle);
		/// TODO: Should we be cloning and parenting contWheels before populating Nulls!??

		/// JANK: Source vehicle models can never be used directly because only the first wheel is ever assigned.
		///       This is also why cloning is passing srcVehicle->contWheels[0], but assigning to index i.
		if (srcVehicle->contWheels[0] != nullptr) {
			/// TODO: Does cloning more than the first contWheel have any effect?
			for (uint32 i = 0; i < destVehicle->wheelNullFrames; i++) {
				destVehicle->contWheels[i] = Gods98::Container_Clone(srcVehicle->contWheels[0]);
				if (destVehicle->contWheels[i] != nullptr) {
					Gods98::Container_SetParent(destVehicle->contWheels[i], destVehicle->contAct1);
					Gods98::Container_SetPerspectiveCorrection(destVehicle->contWheels[i], true);
				}
			}
		}

		return true;
	}
	return false;
}

// <LegoRR.exe @0046d140>
void __cdecl LegoRR::Vehicle_SetOwnerObject(VehicleModel* vehicle, LegoObject* liveObj)
{

	Gods98::Container_SetUserData(vehicle->contAct1, liveObj);
	if (vehicle->contAct2 != nullptr)
	{
		Gods98::Container_SetUserData(vehicle->contAct2, liveObj);
	}

	for (uint32 i = 0; i < vehicle->wheelNullFrames; i++)
	{
		if (vehicle->contWheels[i] != nullptr)
		{
			Gods98::Container_SetUserData(vehicle->contWheels[i], liveObj);
		}
	}
}

// <LegoRR.exe: no separate copy>
real32 __cdecl LegoRR::Vehicle_GetAnimationTime(VehicleModel* vehicle)
{

	return Gods98::Container_GetAnimationTime(vehicle->contAct1);
}

// <LegoRR.exe @0046d1c0>

real32 __cdecl LegoRR::Vehicle_MoveAnimation(VehicleModel* vehicle, real32 elapsed1, real32 elapsed2, uint32 repeatCount)
{
	real32 overrun;

	if (!(vehicle->flags & VehicleFlags::VEHICLE_FLAG_NOACTIVITY1)) {
		overrun = Gods98::Container_MoveAnimation(vehicle->contAct1, elapsed1);
	}
	else {
		overrun = 0.0f;
	}

	real32 total = (vehicle->contAct2 != nullptr) ? Gods98::Container_MoveAnimation(vehicle->contAct2, elapsed2) : overrun;

	if (repeatCount > 1 && !(0.0f == total)) {
		return total - (real32)(Gods98::Container_GetAnimationFrames(vehicle->contAct1) * (repeatCount - 1));
	}
	return total;
}

// <LegoRR.exe @0046d260>
void __cdecl LegoRR::Vehicle_PopulateWheelNulls(VehicleModel* vehicle)
{
	log_firstcall();

	vehicle->wheelNullFrames = 0;

	for (uint32 i = 0; i < VEHICLE_MAXWHEELS; i++) {
		const char* partName = Gods98::Container_FormatPartName(vehicle->contAct1, vehicle->wheelNullName, &i);
		vehicle->wheelNulls[i] = Gods98::Container_SearchTree(vehicle->contAct1, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
		if (vehicle->wheelNulls[i] != nullptr) {
			vehicle->wheelNullFrames++;
		}
	}
}

// <LegoRR.exe @0046d2c0>
void __cdecl LegoRR::Vehicle_Hide(VehicleModel* vehicle, bool32 hide)
{

	if (hide)
	{
		vehicle->flags |= VehicleFlags::VEHICLE_FLAG_HIDDEN;
	}
	else
	{
		vehicle->flags &= ~VehicleFlags::VEHICLE_FLAG_HIDDEN;
	}

	Gods98::Container_Hide(vehicle->contAct1, hide);
	if (vehicle->contAct2 != nullptr)
	{
		Gods98::Container_Hide(vehicle->contAct2, hide);
	}

	for (uint32 i = 0; i < vehicle->wheelNullFrames; i++)
	{
		if (vehicle->contWheels[i] != nullptr)
		{
			Gods98::Container_Hide(vehicle->contWheels[i], hide);
		}
	}
}

// <LegoRR.exe @0046d330>

bool32 __cdecl LegoRR::Vehicle_IsHidden(VehicleModel* vehicle)
{
	if (vehicle->flags & VehicleFlags::VEHICLE_FLAG_HIDDEN)
		return true;
	else
		return false;
}

// <LegoRR.exe @0046d350>
void __cdecl LegoRR::Vehicle_SetOrientation(VehicleModel* vehicle, real32 xDir, real32 yDir, real32 zDir)
{

	/// TODO: Should we be setting the up argument to negative wheelLastUp? (if wheelNullFrames != 0)
	Gods98::Container_SetOrientation(vehicle->contAct1, nullptr, xDir, yDir, zDir, 0.0f, 0.0f, -1.0f);
}

// <LegoRR.exe @0046d380>
void __cdecl LegoRR::Vehicle_SetPosition(VehicleModel* vehicle, real32 xPos, real32 yPos, GetWorldZCallback zCallback, Map3D* map)
{
	log_firstcall();













	Vector3F wheelPositions[VEHICLE_MAXWHEELS];
	struct { Vector3F planeA; Vector3F planeB; } pl;
	Vector3F up;
	Vector3F tempA;
	Vector3F direction;
	Vector3F tempB;
	Vector3F upOrient;
	real32 scale;
	uint32 i;

	// Cast of the parenthesised call: stock pushes the callback's float result as `push ecx; fstp [esp]`
	// after popping the callback's arguments.
	Gods98::Container_SetPosition(vehicle->contAct1, nullptr, xPos, yPos, (real32)(zCallback(xPos, yPos, map)));
	Gods98::Container_GetOrientation(vehicle->contAct1, nullptr, &direction, &upOrient);
	Gods98::Container_SetOrientation(vehicle->contAct1, nullptr, direction.x, direction.y, direction.z, 0.0f, 0.0f, -1.0f);

	if (vehicle->wheelNullFrames == 0) return;

	for (i = 0; i < vehicle->wheelNullFrames; i++) {
		Gods98::Container_GetPosition(vehicle->wheelNulls[i], nullptr, &wheelPositions[i]);
		wheelPositions[i].z = zCallback(wheelPositions[i].x, wheelPositions[i].y, map);
	}

	Gods98::Maths_Vector3DSubtract(&tempA, &wheelPositions[1], &wheelPositions[0]);
	Gods98::Maths_Vector3DSubtract(&tempB, &wheelPositions[1], &wheelPositions[2]);
	Gods98::Maths_Vector3DCrossProduct(&pl.planeA, &tempA, &tempB);
	Gods98::noinline(Maths_Vector3DScale)(&pl.planeA, &pl.planeA, 1.0f / Gods98::Maths_Vector3DModulus(&pl.planeA));
	Gods98::Maths_Vector3DSubtract(&tempA, &wheelPositions[3], &wheelPositions[2]);
	Gods98::Maths_Vector3DSubtract(&tempB, &wheelPositions[3], &wheelPositions[0]);
	Gods98::Maths_Vector3DCrossProduct(&pl.planeB, &tempA, &tempB);
	Gods98::noinline(Maths_Vector3DScale)(&pl.planeB, &pl.planeB, 1.0f / Gods98::Maths_Vector3DModulus(&pl.planeB));
	Gods98::Maths_Vector3DAdd(&up, &pl.planeA, &pl.planeA + 1); // planeA + planeB (one past planeA inside the struct: no padding between the two Vector3F)
	Gods98::noinline(Maths_Vector3DScale)(&up, &up, 1.0f / Gods98::Maths_Vector3DModulus(&up));

	// _finite's int result is tested directly (std::isfinite adds a bool conversion after each call).
	if (!_finite(vehicle->wheelLastUp.x) || !_finite(vehicle->wheelLastUp.y) || !_finite(vehicle->wheelLastUp.y)) {
		vehicle->wheelLastUp = up;
	}

	// Inline Scale then Add (the body of Maths_RayEndPoint): written as `up + last * 0.4f`, VC5 folds it to
	// `up - last * -0.4f`; through the inline helpers it keeps stock's +0.4 constant and fadd.
	Gods98::Maths_Vector3DScale(&tempA, &vehicle->wheelLastUp, 0.4f);
	Gods98::Maths_Vector3DAdd(&up, &up, &tempA);
	Gods98::Maths_Vector3DScale(&up, &up, 1.0f / Gods98::Maths_Vector3DModulus(&up));
	vehicle->wheelLastUp = up;

	scale = Gods98::Maths_Vector3DDotProduct(&direction, &up);
	Gods98::Maths_Vector3DScale(&tempA, &up, scale);
	Gods98::Maths_Vector3DSubtract(&direction, &direction, &tempA);

	// Parenthesised negations: stock emits each `fchs` right after its `fld` (bare `-up.y` lets VC5 schedule
	// the argument push and a register load in between).
	Gods98::Container_SetOrientation(vehicle->contAct1, nullptr, direction.x, direction.y, direction.z, (-up.x), (-up.y), (-up.z));

	for (i = 0; i < vehicle->wheelNullFrames; i++) {
		Gods98::Container_GetPosition(vehicle->wheelNulls[i], nullptr, &wheelPositions[i]);
		// A named height keeps stock's order: callback first, then the trailing 0.0f is pushed.
		real32 zWheel = zCallback(wheelPositions[i].x, wheelPositions[i].y, map);
		Gods98::Container_AddTranslation(vehicle->wheelNulls[i], Gods98::Container_Combine::After, 0.0f,
			-(zWheel - wheelPositions[i].z - vehicle->wheelRadius), 0.0f);
	}
	for (i = 0; i < vehicle->wheelNullFrames; i++) {
		if (vehicle->contWheels[i] != nullptr) {
			Gods98::Container_SetPosition(vehicle->contWheels[i], vehicle->wheelNulls[i], 0.0f, 0.0f, 0.0f);
		}
	}
	for (i = 0; i < vehicle->wheelNullFrames; i++) {
		if (vehicle->contWheels[i] != nullptr) {
			Gods98::Container_GetPosition(vehicle->contWheels[i], nullptr, &wheelPositions[i]);
			Gods98::Maths_Vector3DSubtract(&tempB, &wheelPositions[i], &vehicle->wheelLastPositions[i]);
			scale = Gods98::Maths_Vector3DModulus(&tempB) / vehicle->wheelRadius;
			if (Gods98::Maths_Vector3DDotProduct(&tempB, &direction) < 0.0f) {
				scale = -scale;
			}
			Gods98::Container_AddRotation(vehicle->contWheels[i], Gods98::Container_Combine::Before, 1.0f, 0.0f, 0.0f, scale);
		}
	}
	for (i = 0; i < vehicle->wheelNullFrames; i++) {
		if (vehicle->contWheels[i] != nullptr) {
			Gods98::Container_GetPosition(vehicle->contWheels[i], nullptr, &vehicle->wheelLastPositions[i]);
		}
	}

}

// <LegoRR.exe @0046d9e0>
Gods98::Container* __cdecl LegoRR::Vehicle_GetActivityContainer(VehicleModel* vehicle)
{

	return vehicle->contAct1;
}

// <LegoRR.exe @0046d9f0>
Gods98::Container* __cdecl LegoRR::Vehicle_FindNull(VehicleModel* vehicle, char* name, uint32 frameNo)
{

	Gods98::Container* container = nullptr;
	if (vehicle->contAct2 != nullptr)
	{
		char const *partName = Gods98::Container_FormatPartName(vehicle->contAct2, name, &frameNo);
		container = Gods98::Container_SearchTree(vehicle->contAct2, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
	}

	if (container == nullptr)
	{
		char const* partName = Gods98::Container_FormatPartName(vehicle->contAct1, name, &frameNo);
		container = Gods98::Container_SearchTree(vehicle->contAct1, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
	}

	return container;
}

// <LegoRR.exe @0046da50>
Gods98::Container* __cdecl LegoRR::Vehicle_GetCameraNull(VehicleModel* vehicle, uint32 frameNo)
{
	log_firstcall();

	if (vehicle->cameraNullName != nullptr) {

		if (vehicle->cameraNulls[frameNo] != nullptr) {
			return vehicle->cameraNulls[frameNo];

		}

		vehicle->cameraNulls[frameNo] = Vehicle_FindNull(vehicle, vehicle->cameraNullName, frameNo);

		return vehicle->cameraNulls[frameNo];
	}
	return nullptr;
}

// <LegoRR.exe: no separate copy>
Gods98::Container* __cdecl LegoRR::Vehicle_GetDrillNull(VehicleModel* vehicle)
{

	if (vehicle->drillNullName != nullptr) {
		if (vehicle->drillNull != nullptr) {
			return vehicle->drillNull;
		}
		vehicle->drillNull = Vehicle_FindNull(vehicle, vehicle->drillNullName, 0);
		return vehicle->drillNull;
	}
	return nullptr;
}

// <LegoRR.exe @0046dac0>
Gods98::Container* __cdecl LegoRR::Vehicle_GetDepositNull(VehicleModel* vehicle)
{

	if (vehicle->depositNullName != nullptr) {
		if (vehicle->depositNull != nullptr) {
			return vehicle->depositNull;
		}
		vehicle->depositNull = Vehicle_FindNull(vehicle, vehicle->depositNullName, 0);
		return vehicle->depositNull;
	}
	return nullptr;
}

// <LegoRR.exe @0046daf0>
Gods98::Container* __cdecl LegoRR::Vehicle_GetDriverNull(VehicleModel* vehicle)
{

	if (vehicle->driverNullName != nullptr) {
		if (vehicle->driverNull != nullptr) {
			return vehicle->driverNull;
		}
		vehicle->driverNull = Vehicle_FindNull(vehicle, vehicle->driverNullName, 0);
		return vehicle->driverNull;
	}
	return nullptr;
}

// <LegoRR.exe @0046db20>
Gods98::Container* __cdecl LegoRR::Vehicle_GetCarryNull(VehicleModel* vehicle, uint32 frameNo)
{
	log_firstcall();

	if (vehicle->carryNullName != nullptr) {

		if (vehicle->carryNulls[frameNo] != nullptr) {
			return vehicle->carryNulls[frameNo];

		}

		vehicle->carryNulls[frameNo] = Vehicle_FindNull(vehicle, vehicle->carryNullName, frameNo);

		return vehicle->carryNulls[frameNo];
	}
	return nullptr;
}

// <LegoRR.exe @0046db60>
uint32 __cdecl LegoRR::Vehicle_GetCarryNullFrames(VehicleModel* vehicle)
{

	return vehicle->carryNullFrames;
}

// <LegoRR.exe @0046db70>
real32 __cdecl LegoRR::Vehicle_GetTransCoef(VehicleModel* vehicle)
{

	return Gods98::Container_GetTransCoef(vehicle->contAct1);
}

#pragma endregion
