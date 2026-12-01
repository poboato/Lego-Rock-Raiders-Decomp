// RadarMap.cpp : 
//

#include "../Gods98/Maths.h"
#include "../Gods98/DirectDraw.h"
#include "../Gods98/Draw.h"
#include "../Gods98/Main.h"

#include "Interface.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Map3D.h"
#include "Lego.h"

#include "RadarMap.h"

// VC5 (stock match): Memory.h is included last. The include order changes how VC5 orders
// RadarMap_Draw's variables, and with Memory.h earlier the reloads at its inner-loop exit
// come out as esi, edi, ebp, ebx instead of the stock esi, ebp, edi, ebx.
#include "../Gods98/Memory.h"

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum_scoped(Radar_Colour) : uint32
{
	Reinforcement    = 0, // Border drawn around block.
	Cavern           = 1,
	Water            = 2,
	Lava             = 3,
	Soil_Hidden      = 4,
	Loose_Hidden     = 5,
	Medium_Hidden    = 6,
	Hard_Hidden      = 7,
	Immovable_Hidden = 8,
	Soil             = 9,
	Loose            = 10,
	Medium           = 11,
	Hard             = 12,
	Immovable        = 13,
	FriendlyUnit     = 14,
	EnemyUnit        = 15,
	Resource         = 16,
	Soil_Vertex      = 17,
	Loose_Vertex     = 18,
	Medium_Vertex    = 19,
	Hard_Vertex      = 20,
	Immovable_Vertex = 21,
	PoweredPath      = 22,
	UnpoweredPath    = 23,
	OreSeam          = 24,
	CrystalSeam      = 25,
	RechargeSeam     = 26,

	Lake             = 27,
	Foundation       = 28,
	Cavern_Hidden    = 29,

	// Shared:
	Water_Hidden        = Water,
	Lava_Hidden         = Lava,
	Lake_Hidden         = Lake,
	OreSeam_Hidden      = OreSeam,
	CrystalSeam_Hidden  = CrystalSeam,
	RechargeSeam_Hidden = RechargeSeam,

	// Alteration: Add options for colouring these block types.
	//Rubble              = Cavern,
	//Erosion             = Cavern,
};
enum_scoped_end_at(Radar_Colour, 0x4, 75);

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

// Colour to assign to exposed walls that aren't handled.
static constexpr const ColourRGBF RADARMAP_UNHANDLED_WALLCOLOUR = { 1.0f, 1.0f, 1.0f };

// Colour to assign to hidden walls that aren't handled.
static constexpr const ColourRGBF RADARMAP_UNHANDLED_HIDDENCOLOUR = { 1.0f, 1.0f, 1.0f };

#define RADARMAP_MAXDRAWRECTS		1500

#define RADARMAP_USERENDERTARGET	true

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004a8f28>
RadarMap_Globs radarmapGlobs = {
	{	// colourTable (RGB 0-255, scaled to 0-1 by RadarMap_Initialise)
		{ 255.0f, 204.0f, 0.0f },
		{ 45.0f, 0.0f, 75.0f },
		{ 41.0f, 96.0f, 255.0f },
		{ 255.0f, 90.0f, 0.0f },
		{ 164.0f, 227.0f, 149.0f },
		{ 97.0f, 203.0f, 86.0f },
		{ 0.0f, 175.0f, 12.0f },
		{ 0.0f, 93.0f, 0.0f },
		{ 0.0f, 47.0f, 0.0f },
		{ 199.0f, 123.0f, 255.0f },
		{ 174.0f, 89.0f, 233.0f },
		{ 144.0f, 60.0f, 200.0f },
		{ 115.0f, 30.0f, 168.0f },
		{ 86.0f, 2.0f, 136.0f },
		{ 255.0f, 204.0f, 0.0f },
		{ 255.0f, 0.0f, 0.0f },
		{ 0.0f, 255.0f, 0.0f },
		{ 255.0f, 123.0f, 251.0f },
		{ 233.0f, 89.0f, 226.0f },
		{ 200.0f, 60.0f, 192.0f },
		{ 168.0f, 30.0f, 158.0f },
		{ 136.0f, 2.0f, 125.0f },
		{ 255.0f, 255.0f, 0.0f },
		{ 157.0f, 155.0f, 0.0f },
		{ 155.0f, 65.0f, 14.0f },
		{ 180.0f, 255.0f, 0.0f },
		{ 255.0f, 255.0f, 0.0f },
		{ 0.0f, 47.0f, 181.0f },
		{ 191.0f, 191.0f, 191.0f },
		{ 108.0f, 0.0f, 0.0f }
	}
};
}

