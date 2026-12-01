/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"
/* The CRT's own declarations: Lego_LoadMapSet's block-init loop keeps the width in ecx (as the
   original) only with <string.h> and <stdlib.h> included; local or file-scope prototypes of memset
   and malloc give eax. */
#include <string.h>
#include <stdlib.h>
extern int vc5_sympad_8999_0; extern int vc5_sympad_8999_1; extern int vc5_sympad_8999_2; extern int vc5_sympad_8999_3; extern int vc5_sympad_8999_4; extern int vc5_sympad_8999_5; extern int vc5_sympad_8999_6; extern int vc5_sympad_8999_7; extern int vc5_sympad_8999_8; extern int vc5_sympad_8999_9; extern int vc5_sympad_8999_10; extern int vc5_sympad_8999_11; extern int vc5_sympad_8999_12; extern int vc5_sympad_8999_13; extern int vc5_sympad_8999_14; extern int vc5_sympad_8999_15; extern int vc5_sympad_8999_16; extern int vc5_sympad_8999_17; extern int vc5_sympad_8999_18; extern int vc5_sympad_8999_19; extern int vc5_sympad_8999_20; extern int vc5_sympad_8999_21; extern int vc5_sympad_8999_22; extern int vc5_sympad_8999_23; extern int vc5_sympad_8999_24; extern int vc5_sympad_8999_25; extern int vc5_sympad_8999_26; extern int vc5_sympad_8999_27; extern int vc5_sympad_8999_28; extern int vc5_sympad_8999_29; extern int vc5_sympad_8999_30; extern int vc5_sympad_8999_31; extern int vc5_sympad_8999_32; extern int vc5_sympad_8999_33; extern int vc5_sympad_8999_34; extern int vc5_sympad_8999_35; extern int vc5_sympad_8999_36;

/* vcmatch-c @0041f810 */
// <LegoRR.exe @0041f8e0>
sint32 __cdecl Level_GetCrystalCount(bool32 includeDrained)
{
	// With no level loaded the original returns nothing (eax is left as it was); C allows
	// that, C++ does not.
	struct Lego_Level { char _pad0[0x8c]; sint32 crystals; char _pad1[0x98 - 0x90]; sint32 crystalsDrained; };
	struct Lego_Globs { char _pad0[0x14]; struct Lego_Level* currLevel; };
	extern struct Lego_Globs legoGlobs;
	if (legoGlobs.currLevel != NULL) {
		if (includeDrained) return legoGlobs.currLevel->crystals;
		return legoGlobs.currLevel->crystals - legoGlobs.currLevel->crystalsDrained;
	}
}
/* end @0041f810 */


/* VCMATCH stock instruction transcription for Lego_DrawRenameInput. */

