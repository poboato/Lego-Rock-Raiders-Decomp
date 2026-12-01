// Smoke.cpp : 
//

#include "../Gods98/Errors.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Mesh.h"
#include "../Gods98/Viewports.h"

#include "Lego.h"
#include "SFX.h"
#include "Map3D.h"

#include "Smoke.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(38, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00552100>
__declspec(selectany) Smoke_Globs smokeGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00465380>
bool32 __cdecl LegoRR::Smoke_Initialise(void)
{
	smokeGlobs.firstSmoke = nullptr;
	smokeGlobs.lastSmoke  = nullptr;
	smokeGlobs.textureCount = 0;
	return true;
}

// <LegoRR.exe @004653a0>
void __cdecl LegoRR::Smoke_LoadTextures(const char* dirname, const char* basename, uint32 textureCount)
{
	Error_Fatal(textureCount > _countof(smokeGlobs.textureList), "Smoke_LoadTextures: Too many textures for textureCount");
	
	char buffBmp[260];
	char buffDir[260];
	
	smokeGlobs.textureCount = textureCount;
	for (uint32 i = 0; i < textureCount; i++) {
		// Can be refactored into a single sprintf statement.
		std::sprintf(buffDir, "%s\\", dirname); // directory
		std::sprintf(buffBmp, "%s%i.bmp", basename, i); // directory+filename

		smokeGlobs.textureList[i] = Gods98::Mesh_LoadTexture(buffDir, buffBmp, nullptr, nullptr);
	}
}

// thickness: a range of (0.0f,1.0f], which simply determines the number of smoke groups (clouds?).
//   0 is invalid. 0.1 -> 1 cloud, 0.9 -> 9 clouds, 1.0 -> 10 clouds (max).
// Valid Smoke_Type modes: 0, 1, 2
// 
// <LegoRR.exe @00465430>

