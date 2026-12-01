// DamageText.cpp : 
//

#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Mesh.h"

#include "LegoObject.h"
#include "Stats.h"
#include "Lego.h"
#include "DamageFont.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004b8a58>
DamageText_Globs damageTextGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040a3d0>
void __cdecl LegoRR::DamageText_RemoveAll(void)
{
	for (uint32 i = 0; i < DAMAGETEXT_MAXSHOWN; i++) {
		DamageTextData* damageText = &damageTextGlobs.table[i];
		if (damageText->flags & DAMAGETEXT_FLAG_USED) {
			damageText->flags &= ~DAMAGETEXT_FLAG_USED;
			Gods98::Container_Hide(damageText->cont, true);
		}
	}
}

// <LegoRR.exe @0040a400>
void __cdecl LegoRR::DamageText_LoadTextures(const char* dirName, const char* fileBaseName)
{
	char baseDir[FILE_MAXPATH];
	char name[FILE_MAXPATH];
	uint32 i;

	i = 0;
	do {
		std::sprintf(baseDir, "%s\\", dirName);
		if (fileBaseName != nullptr) {
			std::sprintf(name, "%s%i.bmp", fileBaseName, i);
		}
		else {
			std::sprintf(name, "%i.bmp", i);
		}
		if (i == 10) {
			damageTextGlobs.fontTextMinus = Gods98::Mesh_LoadTexture(baseDir, name, nullptr, nullptr);
		}
		else {
			damageTextGlobs.fontTextDigitsTable[i] = Gods98::Mesh_LoadTexture(baseDir, name, nullptr, nullptr);
		}
		i = i + 1;
	} while (i < 11);
}

// <LegoRR.exe @0040a4b0>

void __cdecl LegoRR::DamageText_ShowNumber(LegoObject* liveObj, uint32 displayNumber)
{
	uint32 FACE_DATA[2 * 3] = {
		0, 2, 1,
		0, 3, 2,
	};
	DamageTextData* damageText;
	uint32 i;

	if (DamageText_CanShow(liveObj) && displayNumber != 0 && displayNumber < DAMAGETEXT_MAXVALUE) {
		if ((damageText = DamageText_GetNextFree()) != nullptr) {
			damageText->timer = 0.0f;
			damageText->offsetPos.y = 0.0f;
			damageText->offsetPos.x = 0.0f;
			damageText->offsetPos.z = -StatsObject_GetCollHeight(liveObj);

			if (damageText->cont == nullptr) {
				damageText->cont = Gods98::Container_Create(LegoObject_GetActivityContainer(liveObj));
				damageText->mesh = Gods98::Mesh_CreateOnFrame(damageText->cont->activityFrame, DamageText_MeshRenderCallback,
															  Gods98::Mesh_RenderFlags::MESH_RENDERFLAGS_LWOALPHA, damageText, Gods98::Mesh_Type::Norm);
				for (i = 0; i < DAMAGETEXT_MAXCHARS; i++) {
					Gods98::Mesh_AddGroup(damageText->mesh, 4, 2, 3, FACE_DATA);
				}
			}
			else {
				Gods98::Container_SetParent(damageText->cont, LegoObject_GetActivityContainer(liveObj));
				Gods98::Container_Hide(damageText->cont, false);
			}

			DamageText_SetNumber(damageText, displayNumber);
		}
	}
}

// <LegoRR.exe @0040a5c0>
LegoRR::DamageTextData* __cdecl LegoRR::DamageText_GetNextFree(void)
{
	for (uint32 i = 0; i < DAMAGETEXT_MAXSHOWN; i++) {
		DamageTextData* damageText = &damageTextGlobs.table[i];
		if (!(damageText->flags & DAMAGETEXT_FLAG_USED)) {
			damageText->flags |= DAMAGETEXT_FLAG_USED;
			return damageText;
		}
	}
	return nullptr;
}

// <LegoRR.exe @0040a5e0>

void __cdecl LegoRR::DamageText_SetNumber(DamageTextData* damageText, uint32 displayNumber)
{
	uint32 digitCount;
	uint32 tempNumber;
	uint32 i;
	uint32 digit;
	uint32 charCount;

	digitCount = 0;
	i = 0;
	do {
		if (displayNumber < 5) {
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 0.0f, 1.0f, 0.0f, Gods98::Mesh_Colour::Diffuse);
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 0.0f, 1.0f, 0.0f, Gods98::Mesh_Colour::Emissive);
		}
		else if (displayNumber < 10) {
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 1.0f, 1.0f, 0.0f, Gods98::Mesh_Colour::Diffuse);
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 1.0f, 1.0f, 0.0f, Gods98::Mesh_Colour::Emissive);
		}
		else {
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 1.0f, 0.25f, 0.0f, Gods98::Mesh_Colour::Diffuse);
			Gods98::Mesh_SetGroupColour(damageText->mesh, i, 1.0f, 0.25f, 0.0f, Gods98::Mesh_Colour::Emissive);
		}
		i++;
	} while (i < 4);

	tempNumber = 1;
	while (displayNumber >= tempNumber) {
		digitCount++;
		tempNumber *= 10;
	}

	i = 0;
	if (digitCount > 0) {
		do {
			digit = displayNumber % 10;
			Gods98::Mesh_SetGroupTexture(damageText->mesh, i, damageTextGlobs.fontTextDigitsTable[digit]);
			Gods98::Mesh_HideGroup(damageText->mesh, i, false);
			displayNumber = (displayNumber - digit) / 10;
			i++;
		} while (i < digitCount);
	}

	charCount = digitCount + 1;
	Gods98::Mesh_SetGroupTexture(damageText->mesh, i, damageTextGlobs.fontTextMinus);
	for (i = charCount; i < 4; i++) {
		Gods98::Mesh_HideGroup(damageText->mesh, i, true);
	}

	damageText->charCount = charCount;
}