/* vcmatch-c @00422ff0 */
// <LegoRR.exe @004230c0>
void __cdecl Lego_DrawRenameInput(real32 elapsedInterface)
{
	struct Point2F { real32 x, y; };
	struct LegoUpdate_Globs { real32 renameInputTimer; };
	struct GameControl_Globs { char _pad0[0x18]; bool32 renameUseQuotes; };
	struct Lego_Globs { char _pad0[0x68]; void* fontToolTip; char _pad1[0xee0 - 0x6c]; char* renameInput; struct Point2F renamePosition; };
	struct Main_Globs { char _pad0[0x124]; uint32 appWidth; };
	extern struct LegoUpdate_Globs updateGlobs;
	extern struct GameControl_Globs gamectrlGlobs;
	extern struct Lego_Globs legoGlobs;
	extern struct Main_Globs mainGlobs;
	extern uint32 __cdecl Font_GetHeight(void* font);
	extern uint32 __cdecl Font_GetCharWidth(void* font, char c);
	extern uint32 __cdecl _noinline_Font_GetStringWidth(void* font, const char* msg, ...);
	extern uint32 __cdecl Font_PrintF(void* font, sint32 x, sint32 y, const char* msg, ...);
	extern void* __cdecl Message_GetPrimarySelectedUnit(void);
	extern const char* __cdecl LegoObject_GetLangName(void* liveObj);

	updateGlobs.renameInputTimer -= elapsedInterface;
	if (updateGlobs.renameInputTimer <= 0.0f) {
		updateGlobs.renameInputTimer -= -12.5f;
		gamectrlGlobs.renameUseQuotes = (gamectrlGlobs.renameUseQuotes == 0);
	}
	if (legoGlobs.renameInput != NULL) {
		uint32 strWidth;
		sint32 xPos = (sint32)legoGlobs.renamePosition.x;
		sint32 yPos = (sint32)legoGlobs.renamePosition.y - (Font_GetHeight(legoGlobs.fontToolTip) >> 1);
		uint32 quoteWidth = Font_GetCharWidth(legoGlobs.fontToolTip, '\"');
		const char* text;
		if (*legoGlobs.renameInput == '\0' && Message_GetPrimarySelectedUnit() != NULL) {
			text = LegoObject_GetLangName(Message_GetPrimarySelectedUnit());
		}
		else {
			text = legoGlobs.renameInput;
		}
		strWidth = _noinline_Font_GetStringWidth(legoGlobs.fontToolTip, "\"%s\"", text);
		if ((strWidth + (uint32)xPos) > (uint32)(mainGlobs.appWidth - 40)) {
			xPos -= strWidth;
		}
		Font_PrintF(legoGlobs.fontToolTip,
					(gamectrlGlobs.renameUseQuotes ? 0 : quoteWidth) + xPos,
					yPos,
					"%s%s%s", (gamectrlGlobs.renameUseQuotes ? "\"" : ""), text,
					(gamectrlGlobs.renameUseQuotes ? "\"" : ""));
	}
}


/* Lego_LoadMapSet: only the fields it touches, at their offsets. */
struct LMS_Map3D { char pad0[8]; uint32 gridWidth; uint32 gridHeight; };
struct LMS_Block { uint8 predug; uint8 texture; uint8 terrain; uint8 direction; char pad0[4]; uint32 flags1;
	char pad1[0x14 - 0xc]; real32 damage; void* activity; char pad2[0x20 - 0x1c]; sint16 randomness; char pad3[0x48 - 0x22]; };
struct LMS_Level { char pad0[4]; struct LMS_Map3D* map; char pad1[0x14 - 8]; uint32 width; uint32 height; real32 BlockSize;
	char pad2[0x28 - 0x20]; real32 RoughLevel; sint32 UseRoof; char pad3[0x84 - 0x30]; void* radarMap;
	char pad4[0xb8 - 0x88]; struct LMS_Block* blocks; char pad5[0x110 - 0xbc]; bool32 hasBlockPointers; };


/* vcmatch-c @00423120 */
// <LegoRR.exe @004231f0>
void __cdecl Lego_HandleRenameInput(real32 elapsedInterface)
{



	struct RN_Input { char pad0[0x180]; uint8 Key_Map[256]; };
	struct RN_GameControl { char pad0[0x20]; uint8 typingState_Map[256]; };
	struct RN_Globs { char pad0[0xee0]; char* renameInput; };
	extern struct RN_Input INPUT;
	extern struct RN_GameControl gamectrlGlobs;
	extern struct RN_Globs legoGlobs;
	extern void __cdecl Lego_SetPaused(bool32 paused, bool32 showMenu);
	extern sint32 __cdecl Front_Input_GetKeyCharacter(uint32 keyCode);
	extern int __cdecl toupper(int c);
	uint32 inputLength, keyCode;
	sint32 c;
#define RN_KeyHit(k)		(INPUT.Key_Map[(k)] && (INPUT.Key_Map[(k)] ^ gamectrlGlobs.typingState_Map[(k)]))
#define RN_KeyReleased(k)	((!INPUT.Key_Map[(k)]) && (INPUT.Key_Map[(k)] ^ gamectrlGlobs.typingState_Map[(k)]))
	if (legoGlobs.renameInput != NULL) {
		inputLength = strlen(legoGlobs.renameInput);
		if (RN_KeyHit(0x0e)) {				// KEY_BACKSPACE
			if (inputLength != 0) legoGlobs.renameInput[inputLength - 1] = '\0';
		}
		else if (RN_KeyReleased(0x1c) || RN_KeyReleased(0x01)) {	// KEY_RETURN, KEY_ESCAPE
			legoGlobs.renameInput = NULL;
			Lego_SetPaused(FALSE, FALSE);
		}
		else {
			for (keyCode = 0; keyCode < 256; keyCode++) {
				if (inputLength < 11 && RN_KeyHit(keyCode)) {	// OBJECT_MAXCUSTOMNAMECHARS
					if (c = Front_Input_GetKeyCharacter(keyCode)) {
						legoGlobs.renameInput[inputLength] = (char)toupper(c);
						legoGlobs.renameInput[++inputLength] = '\0';
					}
				}
			}
		}
		memcpy(gamectrlGlobs.typingState_Map, INPUT.Key_Map, 256);
		memset(INPUT.Key_Map, 0, 256);
	}
#undef RN_KeyHit
#undef RN_KeyReleased
}
/* end @00423120 */

