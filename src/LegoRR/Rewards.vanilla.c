/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"


#include <stdio.h>
struct RS_Point2I { sint32 x; sint32 y; };
struct RS_Item { char _pad0[0x54]; char Text[0x100]; struct RS_Point2I TextPosition; char _pad1[0x208 - 0x15c]; char* SoundName; char _pad2[4]; };
struct RS_Level { char _pad0[0x1ce8]; struct RS_Item* itemPtr; };
struct RS_LegoLevel { char _pad0[0x10]; uint32 rewardID; char _pad1[0x27c - 0x14]; uint32 status; };
struct RS_Globs { char _pad0[0xc]; real32 timer; char _pad1[0x31d0 - 0x10]; void* backFont; };
extern void* __cdecl Lego_GetLevel(void);
extern void* __cdecl GetRewardLevel2(uint32 id);
extern void __cdecl Reward_DrawItem(struct RS_Item* item, uint32 flags, sint32 rewardType, real32 timer);
extern uint32 __cdecl Font_GetStringWidth(void* font, const char* msg, ...);
extern uint32 __cdecl Font_PrintF(void* font, sint32 x, sint32 y, const char* msg, ...);

/* vcmatch-c @00461f50 */
// <LegoRR.exe @00461c90>
sint32 __cdecl Reward_DrawScore(sint32 rewardType, real32 timer)
{
	extern struct RS_Globs rewardGlobs;
	struct RS_LegoLevel* level;
	struct RS_Level* reward;
	sint32 i;
	char text[32];
	char unused[32];

	if ((level = (struct RS_LegoLevel*)Lego_GetLevel()) == NULL) return 0;
	if ((reward = (struct RS_Level*)GetRewardLevel2(level->rewardID)) == NULL) return 0;
	if (level->status == 1) {
		Reward_DrawItem(&reward->itemPtr[9], 1, rewardType, timer);
		sprintf(text, "%s", reward->itemPtr[9].Text);
		for (i = 0; i < (sint32)strlen(reward->itemPtr[9].Text); i++) {
			if (reward->itemPtr[9].Text[i] == ' ') {
				text[i] = '\0';
				sprintf(unused, "%s", &text[i + 1]);
			}
		}
		Font_PrintF(rewardGlobs.backFont,
			reward->itemPtr[9].TextPosition.x - (Font_GetStringWidth(rewardGlobs.backFont, text) >> 1),
			reward->itemPtr[9].TextPosition.y - 40, text);
	}
}
/* end @00461f50 */


