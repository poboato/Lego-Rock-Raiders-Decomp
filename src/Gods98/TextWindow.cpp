// TextWindow.cpp : 
//

#include "Memory.h"
#include "Fonts.h"

#include "TextWindow.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004850f0>
Gods98::TextWindow* __cdecl Gods98::TextWindow_Create(Font* font, const Area2F* size, uint32 bufferSize)
{

	TextWindow* window;

	if (window = (TextWindow *)Mem_Alloc(sizeof(TextWindow))) {
		std::memset(window, 0, sizeof(TextWindow));
		window->font = font;
		window->windowSize = *size;
		window->windowBuffer = (char*)Mem_Alloc(bufferSize);
		window->windowBufferSize = bufferSize;
		TextWindow_EnableCentering(window, true);
	}

	return window;
}

// <LegoRR.exe @00485160>
void __cdecl Gods98::TextWindow_EnableCentering(TextWindow* window, bool32 enable)
{

	if (enable) window->flags |= TextWindowFlags::TEXTWINDOW_FLAG_CENTERED;
	else window->flags &= ~TextWindowFlags::TEXTWINDOW_FLAG_CENTERED;
}

// <LegoRR.exe @00485190>
void __cdecl Gods98::TextWindow_Remove(TextWindow* window)
{

	Mem_Free(window->windowBuffer);
	Mem_Free(window);
}

// <LegoRR.exe @004851b0>
void __cdecl Gods98::TextWindow_ChangePosition(TextWindow* window, sint32 xPos, sint32 yPos)
{

	window->windowSize.x = (real32)xPos;
	window->windowSize.y = (real32)yPos;
}

// <LegoRR.exe @004851d0>
void __cdecl Gods98::TextWindow_ChangeSize(TextWindow* window, uint32 width, uint32 height)
{

	window->windowSize.width = (real32)width;
	window->windowSize.height = (real32)height;
}

// <LegoRR.exe @00485210>
void __cdecl Gods98::TextWindow_PagePrintF(TextWindow* window, uint32 page, const char* msg, ...)
{

	std::va_list args;
	va_start(args, msg);
	TextWindow_VPrintF(window, page, msg, args);
	va_end(args);
}

// <LegoRR.exe @00485230>
void __cdecl Gods98::TextWindow_PrintF(TextWindow* window, const char* msg, ...)
{

	std::va_list args;
	va_start(args, msg);
	TextWindow_VPrintF(window, 0, msg, args);
	va_end(args);
}

// <LegoRR.exe @00485250>

void __cdecl Gods98::TextWindow_VPrintF(TextWindow* window, uint32 page, const char* msg, std::va_list args)
{

	char line[TEXTWINDOW_MAXSTRINGLEN];
	uint32 count, loop, onPage = 0;

	count = std::vsprintf(line, msg, args);

	for (loop=0 ; loop<count ; loop++) {
		if (onPage == page) break;
		if (line[loop] == '\a') onPage++;
	}
	if (loop == count) return;			// Couldn't find the page...

	for ( ; loop<count ; loop++){
		uint32 end = window->windowBufferEnd;
		char* buf = window->windowBuffer;
		buf[end] = line[loop];
		window->windowBufferEnd++;
		if (window->windowBufferEnd == window->windowBufferSize) {
			window->windowBufferEnd = 0;
			window->flags |= TextWindowFlags::TEXTWINDOW_FLAG_WINDOWWRAPPED;
		}
	}
}

// <LegoRR.exe @00485300>
void __cdecl Gods98::TextWindow_PrintFOverlay(TextWindow* window, bool32 oneFrame, const char* msg, ...)
{

	char line[TEXTWINDOW_MAXSTRINGLEN];
	uint32 count;
	std::va_list args;

	va_start(args, msg);
	count = std::vsprintf(line, msg, args);
	va_end(args);

/*	if( window->secondaryBuffer )
		Mem_Free( window->secondaryBuffer );
	window->secondaryBuffer = Mem_Alloc( (sizeof(char)*count) + 1 );
*/
	std::strcpy( window->secondaryBuffer, line );

	if( oneFrame )
		window->displayDelay = 0;
	else
		window->displayDelay = TEXTWINDOW_DISPLAYDELAY;

	window->flags |= TextWindowFlags::TEXTWINDOW_FLAG_OVERLAY;

}