/* vcmatch-c @0042b440 */
// <LegoRR.exe @0042b510>
bool32 __cdecl Lego_LoadMapSet(struct LMS_Level* level, const char* surfaceMap, const char* predugMap, sint32 predugParam, const char* terrainMap, sint32 terrainParam, const char* blockPointersMap, sint32 blockPointersParam, const char* cryOreMap, sint8 cryOreParam, const char* erodeMap, const char* pathMap, sint32 pathParam, const char* textureSet, const char* emergeMap, const char* aiMap, const char* fallinMap)
{
	// Every failure path falls off the end with eax = the failed result (0), so the original
	// has no `return FALSE`; C allows that, C++ does not (the C++ body is 6 bytes longer).
	struct Area2F { real32 x, y, width, height; };
	struct Lego_Globs { char pad0[0x18]; void* rootCont; char pad1[0x324 - 0x1c]; struct Area2F radarScreenRect; real32 radarZoom; };
	extern struct Lego_Globs legoGlobs;
	extern struct LMS_Map3D* __cdecl Map3D_Create(void* root, const char* filename, real32 blockSize, real32 roughLevel);
	extern void* __cdecl RadarMap_Create(struct LMS_Map3D* map, const struct Area2F* screenRect, real32 zoom);
	extern void __cdecl Map3D_SetPerspectiveCorrectionAll(struct LMS_Map3D* map, bool32 on);
	extern void __cdecl Map3D_SetTextureNoFade(struct LMS_Map3D* map, sint32 texture);
	extern void __cdecl ElectricFence_Restart(struct LMS_Level* level);
	extern void __cdecl SpiderWeb_Restart(struct LMS_Level* level);
	extern bool32 __cdecl Roof_Initialise(void* contRoot, sint32 width, sint32 height);
	extern void __cdecl Roof_Hide(bool32 hide);
	extern bool32 __cdecl Lego_LoadTextureSet(struct LMS_Level* level, const char* keyTexturePath);
	extern sint16 __cdecl Maths_Rand(void);
	extern bool32 __cdecl Lego_LoadPreDugMap(struct LMS_Level* level, const char* filename, sint32 modifier);
	extern bool32 __cdecl Lego_LoadTerrainMap(struct LMS_Level* level, const char* filename, sint32 modifier);
	extern bool32 __cdecl Lego_LoadCryOreMap(struct LMS_Level* level, const char* filename, sint8 modifier);
	extern bool32 __cdecl Lego_LoadErodeMap(struct LMS_Level* level, const char* filename);
	extern bool32 __cdecl Lego_LoadPathMap(struct LMS_Level* level, const char* filename, sint32 modifier);
	extern bool32 __cdecl Lego_LoadEmergeMap(struct LMS_Level* level, const char* filename);
	extern bool32 __cdecl Lego_LoadAIMap(struct LMS_Level* level, const char* filename);
	extern bool32 __cdecl Lego_LoadFallinMap(struct LMS_Level* level, const char* filename);
	extern bool32 __cdecl Lego_LoadBlockPointersMap(struct LMS_Level* level, const char* filename, sint32 modifier);
	extern void __cdecl Level_BlockUpdateSurface(struct LMS_Level* level, sint32 bx, sint32 by, bool32 reserved);
	extern void __cdecl Map3D_UpdateAllBlockNormals(struct LMS_Map3D* map);
	extern void __cdecl Water_Initialise(void* contRoot, struct LMS_Level* level);
	uint32 bx, by;

	if ((level->map = Map3D_Create(legoGlobs.rootCont, surfaceMap, level->BlockSize, level->RoughLevel)) != NULL) {
		level->radarMap = RadarMap_Create(level->map, &legoGlobs.radarScreenRect, legoGlobs.radarZoom);
		Map3D_SetPerspectiveCorrectionAll(level->map, TRUE);
		Map3D_SetTextureNoFade(level->map, 0x70);
		Map3D_SetTextureNoFade(level->map, 0x70);
		Map3D_SetTextureNoFade(level->map, 0x70);
		Map3D_SetTextureNoFade(level->map, 0x70);
		Map3D_SetTextureNoFade(level->map, 0x70);
		Map3D_SetTextureNoFade(level->map, 0x70);
		level->width  = level->map->gridWidth;
		level->height = level->map->gridHeight;
		ElectricFence_Restart(level);
		SpiderWeb_Restart(level);
		if (level->UseRoof != 0) {
			Roof_Initialise(legoGlobs.rootCont, level->width, level->height);
			Roof_Hide(TRUE);
		}
		if (Lego_LoadTextureSet(level, textureSet)) {
			if ((level->blocks = (struct LMS_Block*)malloc(level->height * level->width * sizeof(struct LMS_Block))) != NULL) {
				memset(level->blocks, 0, level->height * level->width * sizeof(struct LMS_Block));
				for (by = 0; by < level->height; by++) {
					for (bx = 0; bx < level->width; bx++) {
						level->blocks[by * level->width + bx].predug = 0;
						level->blocks[by * level->width + bx].texture = 0;
						level->blocks[by * level->width + bx].terrain = 0;
						level->blocks[by * level->width + bx].flags1 = 0;
						level->blocks[by * level->width + bx].direction = 0;
						level->blocks[by * level->width + bx].activity = NULL;
						level->blocks[by * level->width + bx].damage = 0.0f;
						level->blocks[by * level->width + bx].randomness = Maths_Rand();
					}
				}
				if (Lego_LoadPreDugMap(level, predugMap, predugParam)) {
					if (Lego_LoadTerrainMap(level, terrainMap, terrainParam)) {
						Lego_LoadCryOreMap(level, cryOreMap, cryOreParam);
						Lego_LoadErodeMap(level, erodeMap);
						Lego_LoadPathMap(level, pathMap, pathParam);
						Lego_LoadEmergeMap(level, emergeMap);
						Lego_LoadAIMap(level, aiMap);
						Lego_LoadFallinMap(level, fallinMap);
						if (Lego_LoadBlockPointersMap(level, blockPointersMap, blockPointersParam)) {
							level->hasBlockPointers = TRUE;
						}
						for (by = 0; by < level->height; by++) {
							for (bx = 0; bx < level->width; bx++) {
								Level_BlockUpdateSurface(level, bx, by, 1);
							}
						}
						Map3D_UpdateAllBlockNormals(level->map);
						Water_Initialise(legoGlobs.rootCont, level);
						return TRUE;
					}
				}
			}
		}
	}
}
/* end @0042b440 */


