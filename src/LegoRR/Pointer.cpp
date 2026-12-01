// Pointers.cpp : 
//

#include "../Gods98/Utils.h"
#include "../Gods98/Graphics.h"

#include "Lego.h"

#include "Pointer.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00500a98>
Pointer_Globs pointerGlobs;
}

// Elapsed time stored during Pointer_Update.
static real32 _pointerDeltaTime = 1.0f;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0045c830>

void __cdecl LegoRR::Pointer_Initialise(void)
{
	Pointer_RegisterName(Pointer_Standard);
	Pointer_RegisterName(Pointer_Blank); // Also used for back of flic pointers.
	Pointer_RegisterName(Pointer_Selected);
	Pointer_RegisterName(Pointer_Drill);
	Pointer_RegisterName(Pointer_CantDrill);
	Pointer_RegisterName(Pointer_Clear);
	Pointer_RegisterName(Pointer_Go);
	Pointer_RegisterName(Pointer_CantGo);
	Pointer_RegisterName(Pointer_Teleport);
	Pointer_RegisterName(Pointer_CantTeleport);
	Pointer_RegisterName(Pointer_Reinforce);
	Pointer_RegisterName(Pointer_CantReinforce);
	Pointer_RegisterName(Pointer_RadarPan);
	Pointer_RegisterName(Pointer_TrackObject);
	Pointer_RegisterName(Pointer_CantZoom);
	Pointer_RegisterName(Pointer_Zoom);
	Pointer_RegisterName(Pointer_Help);
	Pointer_RegisterName(Pointer_CantHelp);
	Pointer_RegisterName(Pointer_PutDown);
	Pointer_RegisterName(Pointer_GetIn);
	Pointer_RegisterName(Pointer_GetOut);
	Pointer_RegisterName(Pointer_TutorialBlockInfo);
	Pointer_RegisterName(Pointer_Okay);
	Pointer_RegisterName(Pointer_NotOkay);
	Pointer_RegisterName(Pointer_CanBuild);
	Pointer_RegisterName(Pointer_CannotBuild);
	Pointer_RegisterName(Pointer_Dynamite);
	Pointer_RegisterName(Pointer_CantDynamite);
	Pointer_RegisterName(Pointer_PickUp);
	Pointer_RegisterName(Pointer_CantPickUp);
	Pointer_RegisterName(Pointer_PickUpOre);
	Pointer_RegisterName(Pointer_LegoManCantDig);
	Pointer_RegisterName(Pointer_VehicleCantDig);
	Pointer_RegisterName(Pointer_LegoManDig);
	Pointer_RegisterName(Pointer_VehicleDig);
	Pointer_RegisterName(Pointer_LegoManCantPickUp);
	Pointer_RegisterName(Pointer_VehicleCantPickUp);
	Pointer_RegisterName(Pointer_LegoManPickUp);
	Pointer_RegisterName(Pointer_VehiclePickUp);
	Pointer_RegisterName(Pointer_LegoManCantGo);
	Pointer_RegisterName(Pointer_VehicleCantGo);
	Pointer_RegisterName(Pointer_LegoManGo);
	Pointer_RegisterName(Pointer_VehicleGo);
	Pointer_RegisterName(Pointer_LegoManClear);
	Pointer_RegisterName(Pointer_VehicleClear);
	Pointer_RegisterName(Pointer_SurfaceType_Immovable);
	Pointer_RegisterName(Pointer_SurfaceType_Hard);
	Pointer_RegisterName(Pointer_SurfaceType_Medium);
	Pointer_RegisterName(Pointer_SurfaceType_Loose);
	Pointer_RegisterName(Pointer_SurfaceType_Soil);
	Pointer_RegisterName(Pointer_SurfaceType_Lava);
	Pointer_RegisterName(Pointer_SurfaceType_Water);
	Pointer_RegisterName(Pointer_SurfaceType_OreSeam);
	Pointer_RegisterName(Pointer_SurfaceType_Lake);
	Pointer_RegisterName(Pointer_SurfaceType_CrystalSeam);
	Pointer_RegisterName(Pointer_SurfaceType_RechargeSeam);
}

// <LegoRR.exe @0045ca70>