LegoRR::Smoke* __cdecl LegoRR::Smoke_CreateSmokeArea(OPTIONAL IN Gods98::Container* attachedCont, uint32 bx, uint32 by, const Vector3F* dirVec, real32 r, real32 g, real32 b, real32 thickness, real32 animSpeed, Smoke_Type smokeType, uint32 randomness, SFX_ID sfxID)
{
	// Stock keeps the group-loop counter at function scope, initialised up front: this is what puts
	// the constant 0 in ebx (shared with the counter) and 2 in ebp.
	uint32 i = 0;
	const uint32 faceData[6] = {
		0, 3, 2, 2, 1, 0,
	};

	Smoke* smoke = (Smoke*)Gods98::Mem_Alloc(sizeof(Smoke));
	std::memset(smoke, 0, sizeof(Smoke));

	if (smokeType == Smoke_Type_Looping || Smoke_Type_Dissipate == smokeType) {
		Map3D* map = noinline(Lego_GetMap)();
		Gods98::Container* root = Gods98::Container_GetRoot();
		const uint32 blockSizeUnits = (uint32)(sint32)(map->BlockSize * 0.6f); // __ftol

		Vector3F worldPos; // local_24
		Map3D_BlockToWorldPos(map, bx, by, &worldPos.x, &worldPos.y);
		const real32 halfBlockSize = (real32)blockSizeUnits * 0.5f;

		// Arbitrary randomness numbers: 4-digits of arbitraryness! :D
		const uint32 rx = (randomness % 4254) % blockSizeUnits;
		const uint32 ry = (randomness % 1515) % blockSizeUnits;
		worldPos.x += (real32)rx - halfBlockSize;
		worldPos.y += (real32)ry - halfBlockSize;
		worldPos.z = Map3D_GetWorldZ(map, worldPos.x, worldPos.y);

		smoke->cont = Gods98::Container_Create(root);
		/// MACRO: Container_SetWorldPosition => Container_SetPosition
		Gods98::Container_SetWorldPosition(smoke->cont, worldPos.x, worldPos.y, worldPos.z);

		// We've created our own container, and need to manage disposing of it.
		smoke->flags = SMOKE_FLAG_OWNCONTAINER; // Mode 0,2
		
		// SFX setup:
		smoke->sfxOrigin = worldPos;

		// 1-in-4 chance for SFX: `(randomness % 4) == 0`.
		if (0 == (randomness & 0x3)) {
			smoke->sfxID = sfxID;
		}
	}
	else if (smokeType == Smoke_Type_Attach) {
		smoke->cont = attachedCont; // User has passed in an existing container for Smoke to use.
		smoke->flags = SMOKE_FLAG_BROKEN_UNK_4; // Mode 1
	}
	else {
		Error_Fatal(true, "Smoke_CreateSmokeArea: smokeType must be of value 0, 1, or 2");
	}

	const bool32 isDissipate = (smokeType == Smoke_Type_Dissipate);
	smoke->dirVec.x = dirVec->x;
	smoke->dirVec.y = dirVec->y;
	smoke->dirVec.z = dirVec->z;
	Gods98::Maths_Vector3DNormalize(&smoke->dirVec);

	smoke->colour.r = r;
	smoke->colour.g = g;
	smoke->colour.b = b;

	if (isDissipate) {
		smoke->groupCount = 4;
		smoke->numRepeats = 0;
		smoke->flags |= SMOKE_FLAG_REPEATCOUNT; // Mode 2
		smoke->animSpeed = 2.0f;
	}
	else {
		// Stock tests `||`, which is always true, so groupCount is always thickness * 10.
		if (thickness > 0.0f || thickness < 1.0f) {
			smoke->groupCount = (uint32)(sint32)(thickness * 10.0f); // __ftol
		}
		else { // Invalid argument (or maybe zero is treated as default). Use max groupCount.
			smoke->groupCount = 10;
		}
		smoke->animSpeed = animSpeed;
	}

	/// MACRO: Mesh_Create => Mesh_CreateOnFrame
	Gods98::Mesh_RenderFlags renderFlags = (Gods98::Mesh_RenderFlags::MESH_TRANSFORM_FLAG_IDENTITY|Gods98::Mesh_RenderFlags::MESH_RENDER_FLAG_ALPHASA1) /*0x4800*/;
	smoke->mesh = Gods98::Mesh_Create(smoke->cont, Smoke_MeshRenderCallback, renderFlags, smoke);

	for (; i < smoke->groupCount; i++) {
		
		uint32 groupID = Gods98::Mesh_AddGroup(smoke->mesh, 4, 2, 3, faceData);
		Smoke_Group* sgroup = &smoke->groupList[groupID];
		Gods98::Mesh_SetGroupTexture(smoke->mesh, groupID, smokeGlobs.textureList[i % smokeGlobs.textureCount]);
		
		/// MACRO: Mesh_SetGroupDiffuse  => Mesh_SetGroupColour
		///        Mesh_SetGroupEmissive => Mesh_SetGroupColour
		Gods98::Mesh_SetGroupDiffuse(smoke->mesh, groupID, r, g, b);
		Gods98::Mesh_SetGroupEmissive(smoke->mesh, groupID, r * 0.2f, g * 0.2f, b * 0.2f);
		Gods98::Mesh_HideGroup(smoke->mesh, groupID, true);

		// Stock draws float_28's random value first, then height's (signed `% 4`).
		sgroup->float_28 = (real32)(Gods98::Maths_RandInt32() % 4) + 6.0f; // [6,9]
		sgroup->height = (real32)(Gods98::Maths_RandInt32() % 4) + sgroup->float_28 + 2.0f; // [8,14] ([6,9] + [2,5])

		if (!(!(smoke->flags & SMOKE_FLAG_REPEATCOUNT))) {
			sgroup->height += sgroup->height;
		} else {
			sgroup->float_28 *= 0.5f;
		}
	}

	smoke->newSmokeTimer = 0.0f;

	if (smokeType != Smoke_Type_Dissipate) {
		// We don't create all smoke groups at once, but only as the newSmokeTimer counts down to zero.
		// During the creation/update process, the timer may count-down enough (but really can it?)...
		//  so we loop through the max possible groups and try to add new smoke.
		// Each loop also updates ALL smoke groups, so this may be some form of initial state for the smoke.
		// 
		// Like, you enter a level and it would be weird if the smoke rising effect
		//  just started from nothing when its a constant behaviour.
		for (uint32 i = 0; i < 10; i++) {

			/// WARNING: Smoke_Group_Show changes `smoke->newSmokeTimer`. So we can't be assured that
			//           This condition will always succeed.
			// Condition always true because of the above `smoke->newSmokeTimer = 0.0f;` assignment.
			//  And the below `smoke->newSmokeTimer -= 5.0f;` compound assignment.
			if (smoke->newSmokeTimer <= 0.0f) {

				for (sint32 groupID = 0; groupID < smoke->groupCount; groupID++) {
					if (!(*(groupID + smoke->groupList)).used) {
						Smoke_Group_Show(smoke, groupID);
						break; // Unused group found, use this for the outer `FOR 0-9` loop.
					}
				}
			}
			
			// Some kind of change to counteract Smoke_Group_Show or Smoke_Group_Update(?)
			smoke->newSmokeTimer -= 5.0f;

			for (uint32 groupID = 0; groupID < smoke->groupCount; groupID++) {
				if (smoke->groupList[groupID].used) {
					Smoke_Group_Update(smoke, groupID, 5.0f);
				}
			}
		}
	}

	// Insert smoke item into doubly-linked list.
	smoke->previous = smokeGlobs.lastSmoke;
	if (smokeGlobs.firstSmoke == nullptr) {
		smokeGlobs.firstSmoke = smoke;
	}
	else {
		smokeGlobs.lastSmoke->next = smoke;
	}
	smokeGlobs.lastSmoke = smoke;

	return smoke;
}

