// InfoMessages.h : 
//

#pragma once

#include "GameCommon.h"

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct InfoMessageInstance;

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#pragma endregion

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef bool32 (__cdecl* InfoEnumerateCallback)(InfoMessageInstance* instance, void* data);

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum InfoDataFlags : uint32 // [LegoRR/Info.c|flags:0x4|type:uint]
{
	INFOTYPE_FLAG_NONE            = 0,
	INFOTYPE_FLAG_CHANGEGAMESPEED = 0x10000,
	INFOTYPE_FLAG_UNK_20000       = 0x20000,
};
flags_enum(InfoDataFlags); assert_sizeof_at(InfoDataFlags, 0x4, 52);

enum Info_GlobFlags : uint32 // [LegoRR/Info.c|flags:0x4|type:uint]
{
	INFO_GLOB_FLAG_NONE          = 0,
	INFO_GLOB_FLAG_UNK_1         = 0x1,
	INFO_GLOB_FLAG_UNK_2         = 0x2,
	INFO_GLOB_FLAG_UNK_4         = 0x4,
	INFO_GLOB_FLAG_UNK_8         = 0x8,
	INFO_GLOB_FLAG_AUTOGAMESPEED = 0x10,
};
flags_enum(Info_GlobFlags); assert_sizeof_at(Info_GlobFlags, 0x4, 64);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct InfoData // [LegoRR/Info.c|struct:0x14]
{
	/*00,4*/	char* text;
	/*04,4*/	void* ptr_4; // struct size of >= 0xc (int field_4, inf field_8)
	/*08,4*/	SFX_ID sfxType;
	/*0c,4*/	real32 float_c;
	/*10,4*/	InfoDataFlags flags;
	/*14*/
};
assert_sizeof_at(InfoData, 0x14, 83);

struct InfoMessageInstance // [LegoRR/Info.c|struct:0x14]
{
	/*00,8*/	Point2I blockPos; // (-1, -1) for NULL blockPos
	/*08,4*/	LegoObject* object;
	/*0c,4*/	char* text;
	/*10,4*/	InfoMessageInstance* next;
	/*14*/
};
assert_sizeof_at(InfoMessageInstance, 0x14, 94);

struct InfoMessage // [LegoRR/Info.c|struct:0x14]
{
	/*00,4*/	InfoMessageInstance* instance;
	/*04,4*/	uint32 instanceCount;
	/*08,4*/	Info_Type infoType;
	/*0c,4*/	real32 float_c;
	/*10,4*/	real32 float_10; // vertical position (the original stores this through a pointer-typed field)
	/*14*/
};
assert_sizeof_at(InfoMessage, 0x14, 106);

