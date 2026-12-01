// Credits.cpp : 
//

#include "../Gods98/Files.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/Fonts.h"
#include "../Gods98/Input.h"
#include "../Gods98/Keys.h"
#include "../Gods98/Animation.h"
#include "../Gods98/Main.h"

#include "SFX.h"
#include "Credits.h"
VC5_SYMPAD_Y(128, 8999); VC5_SYMPAD_Y(128, 58999); VC5_SYMPAD_Y(128, 108999); VC5_SYMPAD_Y(128, 158999); VC5_SYMPAD_Y(128, 208999); VC5_SYMPAD_Y(128, 258999); VC5_SYMPAD_Y(122, 308999);

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// The order of the two Animation_Get* calls in Credits_Play depends on VC5's symbol counter: with
// 2 or 3 pad symbols (mod 4) here Animation_GetLength is called first, as in the disc executable.
VC5_SYMPAD_Y(2, 25);
// <LegoRR.exe @0040a0c0>
void __cdecl LegoRR::Credits_Play(const char* textFile, Gods98::Font* font, const char* aviFile)
{

	// Stock body: realloc + manual terminator, no Animation_IsOk guard on the update calls,
	// fixed 33ms scroll step with catch-up, ::Sleep(10) when no video, no debug keys.
	uint32 scrollY = 0;
	bool32 finished = false;
	sint32 lineCount = 0;
	uint32 timeLast = ::timeGetTime();
	Rect2I animDestRect = { 0, 0, Gods98::appWidth(), Gods98::appHeight() };
	bool32 mslbLast = false;
	uint32 lineHeight = Gods98::Font_GetHeight(font);
	sint32 linesPerScreen = (Gods98::appHeight() / lineHeight) + 1;
	sint32 appCenterX = (sint32)Gods98::appWidth() / 2;
	char cconvBuff[1024];
	char* text;
	uint32 fileSize;
	Gods98::Animation_t* anim;
	char** lines;
	sint32 lineStart, i;

	std::sprintf(cconvBuff, "%s.cconv", textFile);
	text = (char*)Gods98::File_LoadBinary(cconvBuff, &fileSize);
	if (text == nullptr) text = (char*)Gods98::File_LoadBinary(textFile, &fileSize);
	if (text != nullptr) {

		text = (char*)Gods98::Mem_ReAlloc(text, fileSize + 4);
		text[fileSize] = '\0';
		anim = Gods98::Animation_Load(aviFile);

		for (i = 1; i < (sint32)fileSize; i++) {
			if (text[i - 1] == '\r' && text[i] == '\n') lineCount++;
		}
		lineCount++;

		lines = (char**)Gods98::Mem_Alloc(lineCount * 4);
		Gods98::Util_Tokenise(text, lines, "\r\n");
		lineStart = -linesPerScreen;

		do {
			if (Gods98::Input_AnyKeyPressed() || (!Gods98::mslb() && mslbLast)) finished = true;
			mslbLast = Gods98::mslb();

			Gods98::Animation_Update(anim);
			// Written time-first: with the pad above this gives stock's `cmp eax, ebp / jb` (time in eax, length in ebp).
			if (Gods98::Animation_GetTime(anim) >= Gods98::Animation_GetLength(anim)) Gods98::Animation_SetTime(anim, 0);
			Gods98::Animation_BlitToBackBuffer(anim, &animDestRect);

			if (::timeGetTime() - timeLast > 33) {
				if (++scrollY == lineHeight) {
					scrollY = 0;
					if (lineStart++ == lineCount) lineStart = -linesPerScreen;
				}
				timeLast += 33;
				if (timeLast < ::timeGetTime()) timeLast = ::timeGetTime();
			}

			for (i = lineStart; i < lineCount; i++) {
				if (i - lineStart > linesPerScreen) break;
				if (i >= 0) {
					sint32 lineWidth = Gods98::noinline(Font_GetStringWidth)(font, "%s", lines[i]);
					Gods98::Font_PrintF(font, appCenterX - (lineWidth / 2), (i * lineHeight - lineStart * lineHeight) - scrollY, "%s", lines[i]);
				}
			}

			SFX_Update(1.0f);
			if (Gods98::Animation_IsOk(anim)) {
				Gods98::Main_LoopUpdate(false);
			}
			else {
				Gods98::Main_LoopUpdate(true);
				::Sleep(10);
			}
		} while (!finished);

		if (anim) Gods98::Animation_Free(anim);
		Gods98::Mem_Free(lines);
		Gods98::Mem_Free(text);
	}

}

#pragma endregion
