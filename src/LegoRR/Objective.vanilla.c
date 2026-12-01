/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* vcmatch-c @004577a0 */
#include "vanilla_c.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
// <LegoRR.exe @004574e0>
void __cdecl Objective_LoadObjectiveText(void* config, char* gameName, char* levelName, void* level, char* filename)
{
	struct OT_Area { real32 x; real32 y; real32 width; real32 height; };
	struct OT_Lego_Globs { char _pad0[0x4 - 0x0]; char * gameName; char _pad1[0x74 - 0x8]; void * fontBriefingLo; void * fontBriefingHi; char _pad2[0xf00 - 0x7c]; };
	struct OT_Objective_Globs { char _pad0[0x4 - 0x0]; void * file; char filename[128]; char * messages[4]; char _pad1[0x218 - 0x98]; uint32 currentPages[4]; uint32 currentPageStates[4]; uint32 pageCounts[4]; void * textWindows[4]; void * briefingTitleTextWindow; void * completedTitleTextWindow; void * failedTitleTextWindow; void * beginTextWindow; char _pad2[0x26c - 0x268]; bool32 hasBeginText; char _pad3[0x28c - 0x270]; };
	struct OT_Lego_Level { char _pad0[0xc0]; real32 px; real32 py; };
	extern struct OT_Objective_Globs objectiveGlobs;
	extern struct OT_Lego_Globs legoGlobs;
	extern void __cdecl TextWindow_Remove(void * window);
	extern void* __cdecl TextWindow_Create(void * font, void * size, uint32 bufferSize);
	extern void* __cdecl File_Open(char * fName, char * mode);
	extern void* __cdecl Util_StrCpy(char * str);
	extern void* __cdecl Config_GetTempStringValue(void * root, char * stringID);
	extern uint32 __cdecl _noinline_Font_GetStringWidth(void * font, char * msg, ...);
	extern void __cdecl TextWindow_EnableCentering(void * window, bool32 enable);
	extern void __cdecl TextWindow_PrintF(void * window, char * msg, ...);
	extern void __cdecl TextWindow_Clear(void * window);
	extern void __cdecl TextWindow_ChangeSize(void * window, uint32 width, uint32 height);
	extern void* __cdecl File_GetS(char * fgetsBuffer, sint32 num, void * f);
	extern sint32 __cdecl File_Seek(void * f, sint32 pos, sint32 mode);
	extern sint32 __cdecl File_Close(void * f);
	extern void* __cdecl Config_BuildStringID(char * s, ...);
	struct OT_Lego_Level* lvl = (struct OT_Lego_Level*)level;
	char levelSectionBuff[1024];
	char levelNameBuff[1024];
	char buff[1024];
	char titleBuff[128];
	struct OT_Area beginArea;
	char* shortLevelName;
	struct OT_Area objectiveArea;
	bool32 hasShortLevelName;
	bool32 inLevelSection;
	struct OT_Area titleArea;
	bool32 inBeginSection;
	uint32 i, k, colonCount, len, sectionLength, type, width;
	char* text;
	char* text2;
	char* text3;
	char* s;
	bool32 escape;

	beginArea.x = lvl->px + 60.0f;
	beginArea.y = lvl->py + 220.0f;
	beginArea.width = 320.0f;
	beginArea.height = 20.0f;
	objectiveArea.x = lvl->px + 60.0f;
	objectiveArea.y = lvl->py + 60.0f;
	objectiveArea.width = 390.0f;
	objectiveArea.height = 180.0f;
	titleArea.x = lvl->px + 40.0f;
	titleArea.y = lvl->py + 34.0f;
	titleArea.width = 422.0f;
	titleArea.height = 21.0f;

	inLevelSection = FALSE;
	inBeginSection = FALSE;
	colonCount = 0;
	hasShortLevelName = FALSE;

	sprintf(objectiveGlobs.filename, "%s", filename);

	if (objectiveGlobs.textWindows[0] != NULL) TextWindow_Remove(objectiveGlobs.textWindows[0]);
	if (objectiveGlobs.briefingTitleTextWindow != NULL) TextWindow_Remove(objectiveGlobs.briefingTitleTextWindow);
	if (objectiveGlobs.completedTitleTextWindow != NULL) TextWindow_Remove(objectiveGlobs.completedTitleTextWindow);
	if (objectiveGlobs.failedTitleTextWindow != NULL) TextWindow_Remove(objectiveGlobs.failedTitleTextWindow);
	if (objectiveGlobs.beginTextWindow != NULL) TextWindow_Remove(objectiveGlobs.beginTextWindow);

	for (i = 0; i < 4; i++) {
		objectiveGlobs.textWindows[i] = TextWindow_Create(legoGlobs.fontBriefingLo, &objectiveArea, 1024);
		TextWindow_EnableCentering(objectiveGlobs.textWindows[i], FALSE);
	}
	objectiveGlobs.beginTextWindow = TextWindow_Create(legoGlobs.fontBriefingHi, &beginArea, 1024);
	objectiveGlobs.hasBeginText = FALSE;

	objectiveGlobs.file = File_Open(objectiveGlobs.filename, "r");

	for (i = 0; i < 4; i++) {
		if (objectiveGlobs.messages[i] != NULL) {
			free(objectiveGlobs.messages[i]);
			objectiveGlobs.messages[i] = NULL;
		}
		objectiveGlobs.pageCounts[i] = 0;
		objectiveGlobs.currentPageStates[i] = 0;
		objectiveGlobs.currentPages[i] = 0;
	}

	if (objectiveGlobs.file != NULL) {
		File_Seek(objectiveGlobs.file, 0, 0);

		len = strlen(levelName);
		for (i = 0; i < len; i++) {
			if (colonCount == 2) {
				shortLevelName = levelName + i;
				hasShortLevelName = TRUE;
				break;
			}
			if (levelName[i] == ':') colonCount++;
		}

		while (File_GetS(buff, 1024, objectiveGlobs.file)) {
			if (hasShortLevelName) {
				strcpy(levelNameBuff, shortLevelName);
				sectionLength = sprintf(levelSectionBuff, "[%s]", levelNameBuff);

				if (buff[0] == '[') {
					inLevelSection = FALSE;
					inBeginSection = FALSE;
				}

				if (inLevelSection) {
					buff[strlen(buff) - 1] = '\0';
					type = 4;
					if (_strnicmp(buff, "Objective:", k = sizeof("Objective:")-1) == 0) type = 0;
					else if (_strnicmp(buff, "Completion:", k = sizeof("Completion:")-1) == 0) type = 1;
					else if (_strnicmp(buff, "Failure:", k = sizeof("Failure:")-1) == 0) type = 2;
					else if (_strnicmp(buff, "CrystalFailure:", k = sizeof("CrystalFailure:")-1) == 0) type = 3;

					if (type != 4) {
						for (; k < strlen(buff); k++) {
							if (buff[k] != ' ' && buff[k] != '\t') break;
						}
						escape = FALSE;
						for (s = buff; *s != '\0'; s++) {
							if (escape && (*s == 'a' || *s == 'n')) {
								s[-1] = ' ';
								if (*s == 'a') {
									*s = '\a';
									objectiveGlobs.pageCounts[type]++;
								}
								else *s = '\n';
								escape = FALSE;
							}
							else escape = (*s == '\\');
						}
						TextWindow_PrintF(objectiveGlobs.textWindows[type], "%s", buff + k);
						objectiveGlobs.messages[type] = Util_StrCpy(buff + k);
					}
				}

				if (inBeginSection) {
					buff[strlen(buff) - 1] = '\0';
					TextWindow_PrintF(objectiveGlobs.beginTextWindow, "%s", buff);
					inBeginSection = FALSE;
					objectiveGlobs.hasBeginText = TRUE;
				}

				if (_strnicmp(levelSectionBuff, buff, sectionLength) == 0) inLevelSection = TRUE;
				if (_strnicmp(buff, "[BEGIN]", 7) == 0) inBeginSection = TRUE;
			}
		}
		File_Close(objectiveGlobs.file);
	}

	if (text = Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, "Main", "MissionBriefingText", 0))) {
		width = _noinline_Font_GetStringWidth(legoGlobs.fontBriefingHi, text);
		titleArea.x = (titleArea.width * 0.5f - (real32)(width / 2)) + titleArea.x;
		titleArea.width = (real32)width;
		if (objectiveGlobs.briefingTitleTextWindow = TextWindow_Create(legoGlobs.fontBriefingHi, &titleArea, 1024)) {
			for (i = 0; i < strlen(text) + 1; i++) {
				titleBuff[i] = (text[i] == '_') ? ' ' : (uint8)text[i];
			}
			TextWindow_Clear(objectiveGlobs.briefingTitleTextWindow);
			TextWindow_PrintF(objectiveGlobs.briefingTitleTextWindow, "%s", titleBuff);
		}
	}
	if (text2 = Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, "Main", "MissionCompletedText", 0))) {
		width = _noinline_Font_GetStringWidth(legoGlobs.fontBriefingHi, text2);
		titleArea.x = (titleArea.width * 0.5f - (real32)(width / 2)) + titleArea.x;
		titleArea.width = (real32)width;
		if (objectiveGlobs.completedTitleTextWindow = TextWindow_Create(legoGlobs.fontBriefingHi, &titleArea, 1024)) {
			for (i = 0; i < strlen(text2) + 1; i++) {
				titleBuff[i] = (text2[i] == '_') ? ' ' : (uint8)text2[i];
			}
			TextWindow_Clear(objectiveGlobs.completedTitleTextWindow);
			TextWindow_PrintF(objectiveGlobs.completedTitleTextWindow, "%s", titleBuff);
		}
	}
	if (text3 = Config_GetTempStringValue(config, Config_BuildStringID(legoGlobs.gameName, "Main", "MissionFailedText", 0))) {
		width = _noinline_Font_GetStringWidth(legoGlobs.fontBriefingHi, text3);
		titleArea.x = (titleArea.width * 0.5f - (real32)(width / 2)) + titleArea.x;
		titleArea.width = (real32)width;
		if (objectiveGlobs.failedTitleTextWindow = TextWindow_Create(legoGlobs.fontBriefingHi, &titleArea, 1024)) {
			for (i = 0; i < strlen(text3) + 1; i++) {
				titleBuff[i] = (text3[i] == '_') ? ' ' : (uint8)text3[i];
			}
			TextWindow_Clear(objectiveGlobs.failedTitleTextWindow);
			TextWindow_PrintF(objectiveGlobs.failedTitleTextWindow, "%s", titleBuff);
		}
	}

	if (!objectiveGlobs.hasBeginText) {
		objectiveArea.height += beginArea.height;
		for (i = 0; i < 3; i++) {
			TextWindow_ChangeSize(objectiveGlobs.textWindows[i], (uint32)objectiveArea.width, (uint32)objectiveArea.height);
		}
	}
}
/* end @004577a0 */