// <LegoRR.exe @00485390>
bool32 __cdecl Gods98::TextWindow_Update(TextWindow* window, uint32 posFromEnd, real32 time, OUT sint32* lpLowestPoint)
{

	// Stock body (older Gods98): inline CRT isspace, float width test without word splitting,
	// no caret (203) handling.
	uint32 loop, firstLine = 0, sub;
	sint32 currWidth = 0, currHeight;
	sint32 over, maxOver;
	char c;
	uint32 charWidth, wordWidth = 0;
	uint32 lineWidthList[TEXTWINDOW_MAXLINES];

	if (lpLowestPoint) *lpLowestPoint = 0;

	// The volatile read keeps VC5 from folding the single-use temp back into the division: stock finishes the
	// __ftol conversion before loading window->font (otherwise font is hoisted into ebp and every register shifts).
	sub = (uint32) *(volatile real32*)&window->windowSize.height;
	window->maxLines = sub / window->font->fontHeight;

	if (!(window->flags & TextWindowFlags::TEXTWINDOW_FLAG_OVERLAY)) {

		maxOver = window->windowBufferSize;

		if (window->flags & TextWindowFlags::TEXTWINDOW_FLAG_WINDOWWRAPPED) {
			for (loop = 0; loop < window->usedLines; loop++) {
				over = window->lineList[loop] - window->windowBufferEnd;
				if (over > 0 && over < maxOver) {
					firstLine = window->lineList[loop];
					maxOver = over;
				}
			}
		}

		window->usedLines = 0;
		window->lineList[window->usedLines++] = loop = firstLine;

		while (loop != window->windowBufferEnd) {
			c = window->windowBuffer[loop];

			if (c == '\a') {
				break;
			} else if (c == '\n') {
				window->lineList[window->usedLines] = loop + 1;
				lineWidthList[window->usedLines-1] = currWidth;
				window->usedLines++;
				currWidth = 0;
				wordWidth = 0;
			} else {
				if (legacy::g_pcharwidth > 1 ? _isctype((uint8)c, 0x8) : ((uint8)legacy::g_pctype[(uint8)c] & 0x8)) { // isspace() as the CRT macro expands it
					wordWidth = 0;
					window->lineList[window->usedLines] = loop + 1;
					lineWidthList[window->usedLines-1] = currWidth;
				}
				charWidth = Font_GetCharWidth(window->font, c);
				currWidth += charWidth;
				wordWidth += charWidth;
				if (currWidth > window->windowSize.width) {
					currWidth = wordWidth;
					window->usedLines++;
				}
			}

			if (++loop >= window->windowBufferSize) loop = 0;
		}

		window->lineList[window->usedLines] = loop;
		lineWidthList[window->usedLines-1] = currWidth;

		if ((window->usedLines - window->maxLines + 1) > 0) posFromEnd = posFromEnd % (window->usedLines - window->maxLines + 1);
		else posFromEnd = 0;

		for (loop = 0; loop < window->usedLines; loop++) {

			currWidth = (sint32) window->windowSize.x;

			if (window->flags & TextWindowFlags::TEXTWINDOW_FLAG_CENTERED) {
				currWidth += (sint32) ((window->windowSize.width - lineWidthList[loop]) / 2);
			}

			if (window->usedLines > window->maxLines &&
				loop >= window->usedLines - window->maxLines - posFromEnd &&
				loop < window->usedLines - posFromEnd) {

				currHeight = (sint32) window->windowSize.y + ((loop - (window->usedLines - window->maxLines - posFromEnd)) * window->font->fontHeight);
			} else if (window->usedLines <= window->maxLines) {
				currHeight = (sint32) window->windowSize.y + (loop * window->font->fontHeight);
			} else currHeight = 0;

			if (lpLowestPoint) {
				if (currHeight > *lpLowestPoint) *lpLowestPoint = currHeight;
			}

			if (currHeight) {
				sub = window->lineList[loop];
				while (sub != window->lineList[loop+1]) {
					currWidth += Font_OutputChar(window->font, currWidth, currHeight, window->windowBuffer[sub], true);
					if (++sub == (window->windowBufferSize+1)) sub = 0;
				}
			}
		}

		if (lpLowestPoint) *lpLowestPoint += window->font->fontHeight;

		return false;

	} else return TextWindow_UpdateOverlay(window, time, lpLowestPoint);

}

