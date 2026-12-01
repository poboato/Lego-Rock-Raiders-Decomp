// Encyclopedia.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Files.h"

#include "Debug.h"
#include "Lego.h"
#include "LegoObject.h"
#include "Panels.h"

#include "Encyclopedia.h"

// Currently there is no native way to enable encyclopedia mode. However this code can be used for testing.
// For example, toggling the mode can be hooked up to the NoNERPs shortcut.
// // Toggle off
// if (panelGlobs.panelTable[Panel_Encyclopedia].flags & PANEL_FLAG_OPEN) {
// 	Panel_ToggleOpenClosed(Panel_Encyclopedia);
// 	Encyclopedia_ClearSelection();
// 	Interface_BackToMain();
// }
// // Toggle on
// if (panelGlobs.panelTable[Panel_Encyclopedia].flags & PANEL_FLAG_CLOSED) {
// 	Interface_OpenMenu(Interface_Menu_Encyclopedia, nullptr);
// }

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004c7e88>
__declspec(selectany) Encyclopedia_Globs encyclopediaGlobs = { 0 };
}


static Gods98::File* _processedOreFile = nullptr;
static Gods98::File* _electricFenceFile = nullptr;
static Gods98::File* _barrierFile = nullptr;
static Gods98::File* _dynamiteFile = nullptr;
static Gods98::File* _oohScaryFile = nullptr;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

#define Encyclopedia_ID(name) Config_ID(gameName, "Encyclopedia", name)

#define Encyclopedia_GetFileName(buffer, name) buffer = Gods98::Config_GetTempStringValue(config, Encyclopedia_ID(name))
// Testing macro to avoid modifying Lego.cfg.
//#define Encyclopedia_GetFileName(buffer, name) std::sprintf(buffer, "Information\\Encyclopaedia\\%s.epb", name)

// <LegoRR.exe @0040e490>

void __cdecl LegoRR::Encyclopedia_Initialise(const Gods98::Config* config, const char* gameName)
{
	const char* fileName;
	uint32 i;

	encyclopediaGlobs.vehicleFiles = (Gods98::File**)Gods98::Mem_Alloc(legoGlobs.vehicleCount * sizeof(Gods98::File*));
	std::memset(encyclopediaGlobs.vehicleFiles, 0, legoGlobs.vehicleCount * sizeof(Gods98::File*));
	for (i = 0; i < legoGlobs.vehicleCount; i++) {
		fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", legoGlobs.vehicleName[i], 0));
		if (fileName != nullptr) encyclopediaGlobs.vehicleFiles[i] = Gods98::File_Open(fileName, "r");
	}

	encyclopediaGlobs.minifigureFiles = (Gods98::File**)Gods98::Mem_Alloc(legoGlobs.miniFigureCount * sizeof(Gods98::File*));
	std::memset(encyclopediaGlobs.minifigureFiles, 0, legoGlobs.miniFigureCount * sizeof(Gods98::File*));
	for (i = 0; i < legoGlobs.miniFigureCount; i++) {
		fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", legoGlobs.miniFigureName[i], 0));
		if (fileName != nullptr) encyclopediaGlobs.minifigureFiles[i] = Gods98::File_Open(fileName, "r");
	}

	encyclopediaGlobs.rockmonsterFiles = (Gods98::File**)Gods98::Mem_Alloc(legoGlobs.rockMonsterCount * sizeof(Gods98::File*));
	std::memset(encyclopediaGlobs.rockmonsterFiles, 0, legoGlobs.rockMonsterCount * sizeof(Gods98::File*));
	for (i = 0; i < legoGlobs.rockMonsterCount; i++) {
		fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", legoGlobs.rockMonsterName[i], 0));
		if (fileName != nullptr) encyclopediaGlobs.rockmonsterFiles[i] = Gods98::File_Open(fileName, "r");
	}

	encyclopediaGlobs.buildingFiles = (Gods98::File**)Gods98::Mem_Alloc(legoGlobs.buildingCount * sizeof(Gods98::File*));
	std::memset(encyclopediaGlobs.buildingFiles, 0, legoGlobs.buildingCount * sizeof(Gods98::File*));
	for (i = 0; i < legoGlobs.buildingCount; i++) {
		fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", legoGlobs.buildingName[i], 0));
		if (fileName != nullptr) encyclopediaGlobs.buildingFiles[i] = Gods98::File_Open(fileName, "r");
	}

	fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", "PowerCrystal", 0));
	if (fileName != nullptr) encyclopediaGlobs.powercrystalFile = Gods98::File_Open(fileName, "r");

	fileName = Gods98::Config_GetTempStringValue(config, Gods98::Config_BuildStringID(gameName, "Encyclopedia", "Ore", 0));
	if (fileName != nullptr) encyclopediaGlobs.oreFile = Gods98::File_Open(fileName, "r");
}