/* vcmatch-c @00462d90 */
// <LegoRR.exe @00462ad0>
bool32 __cdecl RewardScroll_DrawLabels(void* pScroll)
{
	/* Draws all scroll labels at their scrolled positions, advances the scroll, and handles the debug speed keys. */
	struct RSD_Point2F { real32 x; real32 y; };
	struct RSD_Image { void* surface; uint32 width; uint32 height; };
	struct RSD_Label { sint32 mode; real32 xPos; real32 yPos; void* textWnd; struct RSD_Image* image; char* text; void* font; uint32 flags; };
	struct RSD_Scroll { real32 yInitial; real32 xPos; real32 yPos; real32 width; real32 height; real32 scrollSpeed; real32 curScrollY; uint32 labelCount; struct RSD_Label** labels; uint32 flags; };
	struct RSD_MainGlobs { char _pad0[0x13c]; real32 fixedFrameTiming; };
	struct RSD_LegoGlobs { char _pad0[0xe10]; uint32 flags2; };
	struct RSD_Input { unsigned char prevKey_Map[256]; char _pad0[0x180 - 0x100]; unsigned char Key_Map[256]; };
	extern struct RSD_MainGlobs mainGlobs;
	extern struct RSD_LegoGlobs legoGlobs;
	extern struct RSD_Input INPUT;
	extern void __cdecl TextWindow_ChangePosition(void* window, sint32 xPos, sint32 yPos);
	extern void __cdecl TextWindow_Update(void* window, uint32 posFromEnd, real32 counter, sint32* lpLines);
	extern void __cdecl Image_DisplayScaled(struct RSD_Image* image, const void* src, const struct RSD_Point2F* destPos, const struct RSD_Point2F* destSize);
	extern uint32 __cdecl Font_GetStringWidth(void* font, const char* msg, ...);
	extern uint32 __cdecl Font_PrintF(void* font, sint32 x, sint32 y, const char* msg, ...);
	struct RSD_Scroll* scroll = (struct RSD_Scroll*)pScroll;
	sint32 textX;
	sint32 textY;
	uint32 i;
	sint32 k;
	struct RSD_Label* label;
	sint32 wrapDown, wrapUp;
	real32 bottom;
	uint32 strWidth;
	struct RSD_Point2F destPos;
	struct RSD_Point2F destSize;

	for (i = 0; i < scroll->labelCount; i++) {
		label = scroll->labels[i];
		textX = (sint32)(label->xPos + scroll->xPos);
		textY = (sint32)(label->yPos + scroll->yPos);

		if (scroll->flags & 0x1) {
			if ((real32)textY < scroll->yInitial) {
				/* VC5's C front end orders these fadd operands by use; a curScrollY temporary and the split
				   bottom sum below reproduce stock's curScrollY-first loads in both places. */
				{ real32 t = scroll->curScrollY; wrapDown = (sint32)(t + scroll->height); }
				do {
					textY += wrapDown;
				} while ((real32)textY < scroll->yInitial);
			}
			bottom = scroll->curScrollY + scroll->yInitial;
			bottom += scroll->height;
			if ((real32)textY > bottom) {
				wrapUp = (sint32)scroll->height;
				do {
					textY -= wrapUp;
				} while ((real32)textY > bottom);
			}
		}

		switch (label->mode) {
		case 1:
			TextWindow_ChangePosition(label->textWnd, textX, textY);
			TextWindow_Update(scroll->labels[i]->textWnd, 0, mainGlobs.fixedFrameTiming, NULL);
		case 2:
			destPos.x = (real32)textX;
			destPos.y = (real32)textY;
			destSize.x = (real32)scroll->labels[i]->image->width;
			destSize.y = (real32)scroll->labels[i]->image->height;
			Image_DisplayScaled(scroll->labels[i]->image, NULL, &destPos, &destSize);
		case 3:
			label = scroll->labels[i];
			if (label->flags & 0x1) {
				strWidth = Font_GetStringWidth(label->font, label->text);
				textX += -(sint32)(strWidth >> 1) - (sint32)((scroll->width - scroll->xPos) * -0.5f);
			}
			label = scroll->labels[i];
			if (label->flags & 0x2) {
				textY = (sint32)label->yPos;
			}
			if (!(label->flags & 0x2)) {
				bottom = scroll->height + scroll->yInitial;
				if (!((real32)textY < bottom) || !((real32)textY > scroll->yInitial)) {
					break;
				}
			}
			Font_PrintF(label->font, textX, textY, label->text);
			break;
		}
	}

	scroll->yPos -= scroll->scrollSpeed;

	if (legoGlobs.flags2 & 0x10) {
		if (INPUT.Key_Map[0x1f]) scroll->scrollSpeed = 0.0f;
		if (INPUT.Key_Map[0x13]) scroll->yPos = scroll->yInitial;
		if (INPUT.Key_Map[0x0d]) scroll->scrollSpeed -= -0.01f;
		if (INPUT.Key_Map[0x0c]) scroll->scrollSpeed -= 0.01f;
		for (k = 0; k < 10; k++) {
			if (INPUT.Key_Map[0x02 + k]) {
				if (scroll->scrollSpeed < 0.0f) scroll->scrollSpeed = (real32)(-k) * 0.1f;
				else scroll->scrollSpeed = (real32)k * 0.1f;
			}
		}
	}
	return TRUE;
}
/* end @00462d90 */

