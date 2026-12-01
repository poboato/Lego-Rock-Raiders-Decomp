// Flocks.cpp : 
//

#include "Flocks.h"
#include "../Gods98/Maths.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(10, 0);

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00557850>
__declspec(selectany) Flocks_Globs flocksGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0040f6c0>
LegoRR::FlocksItem* __cdecl LegoRR::Flocks_LiveObject_Flocks_CreateSubdata(OPTIONAL const Vector3F* vector_1, OPTIONAL const Vector3F* vector_2, real32 turn, real32 speed, real32 tightness, real32 goalUpdate, Gods98::Container* cont)
{

	Vector3F zero;
	FlocksItem* subdata;

	zero.x = 0.0f;
	zero.y = 0.0f;
	zero.z = 0.0f;
	subdata = (FlocksItem*)Gods98::Mem_Alloc(sizeof(FlocksItem));
	if (subdata == NULL) return NULL;

	subdata->float_30 = 0.0f;
	subdata->rotationZ_2c = 0.0f;
	subdata->rotationX_28 = 0.0f;
	subdata->rotationY_24 = 0.0f;
	subdata->vector_18.y = 0.0f;
	subdata->vector_18.x = 0.0f;
	subdata->vector_18.z = 1.0f;
	if (vector_2 != NULL) {
		subdata->goalPos = *vector_2;
	}
	else {
		subdata->goalPos = zero;
	}
	if (vector_1 != NULL) {
		subdata->vector_c = *vector_1;
	}
	else {
		subdata->vector_c = zero;
	}
	// Stock stores float_34 before the parameter copies but assigns the registers as if it
	// came after them: the zero register stays live, so the parameters go through edx and cont through ecx.
	subdata->Turn2 = turn;
	subdata->Turn1 = turn;
	subdata->Speed2 = speed;
	subdata->Speed1 = speed;
	subdata->Tightness2 = tightness;
	subdata->Tightness1 = tightness;
	subdata->GoalUpdate2 = goalUpdate;
	subdata->GoalUpdate1 = goalUpdate;
	subdata->float_34 = 0.0f;
	subdata->cont = cont;
	return subdata;

}

// <LegoRR.exe @0040f7b0>
/// Shared free wrapper that ignores null (also used by the front-end menu item frees).
void __cdecl LegoRR::freeNonNull(void* ptr)
{
	if (ptr != nullptr) {
		Gods98::Mem_Free(ptr);
	}
}

// <LegoRR.exe @0040f7d0>
LegoRR::Flocks* __cdecl LegoRR::Flocks_LiveObject_Flocks_CreateData(OPTIONAL const Vector3F* vector_1, OPTIONAL const Vector3F* vector_2, real32 turn, real32 speed, real32 tightness, Gods98::Container* cont)
{
	Flocks* flocks = (Flocks*)Gods98::Mem_Alloc(sizeof(Flocks));
	if (flocks == NULL) return NULL;

	flocks->flocksSubdata1 = Flocks_LiveObject_Flocks_CreateSubdata(vector_1, vector_2, turn, speed, tightness, 0.0f, cont);
	if (vector_1 != NULL) flocks->hasVector1 = true;
	else flocks->hasVector1 = false;
	if (vector_2 != NULL) flocks->hasVector2 = true;
	else flocks->hasVector2 = false;
	flocks->flocksSubdata2 = NULL;
	flocks->numSubdata = 0;
	return flocks;
}

// <LegoRR.exe @0040f850>
void __cdecl LegoRR::Flocks_FreeData(Flocks* flocksData)
{
	FlocksItem* item;
	while ((item = Flocks_Free_SubdataRecurse(flocksData)) != NULL)
		freeNonNull(item);
	freeNonNull(flocksData->flocksSubdata1);
	Gods98::Mem_Free(flocksData);
}

// The 1.0 MathChangeRotationX compares against sits after MathChangeRotationsYZ's statics in the disc's .data:
// a global defined after that function, not a static of this one.
namespace LegoRR { extern real32 s_flocksOne; }