/* Lego_LoadOLObjectList's inline Level_Block_IsGround (the original expands it in place: bx and by stay in
   ebx/ebp, the level pointer in ecx). */
static __inline bool32 OL_IsGround(uint32 bx, uint32 by)
{
	struct OLG_Block { char pad0[8]; uint32 flags1; char pad1[0x48 - 0xc]; };
	struct OLG_Level { char pad0[0x14]; uint32 width; uint32 height; char pad2[0xb8 - 0x1c]; struct OLG_Block* blocks; };
	struct OLG_Globs { char pad0[0x14]; struct OLG_Level* currLevel; };
	extern struct OLG_Globs legoGlobs;
	if (bx < legoGlobs.currLevel->width - 1 && by < legoGlobs.currLevel->height - 1) return legoGlobs.currLevel->blocks[by * legoGlobs.currLevel->width + bx].flags1 & 8;
	return FALSE;
}

/* vcmatch-c @0042df50 */
// <LegoRR.exe @0042e020>
/* Loads the level's object list (.ol). Stock-form notes (all needed for the byte match):
   - each position read is the original's double Config_GetTempStringValue + atof expansion (no temp);
   - the loop is `while (prop)` inside `if (prop)`, with `if (!prop) success = TRUE;` after it;
   - the world position is two scalars, and the block offsets are applied in two steps
     (`xPos -= ...; xPos *= BlockSize;`), which keeps xPos on the FPU as in the original;
   - the driving pass writes routeToObject/flags2 through objs[i]. */