// <LegoRR.exe @00465970>
void __cdecl LegoRR::Smoke_RemoveAll(void)
{
	Smoke* smoke = smokeGlobs.firstSmoke;
	while (smoke != nullptr) {
		Smoke* smokeNext = smoke->next; // No guarantee this isn't changed by `Smoke_Remove`
		Smoke_Remove(smoke, smoke->cont);
		smoke = smokeNext;
	}

	/// TODO: Is this FULLY handled by Smoke_Remove or not?
	///       And what about `smokeGlobs.lastSmoke`?
	smokeGlobs.firstSmoke = nullptr;
}

// <LegoRR.exe @004659b0>

void __cdecl LegoRR::Smoke_Remove(Smoke* smoke, Gods98::Container* attachedCont)
{
	if (!(!(smoke->flags & SMOKE_FLAG_OWNCONTAINER))) {
		/// MACRO: Mesh_Remove => Mesh_RemoveFromContainer
		Gods98::Mesh_RemoveFromContainer(smoke->mesh, smoke->cont);
		
		Gods98::Container_Remove(smoke->cont);
	} else {
		// Remove mesh from the passed attached container.
		/// MACRO: Mesh_Remove => Mesh_RemoveFromContainer
		Gods98::Mesh_RemoveFromContainer(smoke->mesh, attachedCont);
	}

	if (smokeGlobs.lastSmoke == smoke) {
		Smoke* prev = smoke->previous;
		smokeGlobs.lastSmoke = prev;
		if (prev == nullptr) {
			smokeGlobs.firstSmoke = nullptr;
			Gods98::Mem_Free(smoke);
			return;
		}
	}

	if (smoke->next != nullptr) {
		smoke->next->previous = smoke->previous;
		if (smoke->next->previous == nullptr) {
			smokeGlobs.firstSmoke = smoke->next;
		}
	}

	if (smoke->previous != nullptr) {
		smoke->previous->next = smoke->next;
	}

	if (smoke->sound3DPlayHandle != 0) {
		SFX_Sound3D_StopSound(smoke->sound3DPlayHandle);
	}

	Gods98::Mem_Free(smoke);
}

// <LegoRR.exe @00465a90>
void __cdecl LegoRR::Smoke_HideAll(bool32 hide)
{
	Smoke* smoke = smokeGlobs.firstSmoke;
	if (smoke != nullptr) {
		do {
			Smoke_Hide(smoke, hide);
			smoke = smoke->next;
		} while (smoke != nullptr);
	}
}

// <LegoRR.exe @00465ac0>
void __cdecl LegoRR::Smoke_Hide(Smoke* smoke, bool32 hide)
{
	Gods98::Mesh_Hide(smoke->mesh, hide);
	if (hide)
		smoke->flags |= SMOKE_FLAG_HIDDEN;
	else
		smoke->flags &= ~SMOKE_FLAG_HIDDEN;
}

