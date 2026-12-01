// Loader.cpp : 
//

#include "Loader.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Files.h"
#include "../Gods98/Main.h"
#include "../Gods98/DirectDraw.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00555e00>
__declspec(selectany) Loader_Globs loaderGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0044db50>
void __cdecl LegoRR::Loader_Initialise(const char* loadScreenName, const char* shutdownScreenName, Gods98::Font* font5HI, const char* profileName, Direction progressDirection, const char* progressBarName, const Area2F* progressWindow, const char* loadingText)
{
	Gods98::File* f;
	char* stringParts[10];
	char buff[256];
	uint32 i;

	std::memset(&loaderGlobs, 0, sizeof(loaderGlobs));
	loaderGlobs.LoadScreen = Gods98::Image_LoadBMPScaled(loadScreenName, 0, 0);
	loaderGlobs.ShutdownScreen = Gods98::Image_LoadBMPScaled(shutdownScreenName, 0, 0);
	loaderGlobs.font = font5HI;
	loaderGlobs.current = nullptr;
	loaderGlobs.ProgressBar = Gods98::Image_LoadBMPScaled(progressBarName, 0, 0);
	loaderGlobs.ProgressWindow.x = progressWindow->x;
	loaderGlobs.ProgressWindow.y = progressWindow->y;
	loaderGlobs.ProgressWindow.width = progressWindow->width;
	loaderGlobs.ProgressWindow.height = progressWindow->height;
	loaderGlobs.ProgressDirection = progressDirection;

	if (loadingText != nullptr) {
		char* s = loaderGlobs.LoadingText = Gods98::Util_StrCpy(loadingText);
		while (*s) {
			if (*s == '_') *s = ' ';
			s++;
		}
		Gods98::noinline(Font_GetStringInfo)(font5HI, &loaderGlobs.LoadingWidth, nullptr, "%s", loadingText);
	}
	else {
		loaderGlobs.LoadingText = nullptr;
	}

	if (profileName != nullptr) f = Gods98::File_Open(profileName, "r");
	else f = nullptr;

	for (i = 0; i < LOADER_MAXSECTIONS; i++) {
		if (f && Gods98::File_GetS(buff, sizeof(buff), f) && Gods98::Util_Tokenise(buff, stringParts, "=") == 2) {
			loaderGlobs.sectionList[i].name = (char*)Gods98::Mem_Alloc(std::strlen(stringParts[0]) + 1);
			std::strcpy(loaderGlobs.sectionList[i].name, stringParts[0]);
			loaderGlobs.sectionList[i].totalSize = std::atoi(stringParts[1]);
			loaderGlobs.sectionList[i].currentSize = 0;
		}
		else {
			loaderGlobs.sectionList[i].name = nullptr;
		}
	}

	if (f != nullptr) {
		Gods98::File_Close(f);
	}
	Gods98::File_SetLoadCallback(Loader_FileLoadCallback, nullptr);
}

// <LegoRR.exe @0044dd40>
void __cdecl LegoRR::Loader_Shutdown(const char* filename)
{
	Gods98::File* f;
	LoaderSection* section;
	uint32 size;

	if (filename != nullptr) {
		f = Gods98::File_Open(filename, "w");
	} else {
		f = nullptr;
	}

	section = loaderGlobs.sectionList;
	do {
		if (section->name != nullptr) {
			size = section->currentSize;
			if (size == 0) {
				size = section->totalSize;
			}
			if (f != nullptr) {
				Gods98::File_PrintF(f, "%s%s%i\n", section->name, "=", size);
			}
			Gods98::Mem_Free(section->name);
		}
		section++;
	} while (section < (LoaderSection*)&loaderGlobs.current);

	if (f != nullptr) {
		Gods98::File_Close(f);
	}
	Gods98::Image_Remove(loaderGlobs.LoadScreen);
	if (loaderGlobs.ShutdownScreen != nullptr) {
		Gods98::Image_Remove(loaderGlobs.ShutdownScreen);
	}
}

// <LegoRR.exe @0044dde0>

