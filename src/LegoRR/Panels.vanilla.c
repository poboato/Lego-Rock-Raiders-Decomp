/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

/* Panel_CheckCollision: only the fields it touches, at their offsets. */
struct PCC_Button { char pad0[0x24]; uint32 clickCount; char pad1[0x2c - 0x28]; };
struct PCC_Panel { char pad0[0x24]; struct PCC_Button* buttonList; uint32 buttonCount; uint32 flags; };
struct PCC_PanelGlobs { char pad0[0x30]; struct PCC_Panel panelTable[12]; char pad1[0x780 - 0x270]; uint32 flags; };
struct PCC_LegoGlobs { char pad0[0x334]; real32 radarZoom; char pad1[0xe08 - 0x338]; sint32 viewMode; uint32 flags1; uint32 flags2; };
struct PCC_Level { char pad0[0x27c]; sint32 status; };

/* vcmatch-c @0045b070 */
// <LegoRR.exe @0045adb0>
bool32 __cdecl Panel_CheckCollision(real32 elapsedAbs, uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftButtonLast, bool32* panelCollision)
{
	extern struct PCC_PanelGlobs panelGlobs;
	extern struct PCC_LegoGlobs legoGlobs;
	extern bool32 __cdecl Panel_CheckButtonCollision(sint32* outPanelType, sint32* outButtonType, uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftButtonLast, bool32* outClicked, bool32* outPanelCollision);
	extern sint32 __cdecl NERPFunc__GetTutorialFlags(sint32* stack);
	extern void __cdecl Lego_SetPointerSFX(uint32 pointerSFXType);
	extern void __cdecl Panel_Button_SetToggled(sint32 panelType, sint32 buttonType, bool32 toggled);
	extern void __cdecl Panel_RotationControl_HandleButtons(sint32 buttonType, real32 elapsedAbs);
	extern bool32 __cdecl Panel_RotationControl_HandleRotation(sint32 mouseX, sint32 mouseY, real32 elapsedAbs);
	extern struct PCC_Level* __cdecl Lego_GetLevel(void);
	extern void __cdecl LegoObject_CameraCycleUnits(void);
	extern void __cdecl Panel_ToggleOpenClosed(sint32 panelType);
	extern void __cdecl Panel_Button_Hide(sint32 panelType, sint32 buttonType, bool32 hide);
	extern void __cdecl Message_PostEvent(sint32 messageType, void* argumentObj, uint32 argument2, const void* blockPos);
	extern void __cdecl Interface_OpenMenu(sint32 menuType, const void* blockPos);
	extern void __cdecl Interface_BackToMain(void);
	extern void __cdecl Lego_SetPaused(bool32 checkCamDisableFlag, bool32 paused);
	extern void __cdecl Lego_SetCallToArmsOn(bool32 callToArms);
	extern void __cdecl Priorities_Reset(void);
	extern void __cdecl Panel_PriorityList_HandleButton(sint32 buttonType);
	extern void __cdecl Info_PopFirstMessage(void);
	extern void __cdecl Info_UpdateMessage(uint32 unused);
	extern void __cdecl Info_GotoFirst(void);
	extern bool32 __cdecl ScrollInfo_HandleMouse(sint32* outScrollIndex, uint32 mouseX, uint32 mouseY, bool32 leftButton, bool32 leftButtonLast);
	extern void __cdecl Info_UpdateInt6EC_FromScrollInfo(void);
	sint32 panelType;
	sint32 buttonType;
	bool32 clicked;
	sint32 tutorialFlags;
	sint32 scrollIndex;

	if (!leftButton) {
		panelGlobs.flags &= ~0x1;
	}

	if (Panel_CheckButtonCollision(&panelType, &buttonType, mouseX, mouseY, leftButton, leftButtonLast, &clicked, panelCollision)) {
		legoGlobs.flags1 |= 0x200;

		if (panelType == 12 || buttonType == 24) {
			/* Valueless return (C4033): eax still holds panelType from the compare, which is the
			   "returns the panel type" quirk. `return panelType;` keeps panelType live into the
			   return block, and VC5 then gives the GAME1_MOUSEBUSY read-modify-write edx, not ecx. */
			return; /* valueless (C4033): eax still holds panelType from the compare, as the disc "returns" it. With `return panelType;` the temp stays live and VC5 picks edx for the flags1 |= split; stock has ecx. */
		}

		tutorialFlags = NERPFunc__GetTutorialFlags(NULL);
		if (clicked) {
			panelGlobs.panelTable[panelType].buttonList[buttonType].clickCount++;

			if ((tutorialFlags & 0x10) && panelType == 0) {
				Lego_SetPointerSFX(1);
				return TRUE;
			}
			if ((tutorialFlags & 0x20) && panelType == 6 && buttonType == 0) {
				Panel_Button_SetToggled(panelType, buttonType, FALSE);
				Lego_SetPointerSFX(1);
				return TRUE;
			}
			if ((tutorialFlags & 0x40) && panelType == 6 && buttonType == 1) {
				Panel_Button_SetToggled(panelType, buttonType, FALSE);
				Lego_SetPointerSFX(1);
				return TRUE;
			}
			if ((tutorialFlags & 0x80) && panelType == 6 && buttonType == 2) {
				Panel_Button_SetToggled(panelType, buttonType, FALSE);
				Lego_SetPointerSFX(1);
				return TRUE;
			}
			if ((tutorialFlags & 0x400) && panelType == 9 && buttonType == 2) {
				Lego_SetPointerSFX(1);
				return TRUE;
			}
			if ((tutorialFlags & 0x1000) && panelType == 9) {
				if (buttonType == 0 || buttonType == 1 || buttonType == 3) {
					Lego_SetPointerSFX(1);
					return TRUE;
				}
			}
		}

		if (leftButton) {
			switch (panelType) {
			case 9:
				if (!(NERPFunc__GetTutorialFlags(NULL) & 0x1000)) {
					Panel_RotationControl_HandleButtons(buttonType, elapsedAbs);
					if (buttonType == 3) {
						Panel_RotationControl_HandleRotation(mouseX, mouseY, elapsedAbs);
					}
				}
				break;
			case 0:
				if (legoGlobs.flags1 & 0x1000) {
					if (buttonType == 2) {
						if (legoGlobs.radarZoom < 20.0f) {
							legoGlobs.radarZoom = (real32)((double)elapsedAbs + legoGlobs.radarZoom);
						}
						if (legoGlobs.radarZoom > 20.0f) {
							legoGlobs.radarZoom = 20.0f;
						}
					}
					else if (buttonType == 3) {
						if (legoGlobs.radarZoom > 10.0f) {
							legoGlobs.radarZoom -= elapsedAbs;
						}
						if (legoGlobs.radarZoom < 10.0f) {
							legoGlobs.radarZoom = 10.0f;
						}
					}
				}
				break;
			}
		}

		if (clicked) {
			if (Lego_GetLevel()->status != 0) {
				Lego_SetPointerSFX(1);
			}
			else {
				Lego_SetPointerSFX(0);

				switch (panelType) {
				case 9:
					if (buttonType == 2) {
						LegoObject_CameraCycleUnits();
					}
					break;

				case 0:
					if (buttonType == 0) {
						Panel_ToggleOpenClosed(0);
						Panel_ToggleOpenClosed(1);
					}
					else if (buttonType == 1) {
						legoGlobs.flags1 |= 0x2000;
						legoGlobs.flags1 &= ~0x1000;
						Panel_Button_Hide(0, 2, TRUE);
						Panel_Button_Hide(0, 3, TRUE);
					}
					else if (buttonType == 4) {
						legoGlobs.flags1 &= ~0x2000;
						legoGlobs.flags1 |= 0x1000;
						Panel_Button_Hide(0, 2, FALSE);
						Panel_Button_Hide(0, 3, FALSE);
					}
					break;

				case 6:
					if (legoGlobs.viewMode != 0 && buttonType == 1) {
						if (panelGlobs.panelTable[8].flags & 0x4) {
							Message_PostEvent(3, NULL, 0, NULL);
							Interface_OpenMenu(0x16, NULL);
						}
						else {
							Interface_BackToMain();
						}
					}
					if (buttonType == 0) {
						Lego_SetPaused(TRUE, FALSE);
						legoGlobs.flags2 ^= 0x100;
					}
					else if (buttonType == 2) {
						if (legoGlobs.flags2 & 0x1)
							Lego_SetCallToArmsOn(FALSE);
						else
							Lego_SetCallToArmsOn(TRUE);
					}
					break;

				case 8:
					if (buttonType == 18) {
						Priorities_Reset();
					}
					else if (buttonType == 17) {
						if (!(panelGlobs.panelTable[8].flags & 0x4)) {
							Interface_BackToMain();
						}
					}
					else {
						Panel_PriorityList_HandleButton(buttonType);
					}
					break;

				case 10:
					if (buttonType == 1) {
						Info_PopFirstMessage();
					}
					else if (buttonType == 0) {
						Info_UpdateMessage(0);
						Info_GotoFirst();
					}
					break;

				case 11:
					if (buttonType == 0 && !(panelGlobs.panelTable[11].flags & 0x4)) {
						Interface_BackToMain();
					}
					break;

				default:
					break;
				}
			}
		}
		return TRUE;
	}
	if (ScrollInfo_HandleMouse(&scrollIndex, mouseX, mouseY, leftButton, leftButtonLast)) {
		if (scrollIndex == 0) {
			Info_UpdateInt6EC_FromScrollInfo();
		}
		if (clicked) {
			Lego_SetPointerSFX(1);
		}
		return TRUE;
	}
	return FALSE;
}
/* end @0045b070 */