struct Info_Globs // [LegoRR/Info.c|struct:0x6f4|tags:GLOBS]
{
	/*000,a0*/	const char* infoName[Info_Type_Count];
	/*0a0,320*/	InfoData infoDataTable[Info_Type_Count];
	/*3c0,320*/	InfoMessage infoMessageTable[Info_Type_Count];
	/*6e0,4*/	uint32 infoMessageCount;
	/*6e4,4*/	Gods98::Font* font;
	/*6e8,4*/	Gods98::Image* OverFlowImage;
	/*6ec,4*/	sint32 int_6ec;
	/*6f0,4*/	Info_GlobFlags flags;
	/*6f4*/
};
assert_sizeof_at(Info_Globs, 0x6f4, 121);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @004dc658>
extern Info_Globs infoGlobs;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define Info_RegisterName(n)		(infoGlobs.infoName[n]=#n)

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <inlined, unused>
__inline bool32 Info_IsAutoGameSpeed(void) { return (infoGlobs.flags & INFO_GLOB_FLAG_AUTOGAMESPEED); }

// <LegoRR.exe @00419230>
//#define Info_Initialise ((void (__cdecl* )(Gods98::Font* font))0x00419160)
void __cdecl Info_Initialise(Gods98::Font* font);

// <LegoRR.exe @004193e0>
//#define Info_GetInfoType ((bool32 (__cdecl* )(const char* infoName, OUT Info_Type* infoType))0x00419310)
bool32 __cdecl Info_GetInfoType(const char* infoName, OUT Info_Type* infoType);

// <LegoRR.exe @00419420>
//#define Info_GetTypePtr4 ((void* (__cdecl* )(Info_Type infoType))0x00419350)
void* __cdecl Info_GetTypePtr4(Info_Type infoType);

// <LegoRR.exe @00419430>
//#define Info_SetOverFlowImageFile ((void (__cdecl* )(const char* filename))0x00419360)
void __cdecl Info_SetOverFlowImageFile(const char* filename);

// <LegoRR.exe @00419450>
//#define Info_SetAutoGameSpeed ((void (__cdecl* )(bool32 autoOn))0x00419380)
void __cdecl Info_SetAutoGameSpeed(bool32 autoOn);

// <LegoRR.exe @00419470>
//#define Info_SetTypeChangeGameSpeed ((void (__cdecl* )(Info_Type infoType, bool32 changeSpeedOn))0x004193a0)
void __cdecl Info_SetTypeChangeGameSpeed(Info_Type infoType, bool32 changeSpeedOn);

// <LegoRR.exe @004194b0>
//#define Info_SetTypeText ((void (__cdecl* )(Info_Type infoType, const char* text))0x004193e0)
void __cdecl Info_SetTypeText(Info_Type infoType, const char* text);

// <LegoRR.exe @004194f0>
//#define Info_SetTypeFlag_20000 ((void (__cdecl* )(Info_Type infoType, bool32 setFlag20000))0x00419420)
void __cdecl Info_SetTypeFlag_20000(Info_Type infoType, bool32 setFlag20000);

// <LegoRR.exe @00419530>
//#define Info_SetText_internal ((void (__cdecl* )(const char* text, char** pInfoText))0x00419460)
void __cdecl Info_SetText_internal(const char* text, char** pInfoText);
// <LegoRR.exe @00419650>
//#define Info_SetTypeImageFile ((void (__cdecl* )(Info_Type infoType, const char* filename))0x00419580)
void __cdecl Info_SetTypeImageFile(Info_Type infoType, const char* filename);

// <LegoRR.exe @00419680>
//#define Info_SetTypeSFX ((void (__cdecl* )(Info_Type infoType, SFX_ID sfxID))0x004195b0)
void __cdecl Info_SetTypeSFX(Info_Type infoType, SFX_ID sfxID);

// <LegoRR.exe @004196a0>
//#define Info_EnumerateMessageInstances ((bool32 (__cdecl* )(sint32 handle, InfoEnumerateCallback callback, void* data))0x004195d0)
bool32 __cdecl Info_EnumerateMessageInstances(sint32 handle, InfoEnumerateCallback callback, void* data);

// <LegoRR.exe @004196f0>
//#define Info_AddMessageInstance ((void (__cdecl* )(sint32 handle, InfoMessageInstance* instance))0x00419620)
void __cdecl Info_AddMessageInstance(sint32 handle, InfoMessageInstance* instance);

// <LegoRR.exe @00419780>
//#define Info_GetMessageInstance ((InfoMessageInstance* (__cdecl* )(sint32 handle, sint32 instanceIndex))0x004196b0)
InfoMessageInstance* __cdecl Info_GetMessageInstance(sint32 handle, sint32 instanceIndex);

// <LegoRR.exe @004197b0>
//#define Info_RemoveMessageInstance ((InfoMessageInstance* (__cdecl* )(sint32 handle, sint32 instanceIndex))0x004196e0)
InfoMessageInstance* __cdecl Info_RemoveMessageInstance(sint32 handle, sint32 instanceIndex);

// Finds the index of the InfoMessageInstance that references the specified object.
// DATA: SearchInfoObject_8*
// <LegoRR.exe @00419810>
//#define Info_Callback_FindObjectReference ((bool32 (__cdecl* )(InfoMessageInstance* instance, void* search))0x00419740)
bool32 __cdecl Info_Callback_FindObjectReference(InfoMessageInstance* instance, void* search);

// Removes all info messages referencing the specified object.
// <LegoRR.exe @00419830>
//#define Info_RemoveObjectReferences ((void (__cdecl* )(LegoObject* liveObj))0x00419760)
void __cdecl Info_RemoveObjectReferences(LegoObject* liveObj);

// DATA: SearchInfoBlockPos_8*
// <LegoRR.exe @004198c0>
//#define Info_Callback_FindBlockPos ((bool32 (__cdecl* )(InfoMessageInstance* infoInstance, void* search))0x004197f0)
bool32 __cdecl Info_Callback_FindBlockPos(InfoMessageInstance* infoInstance, void* search);

// <LegoRR.exe @004198f0>
//#define Info_RemoveAllAtBlockPos ((void (__cdecl* )(const Point2I* blockPos))0x00419820)
void __cdecl Info_RemoveAllAtBlockPos(const Point2I* blockPos);

// DATA: SearchInfoObjectBlockPos_8*
// <LegoRR.exe @004199a0>
//#define Info_Callback_FindObjectAndBlockPos ((bool32 (__cdecl* )(InfoMessageInstance* instance, void* search))0x004198d0)
bool32 __cdecl Info_Callback_FindObjectAndBlockPos(InfoMessageInstance* instance, void* search);

// <LegoRR.exe @004199f0>
//#define Info_HasTypeAtObjectOrBlockPos ((bool32 (__cdecl* )(Info_Type infoType, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos))0x00419920)
bool32 __cdecl Info_HasTypeAtObjectOrBlockPos(Info_Type infoType, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos);

// <LegoRR.exe @00419a80>
//#define Info_CreateInstance ((InfoMessageInstance* (__cdecl* )(OPTIONAL const Point2I* blockPos, OPTIONAL LegoObject* liveObj, OPTIONAL const char* text))0x004199b0)
InfoMessageInstance* __cdecl Info_CreateInstance(OPTIONAL const Point2I* blockPos, OPTIONAL LegoObject* liveObj, OPTIONAL const char* text);

// <LegoRR.exe @00419ae0>
//#define Info_SetFlag4 ((void (__cdecl* )(bool32 state))0x00419a10)
void __cdecl Info_SetFlag4(bool32 state);

// <LegoRR.exe @00419b00>
//#define Info_HasTypeText ((bool32 (__cdecl* )(Info_Type infoType))0x00419a30)
bool32 __cdecl Info_HasTypeText(Info_Type infoType);

// <LegoRR.exe @00419b20>
//#define Info_FindExistingMessageType ((sint32 (__cdecl* )(Info_Type infoType))0x00419a50)
sint32 __cdecl Info_FindExistingMessageType(Info_Type infoType);

// <LegoRR.exe @00419b50>
//#define Info_GetMessageStackTopY ((real32 (__cdecl* )(void))0x00419a80)
real32 __cdecl Info_GetMessageStackTopY(void);

// <LegoRR.exe @00419b80>
//#define Info_Send ((void (__cdecl* )(Info_Type infoType, OPTIONAL const char* opt_text, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos))0x00419ab0)
void __cdecl Info_Send(Info_Type infoType, OPTIONAL const char* opt_text, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos);
// <LegoRR.exe @00419da0>
//#define Info_GotoFirst ((void (__cdecl* )(void))0x00419cd0)
void __cdecl Info_GotoFirst(void);

// <LegoRR.exe @00419de0>
//#define Info_UpdateMessage ((void (__cdecl* )(uint32 handle))0x00419d10)
void __cdecl Info_UpdateMessage(uint32 handle);

// <LegoRR.exe @00419e60>
//#define Info_PopFirstMessage ((void (__cdecl* )(void))0x00419d90)
void __cdecl Info_PopFirstMessage(void);

// <LegoRR.exe @00419e80>
//#define Info_RemoveMessage ((void (__cdecl* )(uint32 handle))0x00419db0)
void __cdecl Info_RemoveMessage(uint32 handle);

// <LegoRR.exe @00419f10>
//#define Info_ClearAllMessages ((void (__cdecl* )(void))0x00419e40)
void __cdecl Info_ClearAllMessages(void);

// <LegoRR.exe @00419f30>
//#define Info_Draw ((void (__cdecl* )(real32 elapsedAbs))0x00419e60)
void __cdecl Info_Draw(real32 elapsedAbs);
// <LegoRR.exe @0041a080>
//#define Info_DrawPanel ((void (__cdecl* )(real32 elapsedAbs))0x00419fb0)
void __cdecl Info_DrawPanel(real32 elapsedAbs);
// <LegoRR.exe @0041a1a0>
//#define Info_HandleMouse ((bool32 (__cdecl* )(sint32 mouseX, sint32 mouseY, bool32 leftReleased))0x0041a0d0)
bool32 __cdecl Info_HandleMouse(sint32 mouseX, sint32 mouseY, bool32 leftReleased);

// <LegoRR.exe @0041a250>
//#define Info_UpdateTextScrollRange ((void (__cdecl* )(void))0x0041a180)
void __cdecl Info_UpdateTextScrollRange(void);

// <LegoRR.exe @0041a290>
//#define Info_UpdateInt6EC_FromScrollInfo ((void (__cdecl* )(void))0x0041a1c0)
void __cdecl Info_UpdateInt6EC_FromScrollInfo(void);

// <LegoRR.exe @0041a2c0>
//#define Info_UpdateTimers ((void (__cdecl* )(real32 elapsed))0x0041a1f0)
void __cdecl Info_UpdateTimers(real32 elapsed);

#pragma endregion

}