// <LegoRR.exe @0040f890>
void __cdecl LegoRR::Flocks_Subdata_MathChangeRotationX(FlocksItem* flockSubdata, const Vector3F* vector)
{
	static real32 maxRot = 0.8f;
	static real32 damp = 0.95f;
	real32 newRotX;

	if (vector->y > s_flocksOne) {
		newRotX = flockSubdata->Turn1 + flockSubdata->rotationX_28;
		flockSubdata->rotationX_28 = newRotX;
		if (newRotX > maxRot) {
			flockSubdata->rotationX_28 = maxRot;
			return;
		}
	}
	else if (vector->y < -s_flocksOne) {
		newRotX = flockSubdata->rotationX_28 - flockSubdata->Turn1;
		flockSubdata->rotationX_28 = newRotX;
		if (newRotX < -maxRot) {
			flockSubdata->rotationX_28 = -maxRot;
			return;
		}
	}
	else {
		flockSubdata->rotationX_28 = damp * flockSubdata->rotationX_28;
	}
}

// <LegoRR.exe: address not established>

VC5_SYMPAD_Y(10, 177); // symbol counter: lower pads swap the dot product's vector_18.y/z loads
// Stock form (0x0040f920): inline Gods98 normalize/dot/cross helpers, 9.0 and 10.0 read from
// function statics (.data 0x4a1ef0/0x4a1ef4, next to RotationX's), and turn staged from the dot product.
void __cdecl LegoRR::Flocks_Subdata_MathChangeRotationsYZ(FlocksItem* subdata, IN OUT Vector3F* vector)
{
	static real32 nine = 9.0f;
	static real32 ten = 10.0f;
	Vector3F crossProd;
	real32 turn;

	vector->y = 0.0f;
	subdata->vector_18.y = 0.0f;
	Gods98::Maths_Vector3DNormalize(&subdata->vector_18);
	Gods98::Maths_Vector3DNormalize(vector);
	turn = Gods98::Maths_Vector3DDotProduct(&subdata->vector_18, vector);
	Gods98::Maths_Vector3DCrossProduct(&crossProd, vector, &subdata->vector_18);
	*vector = crossProd;
	turn = (1.0f - turn) * subdata->Turn1 * ten * 0.5f;
	if (vector->y > 0.01) // vanilla compares against a double
		subdata->float_30 = (nine * subdata->float_30 + turn) * 0.1f;
	else if (vector->y < 0.01)
		subdata->float_30 = (nine * subdata->float_30 - turn) * 0.1f;
	subdata->rotationY_24 += subdata->float_30;
	subdata->rotationZ_2c = -(nine * subdata->float_30);
}

// <LegoRR.exe @004a1ef8>
namespace LegoRR { real32 s_flocksOne = 1.0f; }

// <LegoRR.exe @0040fb00>
void __cdecl LegoRR::Flocks_Subdata_Matrix_MultRotXYZ(FlocksItem* subdata)
{
	Matrix4F matRotY, matRotZ, matRotX, matMultiply;
	Gods98::Matrix_RotX(&matRotX, subdata->rotationX_28);
	Gods98::Matrix_RotY(&matRotY, subdata->rotationY_24);
	Gods98::Matrix_RotZ(&matRotZ, subdata->rotationZ_2c);
	Gods98::Matrix_Mult(&matMultiply, &matRotY, &matRotX);
	Gods98::Matrix_Mult(&subdata->matrix, &matMultiply, &matRotZ);
}

// <LegoRR.exe @0040fb90>