/* vcmatch-c @00462090 */
// <LegoRR.exe @00461dd0>
bool32 __cdecl Reward_HandleButtons(uint32* out_state, bool32* out_saved)
{
	struct Point2F { real32 x; real32 y; };
	struct Image { char _pad0[4]; uint32 width; uint32 height; };
	struct Reward_Globs {
		char _pad0[0x31e0];
		struct Point2F saveButtonPosition;
		struct Image* saveButton;
		struct Image* saveButton_hi;
		struct Image* saveButton_in;
		struct Image* saveButton_dim;
		struct Point2F advanceButtonPosition;
		struct Image* advanceButton;
		struct Image* advanceButton_hi;
		struct Image* advanceButton_in;
		struct Image* advanceButton_dim;
	};
	struct Input_Globs { char _pad0[0x124]; sint32 msx; sint32 msy; char _pad1[0x13c - 0x12c]; bool32 mslb; };
	struct Lego_Level { char _pad0[0x10]; uint32 rewardID; char _pad1[0x27c - 0x14]; uint32 status; };
	extern struct Reward_Globs rewardGlobs;
	extern struct Input_Globs INPUT;
	extern void* __cdecl Lego_GetLevel(void);
	extern void* __cdecl GetRewardLevel2(uint32 id);
	extern void __cdecl ToolTip_Activate(uint32 t);
	extern void __cdecl Image_DisplayScaled(struct Image* img, void* a, struct Point2F* pos, void* s);
	extern bool32 __cdecl Lego_UpdateGameCtrlLeftButtonLast(void);
	extern void __cdecl SFX_Random_PlaySoundNormal(uint32 id, bool32 b);
	extern void __cdecl Reward_GotoSaveMenu(void);
	extern void __cdecl SFX_Sound3D_StopSound(uint32 id);
	extern void __cdecl SFX_AddToQueue(uint32 id, uint32 mode);
	extern void __cdecl Reward_GotoAdvance(void);
	bool32 actionTaken = FALSE;
	struct Lego_Level* level;
	void* reward;
	struct Image* image;

	level = (struct Lego_Level*)Lego_GetLevel();
	if (level == NULL) return FALSE;
	reward = GetRewardLevel2(level->rewardID);
	if (reward == NULL) return FALSE;
	if (level->status == 1) {
		if ((real32)INPUT.msx > rewardGlobs.saveButtonPosition.x &&
			(real32)INPUT.msx < (real32)rewardGlobs.saveButton->width + rewardGlobs.saveButtonPosition.x &&
			(real32)INPUT.msy > rewardGlobs.saveButtonPosition.y &&
			(real32)INPUT.msy < (real32)rewardGlobs.saveButton->height + rewardGlobs.saveButtonPosition.y) {
			ToolTip_Activate(36);
			if ((INPUT.mslb != 0 && (image = rewardGlobs.saveButton_in) != NULL) ||
				(image = rewardGlobs.saveButton_hi) != NULL) {
				Image_DisplayScaled(image, NULL, &rewardGlobs.saveButtonPosition, NULL);
			}
			if (Lego_UpdateGameCtrlLeftButtonLast() != 0) {
				actionTaken = TRUE;
				SFX_Random_PlaySoundNormal(19, FALSE);
				Reward_GotoSaveMenu();
				*out_saved = TRUE;
				SFX_Sound3D_StopSound(41);
				SFX_AddToQueue(41, TRUE);
			}
		} else {
			Image_DisplayScaled(rewardGlobs.saveButton, NULL, &rewardGlobs.saveButtonPosition, NULL);
		}
	} else if (rewardGlobs.saveButton_dim != NULL) {
		Image_DisplayScaled(rewardGlobs.saveButton_dim, NULL, &rewardGlobs.saveButtonPosition, NULL);
	}
	if ((real32)INPUT.msx > rewardGlobs.advanceButtonPosition.x &&
		(real32)INPUT.msx < (real32)rewardGlobs.advanceButton->width + rewardGlobs.advanceButtonPosition.x &&
		(real32)INPUT.msy > rewardGlobs.advanceButtonPosition.y &&
		(real32)INPUT.msy < (real32)rewardGlobs.advanceButton->height + rewardGlobs.advanceButtonPosition.y) {
		ToolTip_Activate(37);
		if ((INPUT.mslb != 0 && (image = rewardGlobs.advanceButton_in) != NULL) ||
			(image = rewardGlobs.advanceButton_hi) != NULL) {
			Image_DisplayScaled(image, NULL, &rewardGlobs.advanceButtonPosition, NULL);
		}
		if (Lego_UpdateGameCtrlLeftButtonLast() != 0) {
			actionTaken = TRUE;
			*out_state = 3;
			SFX_Random_PlaySoundNormal(19, FALSE);
			Reward_GotoAdvance();
		}
	} else {
		Image_DisplayScaled(rewardGlobs.advanceButton, NULL, &rewardGlobs.advanceButtonPosition, NULL);
	}
	if (!actionTaken && Lego_UpdateGameCtrlLeftButtonLast() != 0) {
		SFX_Random_PlaySoundNormal(20, FALSE);
	}
}
/* end @00462090 */