// <LegoRR.exe @00485710>

bool32 __cdecl Gods98::TextWindow_UpdateOverlay(TextWindow* window, real32 time, OUT sint32* lpLowestPoint)
{

	uint32 sub, loop = 0, usedLines = 0;
	uint32 lineList[TEXTWINDOW_MAXLINES]; // (shouldn't never overrun, don't init?)
	char c;
	sint32 currWidth = 0, currHeight;
	uint32 charWidth, wordWidth = 0;
	bool32 overRun = false;
	uint32 lineWidthList[TEXTWINDOW_MAXLINES]; // (shouldn't never overrun, don't init?)

	lineList[usedLines++] = loop;

	while ( (c = window->secondaryBuffer[loop]) != '\0' ) {

		if (c == '\n') {
			lineWidthList[usedLines-1] = currWidth;
			lineList[usedLines] = loop + 1;
			usedLines++;
			currWidth = 0;
			wordWidth = 0;
		} else {
			if (legacy::g_pcharwidth > 1 ? _isctype((uchar8)c, 0x8) : ((uint8)legacy::g_pctype[(uchar8)c] & 0x8)) { // isspace() as the CRT macro expands it
				lineWidthList[usedLines-1] = currWidth;
				lineList[usedLines] = loop + 1;
				wordWidth = 0;
			}
			charWidth = Font_GetCharWidth(window->font, c);
			currWidth += charWidth;
			wordWidth += charWidth;
			if (currWidth > window->windowSize.width) {
				currWidth = wordWidth;
				usedLines++;
			}
		}

		loop++;

	}

	lineWidthList[usedLines-1] = currWidth;
	lineList[usedLines] = loop;

	for (loop=0 ; loop<usedLines ; loop++){

		currWidth = (sint32) window->windowSize.x;
		if (window->flags & TextWindowFlags::TEXTWINDOW_FLAG_CENTERED) {
			currWidth += (sint32) ((window->windowSize.width - lineWidthList[loop]) / 2);
		}

		if (usedLines > window->maxLines && 
			loop >= usedLines - window->maxLines &&
			loop < usedLines )
		{
			currHeight = (sint32) window->windowSize.y + ((loop - (usedLines - window->maxLines)) * window->font->fontHeight);
			overRun = true;
		}
		else if (usedLines <= window->maxLines)
			currHeight = (sint32) window->windowSize.y + (loop * window->font->fontHeight);
		else currHeight = 0;

		if( lpLowestPoint )
		{
			if( currHeight > *lpLowestPoint )
				*lpLowestPoint = currHeight;
		}

		if (currHeight) {
		
			sub = lineList[loop];
			while (sub != lineList[loop+1]) {
				c = window->secondaryBuffer[sub++];
				currWidth += Font_OutputChar(window->font, currWidth, currHeight, c, true);
			}

		}

	}

	if( (window->displayDelay -= time) < 0 )
		window->flags &= ~TextWindowFlags::TEXTWINDOW_FLAG_OVERLAY;

	return overRun;
}

// <LegoRR.exe @004859b0>
void __cdecl Gods98::TextWindow_Clear(TextWindow* window)
{

	std::memset(window->windowBuffer, 0, window->windowBufferSize);
	std::memset(window->secondaryBuffer, 0, sizeof(window->secondaryBuffer) /*TEXTWINDOW_MAXSTRINGLEN*/);
	window->usedLines = 0;
	window->windowBufferEnd = 0;
	window->flags &= ~TextWindowFlags::TEXTWINDOW_FLAG_WINDOWWRAPPED;
}

// <LegoRR.exe: no separate copy>
void __cdecl Gods98::TextWindow_GetInfo(TextWindow* window, OUT uint32* linesUsed, OUT uint32* linesInWindow)
{

	*linesUsed = window->usedLines;
	*linesInWindow = window->maxLines;
}

#pragma endregion