void __cdecl LegoRR::Flocks_Callback_SubdataMoveAndTurn(Flocks* unused_flocksData, FlocksItem* subdata, void* data)
{
	Vector3F direction;
	real32 elapsed = *(real32*)data;
	Vector3F move;
	Matrix4F matrix, translate;

	Gods98::Maths_Vector3DSubtract(&direction, &subdata->goalPos, &subdata->vector_c);
	if (Gods98::Maths_Vector3DModulus(&direction) < 0.00001f)
		Gods98::Maths_Vector3DRandom(&direction);
	Flocks_Subdata_MathChangeRotationX(subdata, &direction);
	Flocks_Subdata_MathChangeRotationsYZ(subdata, &direction);
	Flocks_Subdata_Matrix_MultRotXYZ(subdata);
	subdata->vector_18.x = subdata->matrix.m[2][0];
	subdata->vector_18.y = subdata->matrix.m[2][1];
	subdata->vector_18.z = subdata->matrix.m[2][2];
	const real32 distance = subdata->Speed1 * elapsed;
	Gods98::Maths_Vector3DScale(&move, &subdata->vector_18, distance);
	Gods98::Maths_Vector3DAdd(&subdata->vector_c, &subdata->vector_c, &move);
	Gods98::Matrix_Translate(&translate, &subdata->vector_c);
	Gods98::Matrix_Copy(&matrix, &subdata->matrix);
	Gods98::Matrix_Mult(&subdata->matrix, &translate, &matrix);
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Flocks_MathX_Vector3DRandomMultiply(OUT Vector3F* vector, real32 x, real32 y, real32 z)
{
	if (vector != NULL) {
		Gods98::Maths_Vector3DRandom(vector);
		vector->x *= x;
		vector->y *= y;
		vector->z *= z;
	}
}

// <LegoRR.exe @0040fd00>
void __cdecl LegoRR::Flocks_Callback_SubdataMoveTightness(Flocks* flocksData, FlocksItem* subData, real32* pElapsed)
{
	real32 elapsed = *pElapsed;
	real32 interval = subData->float_34;
	sint32 oldUpdateCount = (sint32)(subData->float_34 / subData->GoalUpdate1);
	if (elapsed == 0.0f)
		elapsed = 0.001f;
	real32 step = 1.0f / elapsed;
	interval += step;
	sint32 newUpdateCount = (sint32)(interval / subData->GoalUpdate1);
	if (newUpdateCount - oldUpdateCount > 0) {
		real32 tightness = subData->Tightness1;
		Vector3F direction;
		Flocks_MathX_Vector3DRandomMultiply(&direction, tightness, tightness, tightness);
		Gods98::Maths_Vector3DAdd(&subData->goalPos, &flocksData->flocksSubdata1->vector_c, &direction);
	}
	subData->float_34 = interval;
}

// <LegoRR.exe @0040fdb0>
void __cdecl LegoRR::Flocks_SetVector2(Flocks* flocksData, const Vector3F* vector2)
{
	flocksData->flocksSubdata1->goalPos = *vector2;
	flocksData->hasVector2 = TRUE;
}

// <LegoRR.exe @0040fde0>
void __cdecl LegoRR::Flocks_Subdata_MoveAndTurn(FlocksItem* subdata, real32 elapsed)
{
	Flocks_Callback_SubdataMoveAndTurn(NULL, subdata, &elapsed);
}

// <LegoRR.exe @0040fe00>
void __cdecl LegoRR::Flocks_Subdata_UpdateMove(Flocks* flocksData, real32 elapsed)
{
	Flocks_Subdata_MoveAndTurn(flocksData->flocksSubdata1, elapsed);
	Flocks_CallbackForAllSubdata(flocksData, Flocks_Callback_SubdataMoveAndTurn, &elapsed);
	Flocks_CallbackForAllSubdata(flocksData, (FlocksCallback)Flocks_Callback_SubdataMoveTightness, &elapsed);
}

// <LegoRR.exe @0040fe40>
void __cdecl LegoRR::Flocks_LiveObject_Flocks_AddSubdata(Flocks* flockData, FlocksItem* subdata)
{
	if (flockData != NULL && subdata != NULL) {
		subdata->subdataNext = flockData->flocksSubdata2;
		flockData->flocksSubdata2 = subdata;
		flockData->numSubdata++;
	}
}

// <LegoRR.exe @0040fe60>
LegoRR::FlocksItem* __cdecl LegoRR::Flocks_Free_SubdataRecurse(Flocks* flocksData)
{
	if (flocksData != NULL && flocksData->numSubdata != 0) {
		FlocksItem* item = flocksData->flocksSubdata2;
		flocksData->flocksSubdata2 = item->subdataNext;
		flocksData->numSubdata--;
		return item;
	}
	return NULL;
}

// <LegoRR.exe @0040fe90>
void __cdecl LegoRR::Flocks_CallbackForAllSubdata(Flocks* flockData, FlocksCallback callback, void* data)
{
	for (FlocksItem* item = flockData->flocksSubdata2; item != NULL; item = item->subdataNext)
		callback(flockData, item, data);
}

// <LegoRR.exe @0040fec0>
real32 __cdecl LegoRR::Flocks_MathX_RandRangeOne(void)
{
	return Gods98::Maths_RandRange(0.0f, 1.0f);
}

// <LegoRR.exe @0040fed0>
void __cdecl LegoRR::Flocks_Callback_RandomiseSubdata(Flocks* flocksData, FlocksItem* subdata, void* data)
{

	// Stock form: the random value is drawn before the reciprocal, and each field multiplies
	// (reciprocal * random) by its base value inside parentheses, then adds the base value again.
	const real32 randomness = *(real32*)data;
	const real32 r = Flocks_MathX_RandRangeOne() * 2.0f - 1.0f;
	const real32 inv = 1.0f / randomness;
	subdata->Turn1 = (inv * r * subdata->Turn2) + subdata->Turn2;
	subdata->Tightness1 = (inv * r * subdata->Tightness2) + subdata->Tightness2;
	subdata->GoalUpdate1 = (inv * r * subdata->GoalUpdate2) + subdata->GoalUpdate2;

}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Flocks_RandomiseAll(Flocks* flocksData, real32 randomness)
{
	Flocks_CallbackForAllSubdata(flocksData, Flocks_Callback_RandomiseSubdata, &randomness);
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Flocks_SetParameters1(Flocks* flocksData, real32 turn, real32 speed, real32 tightness)
{
	flocksData->flocksSubdata1->Turn1 = turn;
	flocksData->flocksSubdata1->Speed1 = speed;
	flocksData->flocksSubdata1->Tightness1 = tightness;
}

// <LegoRR.exe @0040ff90>
void __cdecl LegoRR::Flocks_Callback_SetSubdataParametersFromGlobals(Flocks* flocksData, FlocksItem* subdata, void* data)
{
	subdata->Turn2 = flocksGlobs.Turn;
	subdata->Turn1 = flocksGlobs.Turn;
	subdata->Speed2 = flocksGlobs.Speed;
	subdata->Speed1 = flocksGlobs.Speed;
	subdata->Tightness2 = flocksGlobs.Tightness;
	subdata->Tightness1 = flocksGlobs.Tightness;
	subdata->GoalUpdate2 = flocksGlobs.GoalUpdate;
	subdata->GoalUpdate1 = flocksGlobs.GoalUpdate;
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Flocks_SetGlobal_AndAllSubdataParameters(Flocks* flockData, real32 turn, real32 speed, real32 tightness, real32 goalUpdate)
{
	real32* pGlobs = (real32*)&flocksGlobs;
	pGlobs[0] = turn;
	pGlobs[1] = speed;
	pGlobs[2] = tightness;
	pGlobs[3] = goalUpdate;
	Flocks_CallbackForAllSubdata(flockData, Flocks_Callback_SetSubdataParametersFromGlobals, NULL);
}

// <LegoRR.exe @00410020>
void __cdecl LegoRR::Flocks_SetVector1(Flocks* flocksData, const Vector3F* vector1)
{
	if (flocksData != NULL && vector1 != NULL) {
		flocksData->hasVector1 = TRUE;
		flocksData->flocksSubdata1->vector_c = *vector1;
	}
}

// <LegoRR.exe @00410050>
void __cdecl LegoRR::Flocks_Callback_SetSubdataVectorC(Flocks* flocksData, FlocksItem* subdata, void* vector)
{
	subdata->vector_c = *(Vector3F*)vector;
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::Flocks_SetAllSubdataVectorC(Flocks* flocksData, const Vector3F* vector)
{
	Flocks_CallbackForAllSubdata(flocksData, Flocks_Callback_SetSubdataVectorC, (void*)vector);
}

// <LegoRR.exe @00410090>
void __cdecl LegoRR::Flocks_Callback_SetSubdataVector0(Flocks* flocksData, FlocksItem* subdata, void* vector)
{
	subdata->goalPos = *(Vector3F*)vector;
}

// <LegoRR.exe @004100b0>
void __cdecl LegoRR::Flocks_SetAllSubdataVector0(Flocks* flocksData, const Vector3F* vector)
{
	Flocks_CallbackForAllSubdata(flocksData, Flocks_Callback_SetSubdataVector0, (void*)vector);
}

VC5_SYMPAD_Y(1, 471);

// <LegoRR.exe @004100d0>
void __cdecl LegoRR::Flocks_Callback_SubdataMoveTowardGoal(Flocks* flocksData, FlocksItem* subdata, real32* pElapsed)
{

	// Stock shape: the move distance is a common subexpression (loaded once in the else
	// branch), and the scaled step goes through a second name for delta's storage (an
	// inlined RayEndPoint-style temporary sharing delta's slot). The union gives VC5 one
	// stack variable for both, so delta ranks below currentPosition as in stock.
	const real32 elapsed = *pElapsed;
	Vector3F currentPosition = subdata->vector_c;
	Vector3F oldPosition = subdata->goalPos;
	union { Vector3F delta; Vector3F tmp; };
	Flocks_Callback_SubdataMoveAndTurn(flocksData, subdata, pElapsed);
	Gods98::Maths_Vector3DSubtract(&delta, &oldPosition, &currentPosition);
	const real32 distance = Gods98::Maths_Vector3DModulus(&delta);
	if (distance < subdata->Speed1 * elapsed) {
		subdata->vector_c = subdata->goalPos;
	}
	else {
		Gods98::Maths_Vector3DScale(&delta, &delta, 1.0f / distance);
		Gods98::Maths_Vector3DScale(&tmp, &delta, subdata->Speed1 * elapsed);
		Gods98::Maths_Vector3DAdd(&subdata->vector_c, &currentPosition, &tmp);
	}
	subdata->goalPos = oldPosition;
	subdata->matrix.m[3][0] = subdata->vector_c.x;
	subdata->matrix.m[3][1] = subdata->vector_c.y;
	subdata->matrix.m[3][2] = subdata->vector_c.z;

}

// <LegoRR.exe @00410230>
void __cdecl LegoRR::Flocks_Callback_CompareVecs_0_c(Flocks* flocksData, FlocksItem* subdata, void* data)
{
	if (subdata->vector_c.x == subdata->goalPos.x &&
		subdata->vector_c.y == subdata->goalPos.y &&
		subdata->vector_c.z == subdata->goalPos.z) {
		Gods98::Container_Hide(subdata->cont, TRUE);
		return;
	}
	*(bool32*)data = FALSE;
}

// <LegoRR.exe: no separate copy>
bool32 __cdecl LegoRR::Flocks_CompareAllVecs_0_c(Flocks* flocksData)
{
	bool32 result = TRUE;
	Flocks_CallbackForAllSubdata(flocksData, Flocks_Callback_CompareVecs_0_c, &result);
	return result;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004a1efc>
__declspec(selectany) unsigned char unused_004a1efc[4] = { 0x00, 0x00, 0x00, 0x00 };
}