/* vcmatch-c @00462650 */
// <LegoRR.exe @00462390>
sint32 __cdecl Reward_HandleDebugKeys(sint32* rewardType, sint32* state, bool32* finished, real32* timer)
{
	/* Stock is C: returns 0 on the early exits and nothing at the end; key edges tested with xor. */
	struct Input_Globs { uint8 prevKey_Map[0x180]; uint8 Key_Map[256]; };
	struct Reward_Globs { char _pad0[0xc]; real32 timer; };
	struct Lego_Globs { char _pad0[0xe10]; uint32 flags2; };
	struct RewardLevelItem { char _pad0[0x210]; };
	struct RewardLevel { char _pad0[0x1ce8]; struct RewardLevelItem* itemPtr; };
	struct Lego_Level { char _pad0[0x10]; uint32 rewardID; };
	extern struct Input_Globs INPUT;
	extern struct Reward_Globs rewardGlobs;
	extern struct Lego_Globs legoGlobs;
	extern void* __cdecl Lego_GetLevel(void);
	extern void* __cdecl GetRewardLevel2(uint32 id);
	extern void __cdecl Lego_Exit(void);
	extern void __cdecl SFX_Sound3D_StopSound(uint32 id);
	extern void __cdecl SFX_AddToQueue(uint32 id, uint32 mode);
	extern void __cdecl Reward_PlayFlic(struct RewardLevelItem* item);
	struct Lego_Level* level;
	struct RewardLevel* reward;
	sint32 i;

	if ((level = (struct Lego_Level*)Lego_GetLevel()) == NULL) return 0;
	if ((reward = (struct RewardLevel*)GetRewardLevel2(level->rewardID)) == NULL) return 0;
	if (legoGlobs.flags2 & 0x10) {
		if (INPUT.Key_Map[57] && INPUT.Key_Map[1] && (INPUT.prevKey_Map[1] ^ INPUT.Key_Map[1])) Lego_Exit();
		if (INPUT.Key_Map[19] && (INPUT.prevKey_Map[19] ^ INPUT.Key_Map[19])) {
			*rewardType = 0;
			*state = 0;
			*timer = rewardGlobs.timer;
			*finished = FALSE;
			SFX_Sound3D_StopSound(41);
			SFX_AddToQueue(41, 1);
			for (i = 0; i < 10; i++) Reward_PlayFlic(&reward->itemPtr[i]);
		}
	}
}
/* end @00462650 */


/* vcmatch-c @00462760 */
// <LegoRR.exe @004624a0>
bool32 __cdecl Reward_UpdateState(sint32* rewardType, sint32* state, real32* timer)
{
	extern struct RS_Globs rewardGlobs;
	/* Stock is C: returns FALSE on the early exits; the two state bumps are `(*state)++; return;`
	   and the rest falls off. A value-returning `return ++(*state)` gives state esi, rewardType edi. */
	extern bool32 __cdecl SFX_GetType(const char* name, sint32* sfx);
	extern void __cdecl SFX_AddToQueue(uint32 id, uint32 mode);
	extern void __cdecl Reward_PlayFlic(struct RS_Item* item);
	bool32 advance = FALSE;
	sint32 sfx;
	struct RS_LegoLevel* level;
	struct RS_Level* reward;
	sint32 i;

	if ((level = (struct RS_LegoLevel*)Lego_GetLevel()) == NULL) return FALSE;
	if ((reward = (struct RS_Level*)GetRewardLevel2(level->rewardID)) == NULL) return FALSE;
	if (*timer >= rewardGlobs.timer && *state == 0) advance = TRUE;
	if (*state != 0 && *timer >= (real32)(rewardGlobs.timer * 2.0)) {
		if (((struct RS_LegoLevel*)Lego_GetLevel())->status == 1 && *rewardType < 10) advance = TRUE;
	}
	if (advance) {
		*timer -= rewardGlobs.timer;
		*rewardType = (*rewardType < 10) ? *rewardType + 1 : *rewardType;
		if (reward->itemPtr[*rewardType - 1].SoundName != NULL) {
			if (SFX_GetType(reward->itemPtr[*rewardType - 1].SoundName, &sfx)) SFX_AddToQueue(sfx, 0);
		}
		if (*rewardType > 9 && *state == 0) {
			*rewardType = 9;
			(*state)++;
			return;
		}
		if (*rewardType > 9 && *state > 1) {
			if (*rewardType > 10) {
				*rewardType = 10;
				(*state)++;
				return;
			}
			for (i = 0; i < 10; i++) Reward_PlayFlic(&reward->itemPtr[i]);
		}
	}
}
/* end @00462760 */