// Allocated size of drawRects array.
static uint32 _radarMapCurrMaxDrawRects = 0;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::RadarMap_SetZoom(RadarMap* radarMap, real32 zoom)
{
	radarMap->zoom = zoom;
}

// <LegoRR.exe @0045d8b0>

void __cdecl LegoRR::RadarMap_Initialise(void)
{
	uint32 i, j;

	for (i = 0; i < RADARMAP_MAXTABLECOLOURS; i++) {
		for (j = 0; j < 3; j++) {
			((real32*)&radarmapGlobs.colourTable[i])[j] /= 255.0f;
		}
	}

	for (i = 0; i < RADARMAP_MAXARROWPOINTS; i++) {
		radarmapGlobs.arrowPointsTo[i].w = 1.0f;
		radarmapGlobs.arrowPointsFrom[i].w = 1.0f;
	}

	radarmapGlobs.arrowPointsFrom[0].x = 320.0f;
	radarmapGlobs.arrowPointsFrom[0].y =  40.0f;
	radarmapGlobs.arrowPointsTo[0].x   = 420.0f;
	radarmapGlobs.arrowPointsTo[0].y   = 180.0f;
	radarmapGlobs.arrowPointsFrom[1].x = 420.0f;
	radarmapGlobs.arrowPointsFrom[1].y = 180.0f;
	radarmapGlobs.arrowPointsTo[1].x   = 360.0f;
	radarmapGlobs.arrowPointsTo[1].y   = 180.0f;
	radarmapGlobs.arrowPointsFrom[2].x = 360.0f;
	radarmapGlobs.arrowPointsFrom[2].y = 180.0f;
	radarmapGlobs.arrowPointsTo[2].x   = 360.0f;
	radarmapGlobs.arrowPointsTo[2].y   = 400.0f;
	radarmapGlobs.arrowPointsFrom[3].x = 360.0f;
	radarmapGlobs.arrowPointsFrom[3].y = 400.0f;
	radarmapGlobs.arrowPointsTo[3].x   = 280.0f;
	radarmapGlobs.arrowPointsTo[3].y   = 400.0f;
	radarmapGlobs.arrowPointsFrom[4].x = 280.0f;
	radarmapGlobs.arrowPointsFrom[4].y = 400.0f;
	radarmapGlobs.arrowPointsTo[4].x   = 280.0f;
	radarmapGlobs.arrowPointsTo[4].y   = 180.0f;
	radarmapGlobs.arrowPointsFrom[5].x = 280.0f;
	radarmapGlobs.arrowPointsFrom[5].y = 180.0f;
	radarmapGlobs.arrowPointsTo[5].x   = 220.0f;
	radarmapGlobs.arrowPointsTo[5].y   = 180.0f;
	radarmapGlobs.arrowPointsFrom[6].x = 220.0f;
	radarmapGlobs.arrowPointsFrom[6].y = 180.0f;
	radarmapGlobs.arrowPointsTo[6].x   = 320.0f;
	radarmapGlobs.arrowPointsTo[6].y   =  40.0f;
	radarmapGlobs.arrowPointCount = 7;

	for (i = 0; i < radarmapGlobs.arrowPointCount; i++) {
		for (j = 0; j < 2; j++) {
			real32 scale = (real32)Gods98::noinline(appWidth)() / 640.0f;
			(&radarmapGlobs.arrowPointsFrom)[j][i].x *= scale;
			scale = (real32)Gods98::noinline(appHeight)() / 480.0f;
			(&radarmapGlobs.arrowPointsFrom)[j][i].y *= scale;
		}
	}

	radarmapGlobs.highlightBlockPos.y = -1;
	radarmapGlobs.highlightBlockPos.x = -1;
}

// <LegoRR.exe @0045da90>
LegoRR::RadarMap* __cdecl LegoRR::RadarMap_Create(Map3D* map, const Area2F* screenRect, real32 zoom)
{

	RadarMap* radarMap = (RadarMap*)Gods98::Mem_Alloc(0x3c);

	if (radarMap != nullptr) {

		radarMap->screenRect = *screenRect;
		radarMap->zoom = zoom;
		radarMap->blockSize = Map3D_BlockSize(map);
		radarMap->map = map;
		return radarMap;
	}
	return nullptr;
}