// <LegoRR.exe @0040e700>

void __cdecl LegoRR::Encyclopedia_SelectObject(LegoObject* liveObj)
{
	LegoObject_Type objType;
	LegoObject_ID objID;
	Gods98::File* file;
	LegoObject_GetTypeAndID(liveObj, &objType, &objID);

	switch (objType) {
	case LegoObject_Vehicle:
		file = encyclopediaGlobs.vehicleFiles[objID];
		break;
	case LegoObject_MiniFigure:
		file = encyclopediaGlobs.minifigureFiles[objID];
		break;
	case LegoObject_RockMonster:
		file = encyclopediaGlobs.rockmonsterFiles[objID];
		break;
	case LegoObject_Building:
		file = encyclopediaGlobs.buildingFiles[objID];
		break;
	default:
		encyclopediaGlobs.currentObjFile = nullptr;
		encyclopediaGlobs.flags &= ~ENCYCLOPEDIA_GLOB_FLAG_ACTIVE;
		return;
	case LegoObject_PowerCrystal:
		file = encyclopediaGlobs.powercrystalFile;
		break;
	case LegoObject_Ore:
		file = encyclopediaGlobs.oreFile;
	}

	encyclopediaGlobs.flags |= ENCYCLOPEDIA_GLOB_FLAG_ACTIVE;
	encyclopediaGlobs.flags |= ENCYCLOPEDIA_GLOB_FLAG_NEEDSTEXT;
	encyclopediaGlobs.currentObj = liveObj;
	encyclopediaGlobs.currentObjFile = file;
	Panel_TextWindow_Clear(panelGlobs.encyclopediaTextWnd);
}

// <LegoRR.exe @0040e7e0>
void __cdecl LegoRR::Encyclopedia_ClearSelection(void)
{
	encyclopediaGlobs.flags &= ~ENCYCLOPEDIA_GLOB_FLAG_ACTIVE;
}

// <LegoRR.exe @0040e7f0>
void __cdecl LegoRR::Encyclopedia_Update(real32 elapsedAbs)
{
	if ((encyclopediaGlobs.flags & ENCYCLOPEDIA_GLOB_FLAG_ACTIVE) && !Panel_IsFullyClosed(Panel_Encyclopedia)) {

		if (encyclopediaGlobs.flags & ENCYCLOPEDIA_GLOB_FLAG_NEEDSTEXT) {
			if (!(encyclopediaGlobs.currentObjFile == nullptr)) {
				Gods98::File_Seek(encyclopediaGlobs.currentObjFile, 0, Gods98::SeekOrigin::Set);

				/// SANITY: Extra buffer size for encylopedia lines.
				char buff[512];

				char* str = Gods98::File_GetS(buff, sizeof(buff), encyclopediaGlobs.currentObjFile);
				while (str != nullptr) {
					Panel_TextWindow_PrintF(panelGlobs.encyclopediaTextWnd, "%s", buff);
					str = Gods98::File_GetS(buff, sizeof(buff), encyclopediaGlobs.currentObjFile);
				}
			} else {
				Panel_TextWindow_PrintF(panelGlobs.encyclopediaTextWnd, "Object has no encyclopedia file.");
			}
			encyclopediaGlobs.flags &= ~ENCYCLOPEDIA_GLOB_FLAG_NEEDSTEXT; // Object text has been assigned.
		}

		Panel_TextWindow_Update(panelGlobs.encyclopediaTextWnd, 0, elapsedAbs);
	}
}

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @0040e8d0>
void __cdecl LegoRR::Encyclopedia_DrawSelectBox(Gods98::Viewport* viewMain)
{
	if ((encyclopediaGlobs.flags & ENCYCLOPEDIA_GLOB_FLAG_ACTIVE) &&
		(panelGlobs.panelTable[Panel_Encyclopedia].flags & PANEL_FLAG_OPEN) &&
		encyclopediaGlobs.currentObj != nullptr)
	{
		Lego_DrawObjectSelectionBox(encyclopediaGlobs.currentObj, viewMain, 0.0f, 1.0f, 0.0f); // green
	}
}

// Removes the current encyclopedia object if it matches the specified object.
// <LegoRR.exe @0040e910>
void __cdecl LegoRR::Encyclopedia_RemoveCurrentReference(LegoObject* liveObj)
{
	if (encyclopediaGlobs.currentObj == liveObj) {
		encyclopediaGlobs.currentObj = nullptr;
	}
}

#pragma endregion