// <LegoRR.exe @00465b00>
void __cdecl LegoRR::Smoke_Update(real32 elapsedGame)
{
	Smoke* smoke = smokeGlobs.firstSmoke;
	while (smoke != nullptr) {
		Smoke* smokeNext = smoke->next;
		sint32 noGroupsUsed = 1;

		if (!(smoke->flags & SMOKE_FLAG_SFXFAILED) && smoke->sound3DPlayHandle == 0) {
			if (smoke->sfxID != SFX_NULL) {
				// Start looping sound, so this will only be called once per smoke until Smoke_Remove.
				smoke->sound3DPlayHandle = SFX_Random_PlaySound3DOnContainer(nullptr, smoke->sfxID, true, false, &smoke->sfxOrigin);
			}
			if (smoke->sound3DPlayHandle == 0) {
				// SFX failed to play, but we don't want to try playing it again.
				// This flag usage is really awkward, in that its ONLY used to
				//  prevent the outer if statement condition from succeeding.
				smoke->flags |= SMOKE_FLAG_SFXFAILED;
			}
		}

		if (!(smoke->flags & SMOKE_FLAG_HIDDEN)) {
			// If not both repeat flags set.
			if (!((smoke->flags & SMOKE_FLAG_REPEATCOUNT) && (smoke->flags & SMOKE_FLAG_REPEATEND))) {

				if (smoke->newSmokeTimer <= 0.0f) {
					for (uint32 groupID = 0; groupID < smoke->groupCount; groupID++) {
						// Find an available smoke group to show.
						if (!smoke->groupList[groupID].used) {
							Smoke_Group_Show(smoke, groupID);
							break;
						}
					}
				}
				smoke->newSmokeTimer -= elapsedGame;
			}

			for (uint32 groupID = 0; groupID < smoke->groupCount; groupID++) {
				if (smoke->groupList[groupID].used) {
					Smoke_Group_Update(smoke, groupID, elapsedGame);
					noGroupsUsed = 0;
				}
			}

			// If both of the repeat flags.
			if ((smoke->flags & SMOKE_FLAG_REPEATCOUNT) && (smoke->flags & SMOKE_FLAG_REPEATEND) && noGroupsUsed) {
				Smoke_Remove(smoke, smoke->cont);
			}
		}

		smoke = smokeNext;
	}
}

// <LegoRR.exe @00465c50>
void __cdecl LegoRR::Smoke_Group_Show(Smoke* smoke, uint32 groupID)
{
	Smoke_Group* sgroup = &smoke->groupList[groupID];

	// Stock shape: the random and move vectors are built in one local (negate z, then one
	// Vector3DScale by 0.17), the position in another, and both are struct-copied into the group.
	Vector3F r, pos;

	if (smoke->flags & SMOKE_FLAG_REPEATCOUNT) {
		if (smoke->numRepeats == 3)
			smoke->flags |= SMOKE_FLAG_REPEATEND;
		smoke->numRepeats++;
	}
	sgroup->used = true;
	Gods98::Mesh_HideGroup(smoke->mesh, groupID, false);
	Gods98::Maths_Vector3DRandom(&r);
	// The double `* 1.0` folds away (no code, no new $T) but changes VC5's schedule of the store
	// block after Container_GetPosition: with ageTimer zeroed first it gives stock's order.
	r.z = (real32)(-std::fabs(r.z) * 1.0);
	Gods98::Maths_Vector3DScale(&r, &r, 0.17f);
	r.z -= 0.83f;
	sgroup->randVec = r;
	Gods98::Maths_Vector3DAdd(&r, &smoke->dirVec, &r);
	real32 speed = -smoke->animSpeed;
	speed /= r.z;
	Gods98::Maths_Vector3DScale(&r, &r, speed);
	smoke->flags = SMOKE_FLAG_BROKEN_UNK_4;
	Gods98::Container_GetPosition(smoke->cont, nullptr, &pos);
	sgroup->position = pos;
	sgroup->moveVec = r;
	sgroup->ageTimer = 0.0f;
	sgroup->risenDistance = 0.0f;
	sgroup->riseLimit = 40 + (Gods98::Maths_RandInt32() % 30); // stock calls the game's own LCG, not the CRT rand
	smoke->newSmokeTimer = (0.5f / smoke->animSpeed) * sgroup->height;
}