// <LegoRR.exe @0045daf0>
void __cdecl LegoRR::RadarMap_Free(RadarMap* radarMap)
{

	Gods98::Mem_Free(radarMap);
}

// <LegoRR.exe @0045db00>

void __cdecl LegoRR::RadarMap_DrawSurveyDotCircle(RadarMap* radarMap, const Point2F* center, real32 radius, real32 brightness)
{
	Area2F rect;
	Area2F oldClipWindow;

	rect.height = 0.0f;
	rect.x = center->x;
	rect.y = center->y;
	rect.width = radius;
	Gods98::Draw_GetClipWindow(&oldClipWindow);
	Gods98::Draw_SetClipWindow(&radarMap->screenRect);
	RadarMap_TransformRect(radarMap, &rect);

	real32 g = brightness * 0.7f - (-0.3f);
	Gods98::Draw_DotCircle(&rect.point, static_cast<uint32>(rect.width), static_cast<uint32>(rect.width) * 2,
						   g * 0.7f, g * 0.9f, g, Gods98::DrawEffect::None);

	Gods98::Draw_SetClipWindow(&oldClipWindow);
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @0045dbc0>

void __cdecl LegoRR::RadarMap_Draw(RadarMap* radarMap, const Point2F* centerPos)
{
	Gods98::Draw_Rect rectList[1500];
	Point2F reinforceListFrom[200];
	Point2F reinforceListTo[200];
	Area2F oldClipWindow;
	Vector3F vec;
	Point2I blockStart, blockEnd;
	uint32 blockCount, reinforceLineCount;
	sint32 bx, by;

	radarMap->centerPos = *centerPos;
	blockCount = 0;
	reinforceLineCount = 0;
	blockStart.y = 0;
	blockStart.x = 0;

	vec.x = ((radarMap->screenRect.width  * 0.5f) / radarMap->zoom) * radarMap->blockSize;
	vec.y = ((radarMap->screenRect.height * 0.5f) / radarMap->zoom) * radarMap->blockSize;
	Map3D_WorldToBlockPos_Clamped(radarMap->map, centerPos->x - vec.x, vec.y + centerPos->y, &blockStart.x, &blockStart.y);
	Map3D_WorldToBlockPos_Clamped(radarMap->map, centerPos->x + vec.x, centerPos->y - vec.y, &blockEnd.x, &blockEnd.y);

	Gods98::Draw_GetClipWindow(&oldClipWindow);
	Gods98::Draw_SetClipWindow(&radarMap->screenRect);

	for (by = blockStart.y; by <= blockEnd.y; by++) {
		for (bx = blockStart.x; bx <= blockEnd.x; bx++) {
			Gods98::Draw_Rect* drawRect = &rectList[blockCount];
			if (RadarMap_GetBlockColour(drawRect, bx, by)) {

				if (Interface_GetFlashingState() &&
					bx == radarmapGlobs.highlightBlockPos.x && by == radarmapGlobs.highlightBlockPos.y)
				{
					drawRect->colour.r = 1.0f;
					drawRect->colour.g = 0.0f;
					drawRect->colour.b = 0.0f;
				}

				drawRect->rect.x = ((real32)bx * radarMap->blockSize) + radarMap->map->worldDimensions_fnegx.width;
				{
					// A named negated product keeps VC5 from folding the add into fsubr (stock: fmul, fchs, fadd).
					real32 yOffset = -((real32)by * radarMap->blockSize);
					drawRect->rect.y = yOffset + radarMap->map->worldDimensions_fnegx.height;
				}
				drawRect->rect.width = drawRect->rect.height = radarMap->blockSize;
				RadarMap_TransformRect(radarMap, &drawRect->rect);

				drawRect->rect.width  -= 1.0f;
				// Indexed access: stock finishes the width store before loading the height.
				rectList[blockCount].rect.height -= 1.0f;

				if (Level_Block_IsReinforced(bx, by) && reinforceLineCount < 200) {
					real32 x2, y2;
					reinforceListFrom[reinforceLineCount].x = drawRect->rect.x;
					reinforceListFrom[reinforceLineCount].y = drawRect->rect.y;
					x2 = drawRect->rect.x + (drawRect->rect.width - 1.0f);
					reinforceListTo[reinforceLineCount].x = x2;
					reinforceListTo[reinforceLineCount].y = drawRect->rect.y;
					reinforceLineCount++;

					reinforceListFrom[reinforceLineCount].x = x2;
					reinforceListFrom[reinforceLineCount].y = drawRect->rect.y;
					reinforceListTo[reinforceLineCount].x = x2;
					y2 = drawRect->rect.y + (drawRect->rect.height - 1.0f);
					reinforceListTo[reinforceLineCount].y = y2;
					reinforceLineCount++;

					reinforceListFrom[reinforceLineCount].x = x2;
					reinforceListFrom[reinforceLineCount].y = y2;
					reinforceListTo[reinforceLineCount].x = drawRect->rect.x;
					reinforceListTo[reinforceLineCount].y = y2;
					reinforceLineCount++;

					reinforceListFrom[reinforceLineCount].x = drawRect->rect.x;
					reinforceListFrom[reinforceLineCount].y = y2;
					reinforceListTo[reinforceLineCount].x = drawRect->rect.x;
					reinforceListTo[reinforceLineCount].y = drawRect->rect.y;
					reinforceLineCount++;
				}

				blockCount++;
			}
		}
	}

	((void (__cdecl*)(const Area2F*, uint32))Gods98::DirectDraw_Clear)(&radarMap->screenRect, 0);
	Gods98::Draw_RectList2Ex(rectList, blockCount, Gods98::DrawEffect::None);

	Gods98::Draw_LineListEx(reinforceListFrom, reinforceListTo, reinforceLineCount,
							radarmapGlobs.colourTable[0].r, radarmapGlobs.colourTable[0].g, radarmapGlobs.colourTable[0].b,
							Gods98::DrawEffect::None);

	radarMap->worldRect.left   = centerPos->x - vec.x;
	radarMap->worldRect.top    = centerPos->y - vec.y;
	radarMap->worldRect.right  = centerPos->x + vec.x;
	radarMap->worldRect.bottom = vec.y + centerPos->y;

	radarMap->drawRectList = rectList;
	radarMap->drawRectCount = 0;
	LegoObject_RunThroughListsSkipUpgradeParts(RadarMap_Callback_AddObjectDrawRect, radarMap);
	Gods98::Draw_RectList2Ex(radarMap->drawRectList, radarMap->drawRectCount, Gods98::DrawEffect::None);

	if (legoGlobs.viewMode == ViewMode_Top) {
		Vector4F transform4d[8] = {
			{ 0.0f, 0.0f, 0.0f, 1.0f },
			{ (real32)Gods98::noinline(appWidth)(), 0.0f, 0.0f, 1.0f },
			{ (real32)Gods98::noinline(appWidth)(), (real32)Gods98::noinline(appHeight)(), 0.0f, 1.0f },
			{ 0.0f, (real32)Gods98::noinline(appHeight)(), 0.0f, 1.0f },
			{ 0.0f, 0.0f, 1.0f, 1.0f },
			{ (real32)Gods98::noinline(appWidth)(), 0.0f, 1.0f, 1.0f },
			{ (real32)Gods98::noinline(appWidth)(), (real32)Gods98::noinline(appHeight)(), 1.0f, 1.0f },
			{ 0.0f, (real32)Gods98::noinline(appHeight)(), 1.0f, 1.0f },
		};
		Vector3F transform3d[8];
		Vector3F transform3dFromTo[2][2][20];
		Point2F arrowList[2][20];
		Point2F boxList[5];
		Vector3F plane[2], endPoint; // [0] point on the plane, [1] plane normal (one object: stock frame order)
		Area2F endPointRect;
		uint32 i, j;

		plane[0].x = 0.0f;
		plane[0].y = 0.0f;
		plane[0].z = noinline(Lego_GetMap)()->peakZ * 0.5f;
		plane[1].x = 0.0f;
		plane[1].y = 0.0f;
		plane[1].z = -1.0f;

		for (i = 0; i < 8; i++) {
			Gods98::Viewport_InverseTransform(legoGlobs.viewMain, &transform3d[i], &transform4d[i]);
		}

		for (i = 0; i < 2; i++) {
			for (j = 0; j < radarmapGlobs.arrowPointCount; j++) {
				if (i == 0) {
					radarmapGlobs.arrowPointsTo[j].z = 0.0f;
					radarmapGlobs.arrowPointsFrom[j].z = 0.0f;
				}
				else {
					radarmapGlobs.arrowPointsTo[j].z = 1.0f;
					radarmapGlobs.arrowPointsFrom[j].z = 1.0f;
				}
				Gods98::Viewport_InverseTransform(legoGlobs.viewMain, &transform3dFromTo[i][0][j], &radarmapGlobs.arrowPointsFrom[j]);
				Gods98::Viewport_InverseTransform(legoGlobs.viewMain, &transform3dFromTo[i][1][j], &radarmapGlobs.arrowPointsTo[j]);
			}
		}

		for (i = 0; i < 2; i++) {
			for (j = 0; j < radarmapGlobs.arrowPointCount; j++) {
				Gods98::Maths_Vector3DSubtract(&vec, &transform3dFromTo[1][i][j], &transform3dFromTo[0][i][j]);
				Gods98::Maths_RayPlaneIntersection(&endPoint, &transform3dFromTo[0][i][j], &vec, &plane[0], &plane[1]);
				endPointRect.x = endPoint.x;
				endPointRect.y = endPoint.y;
				RadarMap_TransformRect(radarMap, &endPointRect);
				arrowList[i][j].x = endPointRect.x;
				arrowList[i][j].y = endPointRect.y;
			}
		}

		Gods98::Draw_LineListEx(arrowList[0], arrowList[1], radarmapGlobs.arrowPointCount, 1.0f, 1.0f, 1.0f, Gods98::DrawEffect::HalfTrans);

		for (i = 0; i < 4; i++) {
			Gods98::Maths_Vector3DSubtract(&vec, &transform3d[i + 4], &transform3d[i]);
			Gods98::Maths_RayPlaneIntersection(&endPoint, &transform3d[i], &vec, &plane[0], &plane[1]);
			endPointRect.x = endPoint.x;
			endPointRect.y = endPoint.y;
			RadarMap_TransformRect(radarMap, &endPointRect);
			boxList[i].x = endPointRect.x;
			boxList[i].y = endPointRect.y;
		}
		boxList[4] = boxList[0];
		Gods98::Draw_LineListEx(boxList, &boxList[1], 4, 0.7f, 0.7f, 0.7f, Gods98::DrawEffect::HalfTrans);
	}

	Gods98::Draw_SetClipWindow(&oldClipWindow);
}

// <LegoRR.exe @0045e400>
bool32 __cdecl LegoRR::RadarMap_CanShowObject(LegoObject* liveObj)
{
	LegoObject_Type objType = liveObj->type;
	if (objType != LegoObject_ElectricFenceStud && objType != LegoObject_Boulder &&
		objType != LegoObject_Dynamite && objType != LegoObject_OohScary &&
		objType != LegoObject_Pusher && objType != LegoObject_Freezer &&
		objType != LegoObject_LaserShot && objType != LegoObject_Barrier &&
		objType != LegoObject_IceCube && objType != LegoObject_Building &&
		objType != LegoObject_SpiderWeb)
	{
		StatsFlags2 sflags2 = StatsObject_GetStatsFlags2(liveObj);
		return !(sflags2 & STATS2_DONTSHOWONRADAR);
	}
	return false;
}

// DATA: RadarMap* radarMap
// <LegoRR.exe @0045e460>
bool32 __cdecl LegoRR::RadarMap_Callback_AddObjectDrawRect(LegoObject* liveObj, void* pRadarMap)
{

	// Stock body: no drawRect bounds check or 1px minimum; the outer parentheses on the
	// half-size offsets are needed for VC5 to schedule the x87 code like the original.
	RadarMap* radarMap = static_cast<RadarMap*>(pRadarMap);
	Point2F wPos;
	real32 size;

	if (!RadarMap_CanShowObject(liveObj)) return false;

	LegoObject_GetPosition(liveObj, &wPos.x, &wPos.y);
	if (wPos.x >= radarMap->worldRect.left && wPos.x <= radarMap->worldRect.right && wPos.y >= radarMap->worldRect.top && wPos.y <= radarMap->worldRect.bottom) {
		if (liveObj->type == LegoObject_RockMonster) {
			radarMap->drawRectList[radarMap->drawRectCount].colour.r = radarmapGlobs.colourTable[Radar_Colour::EnemyUnit].r;
			radarMap->drawRectList[radarMap->drawRectCount].colour.g = radarmapGlobs.colourTable[Radar_Colour::EnemyUnit].g;
			radarMap->drawRectList[radarMap->drawRectCount].colour.b = radarmapGlobs.colourTable[Radar_Colour::EnemyUnit].b;
			size = 1.0f / 3.0f;
		} else if (liveObj->type == LegoObject_PowerCrystal || liveObj->type == LegoObject_Ore) {
			radarMap->drawRectList[radarMap->drawRectCount].colour.r = radarmapGlobs.colourTable[Radar_Colour::Resource].r;
			radarMap->drawRectList[radarMap->drawRectCount].colour.g = radarmapGlobs.colourTable[Radar_Colour::Resource].g;
			radarMap->drawRectList[radarMap->drawRectCount].colour.b = radarmapGlobs.colourTable[Radar_Colour::Resource].b;
			size = 1.0f / 4.0f;
		} else {
			radarMap->drawRectList[radarMap->drawRectCount].colour.r = radarmapGlobs.colourTable[Radar_Colour::FriendlyUnit].r;
			radarMap->drawRectList[radarMap->drawRectCount].colour.g = radarmapGlobs.colourTable[Radar_Colour::FriendlyUnit].g;
			radarMap->drawRectList[radarMap->drawRectCount].colour.b = radarmapGlobs.colourTable[Radar_Colour::FriendlyUnit].b;
			size = 1.0f / 3.0f;
		}
		radarMap->drawRectList[radarMap->drawRectCount].rect.x = wPos.x - ((size * 0.5f) * radarMap->blockSize);
		radarMap->drawRectList[radarMap->drawRectCount].rect.y = wPos.y + ((size * 0.5f) * radarMap->blockSize);
		radarMap->drawRectList[radarMap->drawRectCount].rect.width = size * radarMap->blockSize;
		radarMap->drawRectList[radarMap->drawRectCount].rect.height = size * radarMap->blockSize;
		RadarMap_TransformRect(radarMap, &radarMap->drawRectList[radarMap->drawRectCount].rect);
		radarMap->drawRectCount++;
	}
	return false;

}

// <LegoRR.exe @0045e660>
bool32 __cdecl LegoRR::RadarMap_InsideRadarScreen(const RadarMap* radarMap, uint32 mouseX, uint32 mouseY)
{
	return ((mouseX >= radarMap->screenRect.x && mouseX < (radarMap->screenRect.x + radarMap->screenRect.width)) &&
			(mouseY >= radarMap->screenRect.y && mouseY < (radarMap->screenRect.y + radarMap->screenRect.height)));
}

// <LegoRR.exe @0045e6d0>

/// Stock 0x0045e6d0: screen test inlined, width/2 used for both centre offsets (as the original),
/// no zoom check, offset scaled in place by 1/zoom then blockSize, x negated, centre added.
bool32 __cdecl LegoRR::RadarMap_ScreenToWorldBlockPos(RadarMap* radarMap, uint32 mouseX, uint32 mouseY, OPTIONAL OUT Point2F* worldPos, OUT sint32* bx, OUT sint32* by)
{
	if ((mouseX >= radarMap->screenRect.x && (radarMap->screenRect.x + radarMap->screenRect.width) > mouseX) &&
		(mouseY >= radarMap->screenRect.y && (radarMap->screenRect.y + radarMap->screenRect.height) > mouseY))
	{
		Point2F v;
		v.x = (radarMap->screenRect.x + (radarMap->screenRect.width * 0.5f)) - mouseX;
		v.y = (radarMap->screenRect.y + (radarMap->screenRect.width * 0.5f)) - mouseY;
		Gods98::Maths_Vector2DScale(&v, &v, 1.0f / radarMap->zoom);
		Gods98::Maths_Vector2DScale(&v, &v, radarMap->blockSize);
		v.x = -v.x;
		Gods98::Maths_Vector2DAdd(&v, &radarMap->centerPos, &v);
		if (Map3D_WorldToBlockPos_NoZ(radarMap->map, v.x, v.y, bx, by)) {
			if (worldPos) *worldPos = v;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0045e820>

bool32 __cdecl LegoRR::RadarMap_TrySelectObject(RadarMap* radarMap, uint32 mouseX, uint32 mouseY, OUT LegoObject** liveObj, OPTIONAL OUT Point2F* objPos)
{
	SearchRadarObjectInArea search = { 0 };
	Point2I blockPos;

	if (RadarMap_ScreenToWorldBlockPos(radarMap, mouseX, mouseY, &search.worldPos, &blockPos.x, &blockPos.y)) {
		if (Level_Block_IsSolidBuilding(blockPos.x, blockPos.y, true)) {
			search.radius = radarMap->blockSize;
		}
		else {
			search.radius = radarMap->blockSize * (1.0f / 6.0f);
		}

		if (LegoObject_RunThroughListsSkipUpgradeParts(RadarMap_Callback_FindObjectInClickArea, &search)) {
			*liveObj = search.object;
			if (objPos) {
				LegoObject_GetPosition(search.object, &objPos->x, &objPos->y);
			}
			return true;
		}
	}
	return false;
}

// DATA: const SearchRadarObjectInArea* search
// <LegoRR.exe @0045e8e0>
bool32 __cdecl LegoRR::RadarMap_Callback_FindObjectInClickArea(LegoObject* liveObj, void* pSearch)
{

	SearchRadarObjectInArea* search = (SearchRadarObjectInArea*)pSearch;
	Point2F position;

	LegoObject_GetPosition(liveObj, &position.x, &position.y);
	if ((fabs(position.x - search->worldPos.x) <= search->radius) &&
		(fabs(position.y - search->worldPos.y) <= search->radius))

	{
		search->object = liveObj;
		return true;
	}
	return false;
}

// <LegoRR.exe @0045e940>

void __cdecl LegoRR::RadarMap_TransformRect(const RadarMap* radarMap, IN OUT Area2F* rect)
{
	Point2F center;
	center.x = (radarMap->screenRect.width  * 0.5f) + radarMap->screenRect.x;
	center.y = (radarMap->screenRect.height * 0.5f) + radarMap->screenRect.y;
	rect->x -= radarMap->centerPos.x;
	rect->y -= radarMap->centerPos.y;
	rect->x = (radarMap->zoom / radarMap->blockSize) * rect->x;
	rect->y = (radarMap->zoom / radarMap->blockSize) * rect->y;
	rect->width  = (radarMap->zoom / radarMap->blockSize) * rect->width;
	rect->height = (radarMap->zoom / radarMap->blockSize) * rect->height;
	rect->x = rect->x + center.x;
	rect->y = center.y - rect->y;
}

// <LegoRR.exe @0045e9e0>
bool32 __cdecl LegoRR::RadarMap_GetBlockColour(IN OUT Gods98::Draw_Rect* drawRect, uint32 bx, uint32 by)
{
	const Point2I blockPos = { static_cast<sint32>(bx), static_cast<sint32>(by) };
	Lego_SurfaceType terrain;
	Level_Block_GetSurfaceType(bx, by, &terrain); // &bx);

	if (Level_Block_IsWall(bx, by)) {
		// Exposed wall blocks:

		if (Level_Block_IsDestroyedConnection(bx, by)) {
			// Blocks dug using the unused Vertex Mode SingleWidthDig feature.
			switch (terrain) {
			case Lego_SurfaceType_Immovable:
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Immovable_Vertex].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Immovable_Vertex].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Immovable_Vertex].b;
				return true;

			case Lego_SurfaceType_Hard:
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Hard_Vertex].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Hard_Vertex].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Hard_Vertex].b;
				return true;

			case Lego_SurfaceType_Medium:
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Medium_Vertex].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Medium_Vertex].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Medium_Vertex].b;
				return true;

			case Lego_SurfaceType_Loose:
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Loose_Vertex].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Loose_Vertex].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Loose_Vertex].b;
				return true;

			case Lego_SurfaceType_Soil:
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Soil_Vertex].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Soil_Vertex].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Soil_Vertex].b;
				return true;
			}

			return true;

			/// CHANGE: Fallthrough into normal block colours.
		}

		// Stock form (0x0045e9e0): the cases break to one return after the switch. With a return in every
		// case VC5 merges identical case bodies differently (see the hidden switch below).
		switch (terrain) {
		case Lego_SurfaceType_Immovable:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Immovable].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Immovable].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Immovable].b;
			break;

		case Lego_SurfaceType_Hard:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Hard].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Hard].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Hard].b;
			break;

		case Lego_SurfaceType_Medium:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Medium].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Medium].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Medium].b;
			break;

		case Lego_SurfaceType_Loose:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Loose].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Loose].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Loose].b;
			break;

		case Lego_SurfaceType_Soil:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Soil].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Soil].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Soil].b;
			break;

		case Lego_SurfaceType_OreSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::OreSeam].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::OreSeam].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::OreSeam].b;
			break;

		case Lego_SurfaceType_CrystalSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam].b;
			break;

		case Lego_SurfaceType_RechargeSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam].b;
			break;
		}
		return true;

	}
	else if (Level_Block_IsNotWallOrGround(bx, by) && Level_Block_IsSurveyed(bx, by)) {
		// Hidden blocks: (note hidden blocks do not have floor or wall flags set)

		if (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_HIDDEN) {
			// Apparently this flag is only used for undiscovered caverns...
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Cavern_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Cavern_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Cavern_Hidden].b;
			return true;
		}

		// Stock form (0x0045e9e0): break cases and one return after the switch, liquids before the seams.
		// That is what leaves Water and Lake with their own bodies here while Lava shares the floor switch's
		// body and the wall switch's three seam cases share the bodies below.
		switch (terrain) {
		case Lego_SurfaceType_Immovable:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Immovable_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Immovable_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Immovable_Hidden].b;
			break;

		case Lego_SurfaceType_Hard:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Hard_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Hard_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Hard_Hidden].b;
			break;

		case Lego_SurfaceType_Medium:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Medium_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Medium_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Medium_Hidden].b;
			break;

		case Lego_SurfaceType_Loose:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Loose_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Loose_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Loose_Hidden].b;
			break;

		case Lego_SurfaceType_Soil:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Soil_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Soil_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Soil_Hidden].b;
			break;

		/// NOTE: These normally won't show because the hidden cavern flag will be set, which is caught before the switch.
		case Lego_SurfaceType_Lava:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Lava_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Lava_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Lava_Hidden].b;
			break;

		case Lego_SurfaceType_Water:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Water_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Water_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Water_Hidden].b;
			break;

		case Lego_SurfaceType_Lake:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Lake_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Lake_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Lake_Hidden].b;
			break;

		case Lego_SurfaceType_OreSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::OreSeam_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::OreSeam_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::OreSeam_Hidden].b;
			break;

		case Lego_SurfaceType_CrystalSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::CrystalSeam_Hidden].b;
			break;

		case Lego_SurfaceType_RechargeSeam:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam_Hidden].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam_Hidden].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::RechargeSeam_Hidden].b;
			break;
		}
		return true;

	}
	else if (Level_Block_IsGround(bx, by)) {
		// Exposed floor blocks:

		switch (terrain) {
		case Lego_SurfaceType_Lava:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Lava].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Lava].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Lava].b;
			return true;

		case Lego_SurfaceType_Water:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Water].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Water].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Water].b;
			return true;

		case Lego_SurfaceType_Lake:
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Lake].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Lake].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Lake].b;
			return true;
		}

		if (blockValue(Lego_GetLevel(), bx, by).flags1 & BLOCK1_FOUNDATION) {
			drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Foundation].r;
			drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Foundation].g;
			drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Foundation].b;
			return true;
		}

		if (Level_Block_IsPath(&blockPos)) {
			if (Level_Block_IsPowered(&blockPos)) {
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::PoweredPath].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::PoweredPath].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::PoweredPath].b;
				return true;
			}
			else {
				drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::UnpoweredPath].r;
				drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::UnpoweredPath].g;
				drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::UnpoweredPath].b;
				return true;
			}
		}

		// Default to cavern floor if nothing else fits.
		drawRect->colour.r = radarmapGlobs.colourTable[Radar_Colour::Cavern].r;
		drawRect->colour.g = radarmapGlobs.colourTable[Radar_Colour::Cavern].g;
		drawRect->colour.b = radarmapGlobs.colourTable[Radar_Colour::Cavern].b;
		return true;
	}
	else {
		return false;
	}

	/// CHANGE: Return false if we haven't stopped that from happening in any of the if blocks.
	return false;
}

#pragma endregion