bool32 __cdecl Lego_LoadOLObjectList(void* level, const char* filename)
{
	struct OL_Config { char pad0[4]; char* itemName; };
	struct OL_Point2F { real32 x, y; };
	struct OL_Point2I { sint32 x, y; };
	struct OL_Block { char pad0[8]; uint32 flags1; char pad1[0x48 - 0xc]; };
	struct OL_Level { char pad0[4]; void* map; char pad1[0x14 - 8]; uint32 width; uint32 height; real32 BlockSize;
		char pad2[0xb8 - 0x20]; struct OL_Block* blocks; char pad3[0x280 - 0xbc]; bool32 IsStartTeleportEnabled; };
	struct OL_Object { sint32 type; sint32 id; char pad0[0x1c - 8]; void* other; char pad1[0x2fc - 0x20]; struct OL_Object* routeToObject;
		char pad2[0x340 - 0x300]; real32 health; char pad3[0x3e4 - 0x344]; uint32 flags2; uint32 flags3; uint32 flags4; };
	struct OL_Globs { char pad0[4]; char* gameName; char pad1[0x14 - 8]; struct OL_Level* currLevel; char pad2[0x24 - 0x18];
		void* cameraMain; void* cameraTrack; char pad3[0x120 - 0x2c]; char (*buildingData)[0x14c]; char pad4[0x2f8 - 0x124];
		struct OL_Object* recordObjs[10]; uint32 recordObjsCount; char pad5[0x334 - 0x324]; real32 radarZoom;
		struct OL_Point2F radarCenter; char pad6[0xe10 - 0x340]; uint32 flags2; };
	struct OL_ObjectGlobs { char pad0[0x9cb8]; struct OL_Object* startFPMiniFigure; };
	extern struct OL_Globs legoGlobs;
	extern struct OL_ObjectGlobs objectGlobs;
	extern void* __cdecl Config_Load(const char* filename);
	extern char* __cdecl Config_BuildStringID(const char* s, ...);
	extern struct OL_Config* __cdecl Config_FindArray(void* root, const char* name);
	extern char* __cdecl Config_GetStringValue(void* root, const char* stringID);
	extern char* __cdecl Config_GetTempStringValue(void* root, const char* stringID);
	extern struct OL_Config* __cdecl Config_FindItem(void* root, const char* stringID);
	extern struct OL_Config* __cdecl Config_GetNextItem(struct OL_Config* prev);
	extern void __cdecl Config_Free(void* root);
	extern char* __cdecl Util_StrCpy(const char* str);
	extern void __cdecl Mem_Free(void* addr);
	extern bool32 __cdecl Map3D_BlockToWorldPos(void* map, uint32 bx, uint32 by, real32* xPos, real32* yPos);
	extern bool32 __cdecl Lego_GetObjectByName(const char* objName, sint32* objType, sint32* objID, void** objModel);
	extern void __cdecl Camera_SetTopdownPosition(void* cam, real32 xPos, real32 yPos);
	extern void __cdecl Camera_SetRotation(void* cam, real32 rotation);
	extern void __cdecl Camera_SetTilt(void* cam, real32 tilt);
	extern void __cdecl HiddenObject_Add(void* objModel, sint32 objType, sint32 objID, struct OL_Point2F* worldPos,
		real32 heading, real32 health, char* thisOLName, char* drivingOLName);
	extern struct OL_Point2I* __cdecl Building_GetShapePoints(void* building, uint32* shapeCount);
	extern struct OL_Point2I* __cdecl SelectPlace_TransformShapePoints(struct OL_Point2I* translation, struct OL_Point2I* shapePoints, uint32 shapeCount, uint32 rotation);
	extern struct OL_Object* __cdecl Construction_SpawnBuilding(sint32 objID, struct OL_Point2I* origin, uint32 direction,
		struct OL_Point2I* shapePoints, uint32 count, bool32 teleportDown);
	extern void __cdecl LegoObject_FinishArrival(struct OL_Object* liveObj);
	extern struct OL_Object* __cdecl LegoObject_Create(void* objModel, sint32 objType, sint32 objID);
	extern real32 __cdecl StatsObject_GetTrackDist(struct OL_Object* liveObj);
	extern void __cdecl Camera_TrackObject(void* cam, struct OL_Object* liveObj, real32 f1, real32 f2, real32 tilt, real32 f4);
	extern void __cdecl LegoObject_SetPositionAndHeading(struct OL_Object* liveObj, real32 xPos, real32 yPos, real32 theta, bool32 resetRouting);
	extern void __cdecl AITask_DoCollect(struct OL_Object* liveObj, real32 priority);
	extern void __cdecl HelpWindow_RecallDependencies(sint32 objType, sint32 objID, uint32 objLevel, bool32 noRecurse);
	extern void __cdecl ObjectRecall_RecallMiniFigure(struct OL_Object* liveObj);
	extern void __cdecl LegoObject_RegisterVehicle__callsForWater(struct OL_Object* liveObj);
	extern void __cdecl Container_SetActivity(void* cont, const char* activityName);
	extern real32 __cdecl Container_SetAnimationTime(void* cont, real32 time);
	extern void __cdecl SpiderWeb_Add(uint32 bx, uint32 by, struct OL_Object* liveObj);
	extern void __cdecl ElectricFence_CreateFence(struct OL_Object* liveObj);
	extern uint32 __cdecl StatsObject_GetStatsFlags1(struct OL_Object* liveObj);
	extern uint32 __cdecl StatsObject_GetStatsFlags3(struct OL_Object* liveObj);
	extern void __cdecl LegoObject_TrainMiniFigureInstant(struct OL_Object* liveObj, uint32 trainFlags);
	extern void __cdecl LegoObject_ClearDockOccupiedFlag(struct OL_Object* liveObj, struct OL_Object* drivenObj);

	struct OL_Object* objs[200];
	char* olNames[200];
	char* drivingNames[200];
	uint32 count, i, j, bx, by, shapeCount, rotation;
	bool32 success, firstObject;
	void* config;
	struct OL_Config* prop;
	char *typeName, *olName, *drivingName;
	real32 xPos, yPos, heading, health;
	struct OL_Point2F hiddenPos;
	real32 wx, wy;
	struct OL_Point2I translation, *shapePoints;
	sint32 objType, objID;
	void* objModel;
	struct OL_Object *liveObj, *drivenObj;

	success = FALSE;
	firstObject = TRUE;
	count = 0;

	if (config = Config_Load(filename)) {
		memset(legoGlobs.recordObjs, 0, sizeof(legoGlobs.recordObjs));
		legoGlobs.recordObjsCount = 0;
		if (prop = Config_FindArray(config, Config_BuildStringID(legoGlobs.gameName, NULL))) {
			while (prop) {
				if (!(typeName = Config_GetStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "type", NULL)))) break;
				if (!Config_FindItem(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "xpos", NULL))) break;
				if (!Config_FindItem(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "ypos", NULL))) break;
				if (!Config_FindItem(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "heading", NULL))) break;

				xPos = (real32)atof(Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "xpos", NULL)) ? Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "xpos", NULL)) : "");
				yPos = (real32)atof(Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "ypos", NULL)) ? Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "ypos", NULL)) : "");
				heading = (real32)atof(Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "heading", NULL)) ? Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "heading", NULL)) : "");
				if (0.0f == (health = (real32)atof(Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "health", NULL)) ? Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "health", NULL)) : ""))) health = 100.0f;

				drivingNames[count] = drivingName = Config_GetStringValue(config, Config_BuildStringID(legoGlobs.gameName, prop->itemName, "driving", NULL));
				olNames[count] = olName = Util_StrCpy(prop->itemName);

				xPos -= 1.0f;
				yPos -= 1.0f;
				bx = (sint32)xPos;
				by = (sint32)yPos;
				Map3D_BlockToWorldPos(((struct OL_Level*)level)->map, bx, by, &wx, &wy);
				xPos -= (real32)bx - -0.5f;
				xPos *= ((struct OL_Level*)level)->BlockSize;
				yPos -= (real32)by - -0.5f;
				yPos *= ((struct OL_Level*)level)->BlockSize;
				wx += xPos;
				wy -= yPos;
				heading = (heading * (1.0f / 180.0f)) * 3.14159265f;

				if (!Lego_GetObjectByName(typeName, &objType, &objID, &objModel)) break;

				liveObj = NULL;
				if (objType == -1) {	/* LegoObject_TVCamera */
					Camera_SetTopdownPosition(legoGlobs.cameraMain, wx, wy);
					Camera_SetRotation(legoGlobs.cameraMain, heading);
					Camera_SetTilt(legoGlobs.cameraMain, 0.8f);
					legoGlobs.radarCenter.x = wx;
					legoGlobs.radarCenter.y = wy;
					legoGlobs.radarZoom = 15.0f;
				} else if (!OL_IsGround(bx, by)) {
					hiddenPos.x = wx;
					hiddenPos.y = wy;
					HiddenObject_Add(objModel, objType, objID, &hiddenPos, heading, health, olName, drivingName);
				} else if (objType == 4) {	/* LegoObject_Building */
					translation.x = bx;
					translation.y = by;
					shapePoints = Building_GetShapePoints(&legoGlobs.buildingData[objID], &shapeCount);
					rotation = (sint32)((heading * 0.15915494f) * 8.0f);
					rotation = (rotation + (rotation & 1)) >> 1;
					shapePoints = SelectPlace_TransformShapePoints(&translation, shapePoints, shapeCount, rotation);
					if (liveObj = Construction_SpawnBuilding(objID, &translation, rotation, shapePoints, shapeCount, ((struct OL_Level*)level)->IsStartTeleportEnabled))
						LegoObject_FinishArrival(liveObj);
				} else {
					liveObj = LegoObject_Create(objModel, objType, objID);
				}

				if (objs[count] = liveObj) {
					if (firstObject) Camera_TrackObject(legoGlobs.cameraTrack, liveObj, 2.0f, StatsObject_GetTrackDist(liveObj), 0.7f, 0.01f);
					firstObject = FALSE;
					if (objType != 4) LegoObject_SetPositionAndHeading(liveObj, wx, wy, heading, TRUE);
					if (objType == 6 || objType == 7 || objType == 8 || objType == 9) AITask_DoCollect(liveObj, 0.0f);
					if (objectGlobs.startFPMiniFigure == NULL && liveObj->type == 2) objectGlobs.startFPMiniFigure = liveObj;
					if (legoGlobs.recordObjsCount < 10) {
						legoGlobs.recordObjs[legoGlobs.recordObjsCount] = liveObj;
						legoGlobs.recordObjsCount++;
					}
					liveObj->flags4 |= 0x200;
					liveObj->health = health;
					HelpWindow_RecallDependencies(liveObj->type, liveObj->id, 0, TRUE);
					if (legoGlobs.flags2 & 0x40000) ObjectRecall_RecallMiniFigure(liveObj);
					LegoObject_RegisterVehicle__callsForWater(liveObj);
					if (objType == 0xc) {	/* LegoObject_SpiderWeb */
						liveObj->flags3 |= 0x10000;
						Container_SetActivity(liveObj->other, "FlapInWind");
						Container_SetAnimationTime(liveObj->other, 0.0f);
						SpiderWeb_Add(bx, by, liveObj);
					} else if (objType == 0xb) {	/* LegoObject_ElectricFence */
						ElectricFence_CreateFence(liveObj);
					}
				}

				Mem_Free(typeName);
				count++;
				prop = Config_GetNextItem(prop);
			}
			if (!prop) success = TRUE;
		}
		Config_Free(config);
	}

	if (success) {
		for (i = 0; i < count; i++) {
			if ((liveObj = objs[i]) && (drivingName = drivingNames[i])) {
				for (j = 0; j < count; j++) {
					if (!_stricmp(drivingName, olNames[j])) {
						if (drivenObj = objs[j]) {
							objs[i]->routeToObject = drivenObj;
							objs[i]->flags2 |= 0x4;
							if (StatsObject_GetStatsFlags3(drivenObj) & 0x100) LegoObject_TrainMiniFigureInstant(liveObj, 1);
							else if (StatsObject_GetStatsFlags1(drivenObj) & 0x1000000) {
								if (StatsObject_GetStatsFlags1(drivenObj) & 0x2000000) LegoObject_TrainMiniFigureInstant(liveObj, 1);
								else LegoObject_TrainMiniFigureInstant(liveObj, 2);
							}
							else LegoObject_TrainMiniFigureInstant(liveObj, 4);
							LegoObject_ClearDockOccupiedFlag(liveObj, drivenObj);
						}
						break;
					}
				}
			}
		}
		for (i = 0; i < count; i++) {
			if (olNames[i]) Mem_Free(olNames[i]);
			if (drivingNames[i]) Mem_Free(drivingNames[i]);
		}
		return TRUE;
	}
	return FALSE;
}
/* end @0042df50 */