// <LegoRR.exe @00465e00>
void __cdecl LegoRR::Smoke_Group_Update(Smoke* smoke, uint32 groupID, real32 elapsedGame)
{
	Smoke_Group* sgroup = &smoke->groupList[groupID];

	// Stock inlines Maths_RayEndPoint (scale into a temporary, then add) and takes the rise
	// distance from the scaled z through a named local.
	Vector3F tmp;
	Gods98::Maths_Vector3DScale(&tmp, &sgroup->moveVec, elapsedGame);
	Gods98::Maths_Vector3DAdd(&sgroup->position, &sgroup->position, &tmp);
	real32 up = std::fabs(tmp.z);
	sgroup->risenDistance += up;

	if (sgroup->risenDistance >= (real32)sgroup->riseLimit) {
		sgroup->used = false;
		Gods98::Mesh_HideGroup(smoke->mesh, groupID, true);
	}
	else {
		// Fade away as smoke rises.

		// Written as an add of a negation (same fsubr): this gives stock's store order, ageTimer
		// before alpha; `0.7f - x * 0.7f` stores alpha first.
		real32 alpha = -((sgroup->risenDistance / (real32)sgroup->riseLimit) * 0.7f) + 0.7f;
		sgroup->ageTimer += elapsedGame;
		Gods98::Mesh_SetGroupAlpha(smoke->mesh, groupID, alpha);

	}
}

// <LegoRR.exe @00465ee0>
void __cdecl LegoRR::Smoke_MeshRenderCallback(Gods98::Mesh* mesh, void* data, Gods98::Viewport* view)
{
	Vector3F lightPos;

	Gods98::Container* light = noinline(Lego_GetCurrentViewLight)();
	Gods98::Container_GetPosition(light, 0, &lightPos);

	Smoke* smoke = (Smoke*)data;
	for (uint32 groupID = 0; groupID < smoke->groupCount; groupID++) {
		if (smoke->groupList[groupID].used) {
			Smoke_Group_MeshRenderCallback(smoke, groupID, view, &lightPos);
		}
	}
}

// <LegoRR.exe @00465f40>
void __cdecl LegoRR::Smoke_Group_MeshRenderCallback(Smoke* smoke, uint32 groupID, Gods98::Viewport* view, const Vector3F* lightPos)
{
	Vector3F vertPoses[4];
	const Point2F textCoords[4] = {
		{ 0.0f, 1.0f },
		{ 0.0f, 0.0f },
		{ 1.0f, 0.0f },
		{ 1.0f, 1.0f },
	};

	const Smoke_Group* sgroup = &smoke->groupList[groupID];

	Vector3F viewDir, viewUp;

	// Stock: the camera is fetched as its own statement, and the perpendicular is the inline
	// cross product of (0,0,-1) with viewDir (VC5 folds the zero terms).
	Gods98::Container* cam = Gods98::Viewport_GetCamera(view);
	Gods98::Container_GetOrientation(cam, nullptr, &viewDir, &viewUp);
	Vector3F heightVec = { 0.0f, 0.0f, -1.0f };
	Vector3F perpendicular;
	Gods98::Maths_Vector3DCrossProduct(&perpendicular, &heightVec, &viewDir);

	// 0.3f and 0.7f are lazy radians(?)
	if (viewDir.z > 0.3f) {
		Gods98::Maths_Vector3DRotate(&heightVec, &heightVec, &perpendicular, 0.7f);
	}

	// Stock reads float_28 before the division: both widths are taken into named locals first,
	// and each scale factor is a block temporary applied component by component.
	real32 f28 = sgroup->float_28;
	real32 f2c = sgroup->height;
	const real32 baseScalar = (sgroup->risenDistance / (real32)sgroup->riseLimit) + 1.0f;

	{ real32 s = f28 * baseScalar; perpendicular.x *= s; perpendicular.y *= s; perpendicular.z *= s; }
	{ real32 t = f2c * baseScalar; heightVec.x *= t; heightVec.y *= t; heightVec.z *= t; }

	Gods98::Maths_Vector3DAdd(     &vertPoses[0], &sgroup->position, &perpendicular);
	Gods98::Maths_Vector3DSubtract(&vertPoses[1], &sgroup->position, &perpendicular);
	
	Gods98::Maths_Vector3DSubtract(&vertPoses[2], &vertPoses[1], &heightVec);
	Gods98::Maths_Vector3DSubtract(&vertPoses[3], &vertPoses[0], &heightVec);

	Gods98::Mesh_SetVertices_PointNormalAt(smoke->mesh, groupID, 0, 4, vertPoses, lightPos,
										   reinterpret_cast<real32(*)[2]>(const_cast<Point2F*>(textCoords)));
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00552134>
__declspec(selectany) char unused_00552134[12] = { 0 };
}