void __cdecl LegoRR::Loader_display_loading_bar(const char* section)
{
	int i;
	LoaderSection* cur;
	LoaderSection* empty;
	char* newString;

	if (section != nullptr) {
		empty = nullptr;
		for (i = 0, cur = loaderGlobs.sectionList; cur < (LoaderSection*)&loaderGlobs.current; cur++, i++) {
			if (cur->name != nullptr) {
				if (_stricmp(cur->name, section) == 0) {
					LoaderSection* found = &loaderGlobs.sectionList[i];
					loaderGlobs.current = found;
					found->currentSize = 0;
					break;
				}
			} else {
				empty = cur;
			}
		}

		if (i == LOADER_MAXSECTIONS && empty != nullptr) {
			newString = (char*)Gods98::Mem_Alloc(std::strlen(section) + 1);
			empty->name = newString;
			std::strcpy(newString, section);
			empty->currentSize = 0;
			empty->totalSize = 0;
			loaderGlobs.current = empty;
		}

		loaderGlobs.progressLast = -1.0f;
		loaderGlobs.flags |= LOADER_GLOB_FLAG_ENABLED;
		Loader_FileLoadCallback(nullptr, 0, nullptr);
	}
	else {
		loaderGlobs.flags &= ~LOADER_GLOB_FLAG_ENABLED;
	}
}

// <LegoRR.exe @0044dec0>
void __cdecl LegoRR::Loader_FileLoadCallback(const char* filename, uint32 fileSize, void* data)
{

	// Stock body: percentage from the section sizes only, a temp for the moved bar edge,
	// loading text centred on the progress window. (Stock keeps pct in fileSize's slot.)
	real32 pct, newPos;

	if (loaderGlobs.flags & LOADER_GLOB_FLAG_ENABLED) {
		if (loaderGlobs.current != nullptr) loaderGlobs.current->currentSize += fileSize;
		if (loaderGlobs.current != nullptr && loaderGlobs.current->totalSize != 0) {
			pct = (real32)loaderGlobs.current->currentSize / (real32)loaderGlobs.current->totalSize;
		}
		else pct = 0.0f;

		// The threshold is a local: stock stores pct in both branches above and compares with
		// `fld pct; fcompp` instead of carrying pct on the FPU stack across the join.
		real32 limit = loaderGlobs.progressLast + 0.002f;
		if (pct > limit) {
			// Declared in this block (position, then size): stock's frame is 0x14 because the
			// uint->float temporary of the percentage shares barPosition's slot.
			Point2F barPosition;
			Size2F barSize;
			barPosition.x = loaderGlobs.ProgressWindow.x;
			barPosition.y = loaderGlobs.ProgressWindow.y;
			barSize.width = loaderGlobs.ProgressWindow.width;
			barSize.height = loaderGlobs.ProgressWindow.height;
			Gods98::Image_DisplayScaled(loaderGlobs.LoadScreen, nullptr, nullptr, nullptr);
			if (pct > 1.0f) pct = 1.0f;
			switch (loaderGlobs.ProgressDirection) {
			case DIRECTION_UP:
				newPos = (barSize.height + barPosition.y) - barSize.height * pct;
				barSize.height = (barSize.height + barPosition.y) - newPos;
				barPosition.y = newPos;
				break;
			case DIRECTION_RIGHT:
				barSize.width = barSize.width * pct;
				break;
			case DIRECTION_DOWN:
				barSize.height = barSize.height * pct;
				break;
			case DIRECTION_LEFT:
				newPos = (barSize.width + barPosition.x) - barSize.width * pct;
				barSize.width = (barSize.width + barPosition.x) - newPos;
				barPosition.x = newPos;
				break;
			}
			if (loaderGlobs.ProgressBar != nullptr) {
				Gods98::Image_DisplayScaled(loaderGlobs.ProgressBar, nullptr, &barPosition, (const Point2F*)&barSize);
			}
			if (loaderGlobs.LoadingText != nullptr) {
				Gods98::Font_PrintF(loaderGlobs.font, (sint32)((loaderGlobs.ProgressWindow.width * 0.5f) + loaderGlobs.ProgressWindow.x) - (loaderGlobs.LoadingWidth / 2),
					(sint32)loaderGlobs.ProgressWindow.y - 1, "%s", loaderGlobs.LoadingText);
			}
			Gods98::Main_LoopUpdate(false);
			loaderGlobs.progressLast = pct;
		}
	}

}

// <LegoRR.exe @0044e0a0>
void __cdecl LegoRR::Loader_display_shutdown(void)
{
	//If we have a shutdown screen null it and then bail
	if (loaderGlobs.ShutdownScreen != nullptr) {
		Gods98::Image_DisplayScaled(loaderGlobs.ShutdownScreen, nullptr, nullptr, nullptr);
		Gods98::DirectDraw_Flip();
		return;
	}
	return;
}
#pragma endregion