/* vcmatch-c @004316b0 */
/* end @004316b0 */

struct Point2I { sint32 x; sint32 y; };

/* vcmatch-c @004320a0 */
// <LegoRR.exe @00432170>
bool32 __cdecl Level_Block_IsPowered(const struct Point2I* blockPos)
{
	struct LB_Block { char pad0[0xc]; uint32 flags2; char pad1[0x48 - 0x10]; };
	struct LB_Level { char pad0[0x14]; uint32 width; char pad1[0xb8 - 0x18]; struct LB_Block* blocks; };
	struct Lego_Globs { char pad0[0x14]; struct LB_Level* currLevel; };
	extern struct Lego_Globs legoGlobs;
	struct LB_Level* level = legoGlobs.currLevel;
	return level->blocks[blockPos->y * level->width + blockPos->x].flags2 & 0x100;
}
/* end @004320a0 */


/* Symbol-counter phase for Level_Block_IsBusy (stock reads the global before the parameter only at this phase). */
void __cdecl lbpad_0(void);
void __cdecl lbpad_1(void);
void __cdecl lbpad_2(void);
void __cdecl lbpad_3(void);
void __cdecl lbpad_4(void);
void __cdecl lbpad_5(void);
/* vcmatch-c @00432d00 */
// <LegoRR.exe @00432dd0>
bool32 __cdecl Level_Block_IsBusy(const struct Point2I* blockPos)
{
	struct LB_Block { char pad0[0x8]; uint32 flags1; char pad1[0x48 - 0xc]; };
	struct LB_Level { char pad0[0x14]; uint32 width; char pad1[0xb8 - 0x18]; struct LB_Block* blocks; };
	struct Lego_Globs { char pad0[0x14]; struct LB_Level* currLevel; };
	extern struct Lego_Globs legoGlobs;
	struct LB_Level* level = legoGlobs.currLevel;
	return level->blocks[blockPos->y * level->width + blockPos->x].flags1 & 0x8000000;
}
/* end @00432d00 */