// <LegoRR.exe @0040a740>

void __cdecl LegoRR::DamageText_MeshRenderCallback(Gods98::Mesh* mesh, void* pDamageText, Gods98::Viewport* view)
{
	DamageTextData* damageText = (DamageTextData*)pDamageText;
	Point2F TEXT_COORDS[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
	Gods98::Container* lightCont = noinline(Lego_GetCurrentViewLight)();
	real32 timerDelta = damageText->timer / 15.0f;
	real32 scale = 1.0f + (timerDelta * 2.0f);
	Gods98::Container* viewCont;
	// Function scope, declared before the view vectors: stock then stores each vertex and re-reads it
	// from memory in the loop (block-scoped, VC5 keeps vertex 0/1 on the FPU stack).
	Vector3F vertPoses[4];
	Vector3F offset;
	Vector3F dir, up, cross, wPos;
	real32 charScalar;
	real32 upScale, crossScale;
	uint32 i;

	Gods98::Container_SetOrientation(damageText->cont, nullptr, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	viewCont = Gods98::Viewport_GetCamera(view);
	Gods98::Container_GetOrientation(viewCont, nullptr, &dir, &up);
	Gods98::Container_GetPosition(lightCont, nullptr, &wPos);

	Gods98::Maths_Vector3DCrossProduct(&cross, &up, &dir);
	upScale = scale * 3.0f;
	crossScale = scale * 3.0f;
	{
		// Stock stores charScalar between cross.y and cross.z, with the half count computed
		// before the up scale: a named half and a component-wise cross scale give that order.
		real32 half = (real32)damageText->charCount * 0.5f;
		Gods98::Maths_Vector3DScale(&up, &up, upScale);
		cross.x *= crossScale;
		cross.y *= crossScale;
		charScalar = 1.0f - half;
		cross.z *= crossScale;
	}

	for (i = 0; i < damageText->charCount; i++) {
		Gods98::Maths_Vector3DScale(&offset, &cross, charScalar);
		Gods98::Maths_Vector3DSubtract(&vertPoses[0], &damageText->offsetPos, &offset);
		Gods98::Maths_Vector3DAdd(&vertPoses[1], &vertPoses[0], &cross);
		Gods98::Maths_Vector3DAdd(&vertPoses[2], &vertPoses[1], &up);
		Gods98::Maths_Vector3DAdd(&vertPoses[3], &vertPoses[0], &up);

		Gods98::Mesh_SetVertices_PointNormalAt(damageText->mesh, i, 0, 4, vertPoses, &wPos, (real32(*)[2])TEXT_COORDS);
		charScalar += 1.0f;
	}
}

// <LegoRR.exe @0040aa10>
void __cdecl LegoRR::DamageText_UpdateAll(real32 elapsedInterface)
{
	for (uint32 i = 0; i < DAMAGETEXT_MAXSHOWN; i++) {
		DamageTextData* damageText = &damageTextGlobs.table[i];
		if (damageText->flags & DAMAGETEXT_FLAG_USED) {
			DamageText_Update(damageText, elapsedInterface);
		}
	}
}

VC5_SYMPAD_Y(28, 416);
// <LegoRR.exe @0040aa40>
void __cdecl LegoRR::DamageText_Update(DamageTextData* damageText, real32 elapsedInterface)
{
	if (!(damageText->timer < 15.0f)) {
		damageText->flags &= ~DAMAGETEXT_FLAG_USED;
		Gods98::Container_Hide(damageText->cont, true);
	}
	else {
		Vector3F move;
		move.x = 0.0f;
		move.y = 0.0f;
		move.z = -1.0f;
		Gods98::Maths_Vector3DScale(&move, &move, elapsedInterface);
		Gods98::Maths_Vector3DAdd(&damageText->offsetPos, &move, &damageText->offsetPos);

		real32 alpha = 1.0f - damageText->timer / 15.0f;
		for (uint32 i = 0; i < damageText->charCount; i++) {
			Gods98::Mesh_SetGroupMaterialValues(damageText->mesh, i, alpha, Gods98::Mesh_Colour::Alpha);
		}

		damageText->timer += elapsedInterface;
	}
}

// <LegoRR.exe @0040aae0>
bool32 __cdecl LegoRR::DamageText_CanShow(LegoObject* liveObj)
{
	StatsFlags2 flags = StatsObject_GetStatsFlags2(liveObj);
	if (!(flags & STATS2_DONTSHOWDAMAGE) && liveObj->type != LegoObject_Dynamite && liveObj->type != LegoObject_OohScary) {
		return TRUE;
	}
	return FALSE;
}

#pragma endregion