void __cdecl LegoRR::Pointer_Load(const Gods98::Config* config)
{
	/// NOTE: config is the first item in the array of pointers!!
	const char* pointerName;
	Pointer_Type pointerType;
	char* argv[10];
	char buff[1024];
	bool32 notReduced;

	while (config != nullptr) {
		pointerName = config->itemName;
		notReduced = true;
		if (pointerName != nullptr) {
			if (std::strlen(pointerName) != 0 && pointerName[0] == '!') {
				if (!(Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCEIMAGES)) {
					pointerName++; // Skip the '!' character to get the real name.
				}
				else {
					notReduced = false;
				}
			}
		}
		if (notReduced && Pointer_GetType(pointerName, &pointerType)) {
			std::sprintf(buff, "%s", config->dataString);
			if (Gods98::Util_Tokenise(buff, argv, ",") == 1) { // <PointerType>    <bmpPath>
				pointerGlobs.images[pointerType].image = Gods98::Image_LoadBMP(argv[0], 0, 0);
				pointerGlobs.imageIsFlic[pointerType] = false;
			}
			else { // <PointerType>    <flicPath>,<xOff>,<yOff>
				Gods98::Flic_Setup(argv[0], &pointerGlobs.images[pointerType].flic,
								   (Gods98::FlicUserFlags)(Gods98::FlicUserFlags::FLICMEMORY|Gods98::FlicUserFlags::FLICLOOPINGON));
				pointerGlobs.imageIsFlic[pointerType] = true;
				pointerGlobs.flicOffsets[pointerType].x = std::atoi(argv[1]);
				pointerGlobs.flicOffsets[pointerType].y = std::atoi(argv[2]);
			}
			if (!pointerGlobs.imageIsFlic[pointerType]) {
				Gods98::Image_SetupTrans(pointerGlobs.images[pointerType].image, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
			}
		}
		config = Gods98::Config_GetNextItem(config);
	}
}

// <LegoRR.exe @0045cbd0>
bool32 __cdecl LegoRR::Pointer_GetType(const char* pointerName, OUT Pointer_Type* pointerType)
{
	for (uint32 i = 0; i < Pointer_Type_Count; i++) {
		if (::_stricmp(pointerGlobs.pointerName[i], pointerName) == 0) {
			*pointerType = static_cast<Pointer_Type>(i);
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @0045cc10>
Gods98::Image_Flic __cdecl LegoRR::Pointer_GetImage(Pointer_Type pointerType)
{
	return pointerGlobs.images[pointerType];
}

// <LegoRR.exe @0045cc20>
void __cdecl LegoRR::Pointer_SetCurrent_IfTimerFinished(Pointer_Type pointerType)
{
	if (pointerGlobs.timer <= 0.0f) {

			pointerGlobs.currType = pointerType;
			// Reset framerate here.
		}

}

// <LegoRR.exe @0045cc40>
void __cdecl LegoRR::Pointer_SetCurrent(Pointer_Type pointerType, real32 timer)
{

		pointerGlobs.currType = pointerType;

	pointerGlobs.timer = timer;
}

// <LegoRR.exe @0045cc60>
LegoRR::Pointer_Type __cdecl LegoRR::Pointer_GetCurrentType(void)
{
	return pointerGlobs.currType;
}

// <LegoRR.exe @0045cc70>

void __cdecl LegoRR::Pointer_DrawPointer(uint32 mouseX, uint32 mouseY)
{
	real32 x = (real32)mouseX;
	real32 y = (real32)mouseY;
	Point2F destPos;
	Area2F destArea;

	destPos.x = x;
	destPos.y = y;
	if (pointerGlobs.imageIsFlic[pointerGlobs.currType] != true) {
		// Draw a BMP image pointer.
		Gods98::Image* image = pointerGlobs.images[pointerGlobs.currType].image;
		if (image == nullptr) {
			image = pointerGlobs.images[Pointer_Standard].image;
		}
		Gods98::Image_DisplayScaled(image, nullptr, &destPos, nullptr);
		return;
	}
	// Draw a FLIC image pointer.
	destArea.x = (real32)pointerGlobs.flicOffsets[pointerGlobs.currType].x + x;
	destArea.y = (real32)pointerGlobs.flicOffsets[pointerGlobs.currType].y + y;
	destArea.width = (real32)Gods98::Flic_GetWidth(pointerGlobs.images[pointerGlobs.currType].flic);
	destArea.height = (real32)Gods98::Flic_GetHeight(pointerGlobs.images[pointerGlobs.currType].flic);
	Gods98::Image_DisplayScaled(pointerGlobs.images[Pointer_Blank].image, nullptr, &destPos, nullptr);
	Gods98::Flic_Animate(pointerGlobs.images[pointerGlobs.currType].flic, &destArea,
						 !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE), true);
}

// <LegoRR.exe @0045cd90>
void __cdecl LegoRR::Pointer_Update(real32 elapsedReal)
{
	if (pointerGlobs.timer > 0.0f) {
		pointerGlobs.timer -= elapsedReal;
	}

}

#pragma endregion
