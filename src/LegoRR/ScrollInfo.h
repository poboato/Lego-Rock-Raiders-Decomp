// ScrollInfo.h : 
//

#pragma once

#include "GameCommon.h"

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

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct ScrollInfoSubStruct_1c // [LegoRR/ScrollInfo.c|struct:0x1c]
{
	/*00,8*/	Point2F point1;
	/*08,8*/	Point2F point2;
	/*10,4*/	Gods98::Image* image1;
	/*14,4*/	Gods98::Image* image2;
	/*18,4*/	uint32 flags;
	/*1c*/
};
assert_sizeof_at(ScrollInfoSubStruct_1c, 0x1c, 51);

struct ScrollInfoSubStruct_28 // [LegoRR/ScrollInfo.c|struct:0x28]
{
	/*00,8*/	Point2F point1;
	/*08,8*/	Point2F point2;
	/*10,4*/	real32 field_10; // Slider image x offset from point1.
	/*14,4*/	real32 field_14; // Slider image y offset from point1.
	/*18,4*/	Gods98::Image* image;
	/*1c,4*/	sint32 intM1_1c; // Maximum slider position (number of positions - 1), compared unsigned.
	/*20,4*/	sint32 int_20; // Current slider position, compared unsigned.
	/*24,4*/	bool32 bool_24; // Slider image offset needs recalculating.
	/*28*/
};
assert_sizeof_at(ScrollInfoSubStruct_28, 0x28, 66);

struct ScrollInfoStruct_20 // [LegoRR/ScrollInfo.c|struct:0x20]
{
	/*00,4*/	Gods98::Image* image;
	/*04,8*/	Point2F pointOrSize;
	/*0c,4*/	ScrollInfoSubStruct_1c* ptr1c_c;
	/*10,4*/	ScrollInfoSubStruct_1c* ptr1c_10;
	/*14,4*/	ScrollInfoSubStruct_28* substruct28;
	/*18,4*/	Panel_Type panelType;
	/*1c,4*/	uint32 flags; // (1 = used, 4 = hasImage)
	/*20*/
};
assert_sizeof_at(ScrollInfoStruct_20, 0x20, 80);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @005013c0>
extern bool32 s_ScrollInfo_BOOL_005023c0;

// <LegoRR.exe: address not established>
extern ScrollInfoStruct_20 g_ScrollInfos[1];



// <LegoRR.exe @00552160>
extern sint32 s_ScrollInfo_HeldControl;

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

// <LegoRR.exe @004636b0>
// Variadic: repeated groups of (filename, index, unkFlags, panelType), terminated by a null filename.
//#define ScrollInfo_Initialise ((void (__cdecl* )(const char* filename, bool32 index, uint32 unkFlags, Panel_Type panelType, ...))0x00463970)
void __cdecl ScrollInfo_Initialise(const char* filename, bool32 index, uint32 unkFlags, Panel_Type panelType, ...);

// <LegoRR.exe @00463730>
//#define ScrollInfo_SetPanelOffset ((void (__cdecl* )(bool32 index, uint32 x_or_width, uint32 y_or_height))0x004639f0)
void __cdecl ScrollInfo_SetPanelOffset(bool32 index, uint32 x_or_width, uint32 y_or_height);

// <LegoRR.exe @00463770>
//#define ScrollInfo_AddStruct1C ((void (__cdecl* )(bool32 index, bool32 use50InsteadOf4c, const Area2F* rect, OPTIONAL const char* filename1, OPTIONAL const char* filename2))0x00463a30)
void __cdecl ScrollInfo_AddStruct1C(bool32 index, bool32 use50InsteadOf4c, const Area2F* rect, OPTIONAL const char* filename1, OPTIONAL const char* filename2);

// <LegoRR.exe @00463810>
//#define ScrollInfo_AddCreateStruct28 ((void (__cdecl* )(bool32 index, Area2F* area, sint32 number, sint32 param_4, const char* filename))0x00463ad0)
void __cdecl ScrollInfo_AddCreateStruct28(bool32 index, Area2F* area, sint32 number, sint32 param_4, const char* filename);

// <LegoRR.exe @004638a0>
//#define ScrollInfo_HandleMouse ((bool32 (__cdecl* )(OUT sint32* out_param_1, uint32 mouseX, uint32 mouseY, bool32 param_4, bool32 param_5))0x00463b60)
bool32 __cdecl ScrollInfo_HandleMouse(OUT sint32* out_param_1, uint32 mouseX, uint32 mouseY, bool32 param_4, bool32 param_5);

// <LegoRR.exe @00463c00>
//#define ScrollInfo_IsMouseOverButton ((bool32 (__cdecl* )(ScrollInfoStruct_20* param_1, ScrollInfoSubStruct_1c* param_2, sint32 mouseX, sint32 mouseY))0x00463ec0)
bool32 __cdecl ScrollInfo_IsMouseOverButton(ScrollInfoStruct_20* param_1, ScrollInfoSubStruct_1c* param_2, sint32 mouseX, sint32 mouseY);

// <LegoRR.exe @00463c90>
//#define ScrollInfo_IsMouseOverSlider ((bool32 (__cdecl* )(ScrollInfoStruct_20* param_1, sint32 mouseX, sint32 mouseY))0x00463f50)
bool32 __cdecl ScrollInfo_IsMouseOverSlider(ScrollInfoStruct_20* param_1, sint32 mouseX, sint32 mouseY);

// <LegoRR.exe @00463d20>
//#define ScrollInfo_Update ((void (__cdecl* )(bool32 index))0x00463fe0)
void __cdecl ScrollInfo_Update(bool32 index);

// <LegoRR.exe @00463e40>
//#define ScrollInfo_MathX_RoundToLL ((sint64 (__cdecl* )(real32 x))0x00464100)
sint64 __cdecl ScrollInfo_MathX_RoundToLL(real32 x);

// <LegoRR.exe @00463ea0>
//#define ScrollInfo_GetSubStruct28_Fields1C_20 ((void (__cdecl* )(bool32 index, OUT sint32* field1c, OUT sint32* field20))0x00464160)
void __cdecl ScrollInfo_GetSubStruct28_Fields1C_20(bool32 index, OUT sint32* field1c, OUT sint32* field20);

// <LegoRR.exe: address not established>
//#define ScrollInfo_SetSubStruct28_Fields1C_20 ((void (__cdecl* )(bool32 index, sint32 field1c, sint32 field20))0x00464190)
void __cdecl ScrollInfo_SetSubStruct28_Fields1C_20(bool32 index, sint32 field1c, sint32 field20);

#pragma endregion

}
