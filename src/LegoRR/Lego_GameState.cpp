// GameState.cpp : A seperate source file is used to define these functions,
//                 due to their massive size.
//

#include "../Gods98/3DSound.h"
#include "../Gods98/Sound.h"
#include "../Gods98/Config.h"
#include "../Gods98/Errors.h"
#include "../Gods98/Files.h"
#include "../Gods98/Maths.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"
#include "../Gods98/DirectDraw.h"
#include "../Gods98/Images.h"
#include "../Gods98/Fonts.h"
#include "../Gods98/TextWindow.h"
#include "../Gods98/Containers.h"
#include "../Gods98/Lws.h"
#include "../Gods98/Mesh.h"
#include "../Gods98/Viewports.h"
#include "../Gods98/Input.h"
#include "../Gods98/Keys.h"
#include "../Gods98/MouseButtons.h"
#include "../Gods98/Movie.h"
#include "../Gods98/Graphics.h"
#include "../Gods98/Main.h"
#include "../Gods98/geometry.h"
#include "../Gods98/colour.h"
#include "SFX.h"
#include "DamageFont.h"
#include "Effects.h"
#include "LightEffects.h"
#include "Smoke.h"
#include "FrontEnd.h"
#include "Loader.h"
#include "Rewards.h"
#include "Bubble.h"
#include "ObjInfo.h"
#include "Advisor.h"
#include "Encyclopedia.h"
#include "HelpWindow.h"
#include "Info.h"
#include "Interface.h"
#include "Panels.h"
#include "Pointer.h"
#include "Priorities.h"
#include "RadarMap.h"
#include "ScrollInfo.h"
#include "Text.h"
#include "ToolTip.h"
#include "Message.h"
#include "NERPs.h"
#include "NERPs_Functions.h"
#include "Objective.h"
#include "AITask.h"
#include "Building.h"
#include "Creature.h"
#include "Dependencies.h"
#include "MeshLOD.h"
#include "LegoObject.h"
#include "Stats.h"
#include "Upgrade.h"
#include "Vehicle.h"
#include "Weapons.h"
#include "LegoCamera.h"
#include "Construction.h"
#include "Detail.h"
#include "ElectricFence.h"
#include "Erode.h"
#include "Fallin.h"
#include "Map3D.h"
#include "Roof.h"
#include "SelectPlace.h"
#include "SpiderWeb.h"
#include "Teleporter.h"
#include "Water.h"
#include "Debug.h"
#include "Lego.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(97, 0);

using Gods98::Keys;

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

#if true
// <LegoRR.exe @0041fb50>

// The original built this function without optimisation (#pragma optimize off): every local
// lives in its own frame slot. VC5 /Od orders those slots by a hash of the local's name, so the
// suffixes on these names exist only to reproduce the original frame layout.
#ifdef for // vc98compat.h's for-scope macro (if (0) ; else for) is not optimised away without /O2
#undef for
#define LEGORR_RESTORE_FOR_MACRO
#endif
#pragma optimize("", off)
bool32 __cdecl LegoRR::Lego_Initialise(void)
{
	Gods98::Config* legoConfig_j;
	uint32 loop_a;
	real32 maxtilt_l;
	real32 mintilt_e;
	real32 maxdist;
	real32 mindist;
	real32 g_n;
	real32 r;
	real32 b;
	uchar8* s;
	uint32 videoMemTotal;
	real32 textPauseTime_e;
	Area2F textImageRect_o;
	Area2F textOnlyRect_g;
	uint32 textureUsage_i;
	uint32 videoMemFree;
	Area2F msgPanelRect2;
	sint32 mouseScrollIndent_o;
	real32 camAcceleration;
	real32 minDist3D_l;
	char* buttonPos_p;
	char* buttonParts_a[10];
	char buttonBuffer_f[128];
	const char* buttonName;
	const char* sharedDir_p;
	const char* loadScreen_g;
	const char* progressBar_c;
	uchar8* progressWindow_m;
	const char* loadingText;
	const char* shutdownScreen_d;
	Direction progressDir_o;
	Area2F progressRect_o;
	char* progressParts_f[10];
	char* startMessage_b;
	const char* versionString_d;
	Area2F msgPanelRect1;
	uint32 numParts_o;
	Area2F windowRect_d;
	const Gods98::Config* pointersArray_m;
	real32 camDeceleration_h;
	real32 camMaxSpeed_f;
	real32 maxDist3D_d;
	real32 rollOff3D;
	const char* startLevelName_j;
	Point2F dialogCenter_d;
	char* dialogStr_n;
	char* windowParts[5];

	legoGlobs.DragBoxRGB.r = 0.2f;
	legoGlobs.DragBoxRGB.g = 0.7f;
	legoGlobs.DragBoxRGB.b = 1.0f;

	SurfaceType_RegisterName(Lego_SurfaceType_Tunnel);
	SurfaceType_RegisterName(Lego_SurfaceType_Immovable);
	SurfaceType_RegisterName(Lego_SurfaceType_Hard);
	SurfaceType_RegisterName(Lego_SurfaceType_Medium);
	SurfaceType_RegisterName(Lego_SurfaceType_Loose);
	SurfaceType_RegisterName(Lego_SurfaceType_Soil);
	SurfaceType_RegisterName(Lego_SurfaceType_Lava);
	SurfaceType_RegisterName(Lego_SurfaceType_Water);
	SurfaceType_RegisterName(Lego_SurfaceType_OreSeam);
	SurfaceType_RegisterName(Lego_SurfaceType_Lake);
	SurfaceType_RegisterName(Lego_SurfaceType_CrystalSeam);
	SurfaceType_RegisterName(Lego_SurfaceType_RechargeSeam);
	SurfaceType_RegisterName(Lego_SurfaceType_Rubble);
	SurfaceType_RegisterName(Lego_SurfaceType_Reinforcement);
	SurfaceType_RegisterName(Lego_SurfaceType_Path);
	SurfaceType_RegisterName(Lego_SurfaceType_SlugHole);
	SurfaceType_RegisterName(Lego_SurfaceType_Undiscovered);
	SurfaceType_RegisterName(Lego_SurfaceType_Cavern);

	for (loop_a = 0; loop_a < Lego_SurfaceType_Count; loop_a++) {
		// Debug checks (removed in the release build).
	}

	Lego_SetGameSpeed(1.0f);

	Gods98::Keys_Initialise();
	Gods98::Viewport_Initialise();
	LegoObject_Initialise();
	Gods98::Image_Initialise();
	((void (__cdecl*)(void))Gods98::File_ErrorFile)(); // TextWindow_Initialise (empty, folded)

	RadarMap_Initialise();
	Panel_Initialise();
	AITask_Initialise();
	Message_Initialise();
	Smoke_Initialise();
	Pointer_Initialise();
	Bubble_Initialise();

	legoGlobs.fontStandard   = Gods98::Font_Load("Interface\\Fonts\\FONT5_HI.bmp");
	legoGlobs.fontToolTip    = Gods98::Font_Load("Interface\\Fonts\\ToolTipFont.bmp");
	legoGlobs.fontTallYellow = Gods98::Font_Load("Interface\\Fonts\\DeskTopFont.bmp");
	legoGlobs.fontTextWindow = Gods98::Font_Load("Interface\\Fonts\\font5_HI.bmp");
	legoGlobs.fontBriefingLo = Gods98::Font_Load("Interface\\Fonts\\MBriefFONT.bmp");
	legoGlobs.fontBriefingHi = Gods98::Font_Load("Interface\\Fonts\\MBriefFONT2.bmp");
	legoGlobs.fontCredits    = Gods98::Font_Load("Interface\\Fonts\\RSFont.bmp");

	Info_Initialise(legoGlobs.fontStandard);
	Interface_Initialise(565, 18, legoGlobs.fontToolTip);

	legoGlobs.rootCont = Gods98::Container_Initialise(legoGlobs.gameName);
	if (legoGlobs.rootCont) {
		Gods98::Container_SetTriggerFrameCallback(LegoObject_TriggerFrameCallback, nullptr);

		legoGlobs.config = Gods98::Config_Load("Lego.cfg");
		legoConfig_j = legoGlobs.config;
		if (legoConfig_j) {

			if (!Gods98::Config_GetRGBValue(legoConfig_j, Main_ID("ToolTipRGB"), &r, &g_n, &b)) {
				r = g_n = b = (83.0f / 255.0f);
			}
			ToolTip_Initialise(legoGlobs.fontToolTip, 2, 1, 1.0f, Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)(),
							   32, r, g_n, b);

			legoGlobs.CreditsTextFile = Gods98::Config_GetStringValue(legoConfig_j, Main_ID("CreditsTextFile"));
			legoGlobs.CreditsBackAVI = Gods98::Config_GetStringValue(legoConfig_j, Main_ID("CreditsBackAVI"));

			legoGlobs.BuildingUpgradeCostOre = Config_GetIntValue(legoConfig_j, Main_ID("BuildingUpgradeCostOre"));
			if (legoGlobs.BuildingUpgradeCostOre == 0)
				legoGlobs.BuildingUpgradeCostOre = 5;

			legoGlobs.BuildingUpgradeCostStuds = Config_GetIntValue(legoConfig_j, Main_ID("BuildingUpgradeCostStuds"));
			if (legoGlobs.BuildingUpgradeCostStuds == 0)
				legoGlobs.BuildingUpgradeCostStuds = 1;

			legoGlobs.RenameReplace = Gods98::Config_GetStringValue(legoConfig_j, Main_ID("RenameReplace"));
			if (legoGlobs.RenameReplace) {
				for (s = (uchar8*)legoGlobs.RenameReplace; *s != '\0'; s++) {
					if (*s == '_') *s = ' ';
				}
			}

			if (Gods98::DirectDraw_GetAvailTextureMem(&videoMemTotal, &videoMemFree)) {
				textureUsage_i = Config_GetIntValue(legoConfig_j, Main_ID("TextureUsage"));
				if (textureUsage_i) {
					Gods98::DirectDraw_AdjustTextureUsage(&textureUsage_i);
					if (textureUsage_i <= videoMemFree) {
						Gods98::Graphics_DisableTextureManagement();
					}
				}
			}

			textOnlyRect_g.x = 55.0f;
			textOnlyRect_g.y = 435.0f;
			textOnlyRect_g.width = 325.0f;
			textOnlyRect_g.height = 42.0f;
			legoGlobs.textOnlyWindow = Gods98::TextWindow_Create(legoGlobs.fontTextWindow, &textOnlyRect_g, 0x400);

			textImageRect_o.x = 55.0f;
			textImageRect_o.y = 435.0f;
			textImageRect_o.width = 260.0f;
			textImageRect_o.height = 42.0f;
			legoGlobs.textImageWindow = Gods98::TextWindow_Create(legoGlobs.fontTextWindow, &textImageRect_o, 0x400);

			textPauseTime_e = Config_GetRealValue(legoConfig_j, Main_ID("TextPauseTime"));
			textPauseTime_e *= STANDARD_FRAMERATE;
			Text_Load(legoGlobs.textOnlyWindow, legoGlobs.textImageWindow, 316, 425, textPauseTime_e);

			msgPanelRect1.x = 55.0f;
			msgPanelRect1.y = 435.0f;
			msgPanelRect1.width = 325.0f;
			msgPanelRect1.height = 42.0f;
			msgPanelRect2.x = 55.0f;
			msgPanelRect2.y = 363.0f;
			msgPanelRect2.width = 325.0f;
			msgPanelRect2.height = 140.0f;
			Text_Initialise("Interface\\MessagePanel\\MsgPanel.bmp", 42, 409, 338, &msgPanelRect1, &msgPanelRect2, 20.0f);

			if (Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_SHOWVERSION) {
				startMessage_b = Gods98::Config_GetStringValue(legoConfig_j, Main_ID("StartMessage"));
				versionString_d = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("Version"));
				if (startMessage_b) {
					startMessage_b = Front_Util_StringReplaceChar(startMessage_b, '_', ' ');
					if (versionString_d) Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\n%s (%s)", startMessage_b, versionString_d);
					else Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\n%s", startMessage_b);
					free2(startMessage_b);
				}
			}

			if (Front_IsFrontEndEnabled() && Front_IsIntrosEnabled()) {
				Front_PlayIntroMovie("LegoAvi", (Gods98::noinline(Main_ProgrammerMode)() != 0));
				Front_PlayIntroSplash("DDILogo", true, "DDILogoTime");
				Front_PlayIntroMovie("DDIAvi", true);
				Front_PlayIntroMovie("RRAvi", true);
				Front_PlayIntroSplash("LMILogo", (Gods98::noinline(Main_ProgrammerMode)() != 0), "LMILogoTime");
			}

			SFX_Initialise();

			progressBar_c = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("ProgressBar"));
			loadScreen_g = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("LoadScreen"));
			shutdownScreen_d = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("ShutdownScreen"));
			progressWindow_m = (uchar8*)Gods98::Config_GetStringValue(legoConfig_j, Main_ID("ProgressWindow"));
			loadingText = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("LoadingText"));

			if (progressWindow_m) {
				progressWindow_m[0] = (uchar8)std::toupper(progressWindow_m[0]);
				switch (progressWindow_m[0]) {
				case 'U': progressDir_o = DIRECTION_UP;     break;
				case 'R': progressDir_o = DIRECTION_RIGHT;  break;
				case 'D': progressDir_o = DIRECTION_DOWN;   break;
				case 'L': progressDir_o = DIRECTION_LEFT;   break;
				default:  progressDir_o = DIRECTION__COUNT; break;
				}
				if (Gods98::Util_Tokenise((char*)progressWindow_m, progressParts_f, ",") == 4 && progressWindow_m[1] == ':' && progressDir_o != DIRECTION__COUNT) {
					progressRect_o.x = (real32)std::atoi(progressParts_f[0] + 2);
					progressRect_o.y = (real32)std::atoi(progressParts_f[1]);
					progressRect_o.width = (real32)std::atoi(progressParts_f[2]);
					progressRect_o.height = (real32)std::atoi(progressParts_f[3]);
				}
			}
			else progressBar_c = nullptr;
			free2(progressWindow_m);

			Loader_Initialise(loadScreen_g, shutdownScreen_d, legoGlobs.fontStandard,
							  (Gods98::Sound_IsInitialised() ? "LoaderProfile.txt" : "LoaderProfileNoSound.txt"),
							  progressDir_o, progressBar_c, &progressRect_o, loadingText);
			Loader_display_loading_bar("Game Data");

			legoGlobs.cameraMain = Camera_Create(legoGlobs.rootCont, LegoCamera_Top);
			if (legoGlobs.cameraMain) {
			legoGlobs.cameraFP = Camera_Create(legoGlobs.rootCont, LegoCamera_FP);
			if (legoGlobs.cameraFP) {
			legoGlobs.cameraTrack = Camera_Create(legoGlobs.rootCont, LegoCamera_Radar);
			if (legoGlobs.cameraTrack) {
			legoGlobs.viewMain = Gods98::Viewport_Create(0.0f, 0.0f, 1.0f, 1.0f, legoGlobs.cameraMain->contCam);
			if (legoGlobs.viewMain) {
			legoGlobs.viewTrack = Gods98::Viewport_CreatePixel(16, 13, 151, 151, legoGlobs.cameraTrack->contCam);
			if (legoGlobs.viewTrack) {

			if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("StreamNERPSSpeach"))) legoGlobs.flags1 |= GAME1_STREAMNERPSSPEACH;
			if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("ShowDebugToolTips")) || Gods98::noinline(Main_ProgrammerMode)()) legoGlobs.flags2 |= GAME2_SHOWDEBUGTOOLTIPS;
			if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("AllowDebugKeys")) || Gods98::noinline(Main_ProgrammerMode)()) legoGlobs.flags2 |= GAME2_ALLOWDEBUGKEYS;
			if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("AllowEditMode")) || Gods98::noinline(Main_ProgrammerMode)()) legoGlobs.flags2 |= GAME2_ALLOWEDITMODE;

			Gods98::Config_GetRGBValue(legoConfig_j, Main_ID("PowerCrystalRGB"),
									   &legoGlobs.PowerCrystalRGB.r, &legoGlobs.PowerCrystalRGB.g, &legoGlobs.PowerCrystalRGB.b);
			Gods98::Config_GetRGBValue(legoConfig_j, Main_ID("UnpoweredCrystalRGB"),
									   &legoGlobs.UnpoweredCrystalRGB.r, &legoGlobs.UnpoweredCrystalRGB.g, &legoGlobs.UnpoweredCrystalRGB.b);

			Lego_LoadSamples(legoConfig_j, !(Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_REDUCESAMPLES));
			Lego_LoadSurfaceTypeDescriptions_sound(legoConfig_j, legoGlobs.gameName);
			Priorities_LoadPositions(legoConfig_j, legoGlobs.gameName);
			Priorities_LoadImages(legoConfig_j, legoGlobs.gameName);
			Lego_LoadToolTipInfos(legoConfig_j, legoGlobs.gameName);
			Object_LoadToolNames(legoConfig_j, legoGlobs.gameName);
			Panel_RotationControl_Initialise(legoConfig_j, legoGlobs.gameName);

			sharedDir_p = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("SharedObjects"));
			Gods98::Lws_Initialise(sharedDir_p, (Gods98::LwsFindSFXIDFunc)SFX_GetType,
								   (Gods98::LwsPlaySample3DFunc)SFX_Random_PlaySound3DOnFrame, (Gods98::LwsSoundEnabledFunc)SFX_IsSoundOn);
			sharedDir_p = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("SharedTextures"));
			if (sharedDir_p) Gods98::Container_SetSharedTextureDirectory(sharedDir_p);
			Gods98::Mesh_Initialise(sharedDir_p);

			std::sprintf(buttonBuffer_f, "NextButton%ix%i", Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
			buttonName = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID(buttonBuffer_f));
			if (buttonName) {
				legoGlobs.NextButtonImage = Gods98::Image_LoadBMP(buttonName);
				if (legoGlobs.NextButtonImage) {
					Gods98::Image_SetupTrans(legoGlobs.NextButtonImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
					std::sprintf(buttonBuffer_f, "NextButtonPos%ix%i", Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
					buttonPos_p = Gods98::Config_GetStringValue(legoConfig_j, Main_ID(buttonBuffer_f));
					if (buttonPos_p) {
						if (Gods98::Util_Tokenise(buttonPos_p, buttonParts_a, ",") == 2) {
							legoGlobs.NextButtonPos.x = (real32)std::atof(buttonParts_a[0]);
							legoGlobs.NextButtonPos.y = (real32)std::atof(buttonParts_a[1]);
						}
						free2(buttonPos_p);
					}
				}
			}

			std::sprintf(buttonBuffer_f, "BackButton%ix%i", Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
			buttonName = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID(buttonBuffer_f));
			if (buttonName) {
				legoGlobs.RepeatButtonImage = Gods98::Image_LoadBMP(buttonName);
				if (legoGlobs.RepeatButtonImage) {
					Gods98::Image_SetupTrans(legoGlobs.RepeatButtonImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
					std::sprintf(buttonBuffer_f, "BackButtonPos%ix%i", Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
					buttonPos_p = Gods98::Config_GetStringValue(legoConfig_j, Main_ID(buttonBuffer_f));
					if (buttonPos_p) {
						if (Gods98::Util_Tokenise(buttonPos_p, buttonParts_a, ",") == 2) {
							legoGlobs.RepeatButtonPos.x = (real32)std::atof(buttonParts_a[0]);
							legoGlobs.RepeatButtonPos.y = (real32)std::atof(buttonParts_a[1]);
						}
						free2(buttonPos_p);
					}
				}
			}

			buttonName = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("BackArrow"));
			if (buttonName) {
				legoGlobs.BackArrowImage = Gods98::Image_LoadBMP(buttonName);
				if (legoGlobs.BackArrowImage) {
					Gods98::Image_SetupTrans(legoGlobs.BackArrowImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
				}
			}

			NERPs_SetHasNextButton((legoGlobs.NextButtonImage != nullptr));

			if (Lego_LoadLighting() && Lego_LoadGraphicsSettings() && Lego_LoadUpgradeTypes() &&
				Lego_LoadVehicleTypes() && Lego_LoadMiniFigureTypes() && Lego_LoadRockMonsterTypes() &&
				Lego_LoadBuildingTypes())
			{
				camMaxSpeed_f = Config_GetRealValue(legoConfig_j, Main_ID("CameraSpeed"));
				camDeceleration_h = Config_GetRealValue(legoConfig_j, Main_ID("CameraDropOff"));
				camAcceleration = Config_GetRealValue(legoConfig_j, Main_ID("CameraAcceleration"));
				mouseScrollIndent_o = Config_GetIntValue(legoConfig_j, Main_ID("MouseScrollIndent"));
				Camera_InitCameraMovements(camMaxSpeed_f, camDeceleration_h, camAcceleration, mouseScrollIndent_o);

				if ((minDist3D_l = Config_GetRealValue(legoConfig_j, Main_ID("MinDistFor3DSoundsOnTopView"))) != 0.0f)
					legoGlobs.MinDistFor3DSoundsOnTopView = minDist3D_l;
				else
					legoGlobs.MinDistFor3DSoundsOnTopView = 150.0f;

				if ((maxDist3D_d = Config_GetRealValue(legoConfig_j, Main_ID("MaxDistFor3DSounds"))) != 0.0f)
					Gods98::Sound3D_SetMaxDist(maxDist3D_d);

				Gods98::Sound3D_SetRollOffFactor(1.0f);
				if ((rollOff3D = Config_GetRealValue(legoConfig_j, Main_ID("RollOffFor3DSounds"))) != 0.0f)
					Gods98::Sound3D_SetRollOffFactor(rollOff3D);

				legoGlobs.selectPlace = SelectPlace_Create(legoGlobs.rootCont, 5.0f);
				SelectPlace_Hide(legoGlobs.selectPlace, true);

				legoGlobs.MaxReturnedCrystals = Config_GetIntValue(legoConfig_j, Main_ID("MaxReturnedCrystals"));
				if (legoGlobs.MaxReturnedCrystals == 0)
					legoGlobs.MaxReturnedCrystals = 10;

				legoGlobs.MouseScrollBorder = Config_GetIntValue(legoConfig_j, Main_ID("MouseScrollBorder"));
				if (legoGlobs.MouseScrollBorder == 0)
					legoGlobs.MouseScrollBorder = 5;

				Lego_LoadObjectNames(legoConfig_j);
				Lego_LoadObjectTheNames(legoConfig_j);

				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("HelpWindowOn"))) {
					HelpWindow_SetFont(legoGlobs.fontBriefingHi);
					HelpWindow_Initialise(legoConfig_j, legoGlobs.gameName);
				}

				ObjInfo_Initialise(legoConfig_j, legoGlobs.gameName);
				LightEffects_Load(legoConfig_j, legoGlobs.gameName);
				Stats_Initialise(legoConfig_j, legoGlobs.gameName);
				Dependencies_Initialise(legoConfig_j, legoGlobs.gameName);
				Bubble_LoadBubbles(legoConfig_j);
				Encyclopedia_Initialise(legoConfig_j, legoGlobs.gameName);
				LegoObject_LoadObjTtsSFX(legoConfig_j, legoGlobs.gameName);
				Weapon_Initialise(legoConfig_j, legoGlobs.gameName);

				legoGlobs.viewMode = ViewMode_Top;

				Gods98::Sound3D_MakeListener(legoGlobs.cameraMain->contListener->masterFrame);
				Gods98::Sound3D_SetMinDistForAtten(legoGlobs.MinDistFor3DSoundsOnTopView);

				mindist = Config_GetRealValue(legoConfig_j, Main_ID("mindist"));
				maxdist = Config_GetRealValue(legoConfig_j, Main_ID("maxdist"));
				mintilt_e = Gods98::Config_GetAngle(legoConfig_j, Main_ID("mintilt"));
				maxtilt_l = Gods98::Config_GetAngle(legoConfig_j, Main_ID("maxtilt"));
				Camera_SetZoomRange(legoGlobs.cameraMain, mindist, maxdist);
				Camera_SetTiltRange(legoGlobs.cameraMain, mintilt_e, maxtilt_l);

				legoGlobs.TVClipDist = Config_GetRealValue(legoConfig_j, Main_ID("tvclipdist"));
				Gods98::Viewport_SetBackClip(legoGlobs.viewMain, legoGlobs.TVClipDist);
				Gods98::Viewport_SetBackClip(legoGlobs.viewTrack, legoGlobs.TVClipDist);

				legoGlobs.DynamiteDamageRadius = Config_GetRealValue(legoConfig_j, Main_ID("DynamiteDamageRadius"));
				legoGlobs.DynamiteMaxDamage = Config_GetRealValue(legoConfig_j, Main_ID("DynamiteMaxDamage"));
				legoGlobs.DynamiteWakeRadius = Config_GetRealValue(legoConfig_j, Main_ID("DynamiteWakeRadius"));
				legoGlobs.BirdScarerRadius = Config_GetRealValue(legoConfig_j, Main_ID("BirdScarerRadius"));

				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("MusicOn"))) legoGlobs.flags2 |= GAME2_MUSICREADY;

				legoGlobs.CDStartTrack = Config_GetIntValue(legoConfig_j, Main_ID("CDStartTrack"));
				if (legoGlobs.CDStartTrack == 0)
					legoGlobs.CDStartTrack = 2;

				legoGlobs.CDTracks = Config_GetIntValue(legoConfig_j, Main_ID("CDTracks"));
				if (legoGlobs.CDTracks == 0) {
					legoGlobs.flags2 &= ~GAME2_MUSICREADY;
					legoGlobs.CDTracks = 1;
				}

				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("SoundOn"))) legoGlobs.flags1 |= GAME1_USESFX;

				legoGlobs.flags1 |= (GAME1_USEDETAIL|GAME1_DDRAWCLEAR|GAME1_RENDERPANELS|GAME1_DYNAMICPM);
				if (!Config_GetBoolOrTrue(legoConfig_j, Main_ID("Clear"))) legoGlobs.flags1 &= ~GAME1_DDRAWCLEAR;
				if (!Config_GetBoolOrTrue(legoConfig_j, Main_ID("Panels"))) legoGlobs.flags1 &= ~GAME1_RENDERPANELS;
				if (!Config_GetBoolOrTrue(legoConfig_j, Main_ID("WallProMeshes"))) legoGlobs.flags1 &= ~GAME1_USEDETAIL;
				if (!Config_GetBoolOrTrue(legoConfig_j, Main_ID("DynamicPM"))) legoGlobs.flags1 &= ~GAME1_DYNAMICPM;

				legoGlobs.HPBlocks = Config_GetIntValue(legoConfig_j, Main_ID("HPBlocks"));

				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("OnlyBuildOnPaths"))) legoGlobs.flags1 |= GAME1_ONLYBUILDONPATHS;
				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("AlwaysRockFall"))) legoGlobs.flags1 |= GAME1_ALWAYSROCKFALL;

				if ((legoGlobs.MiniFigureRunAway = Config_GetRealValue(legoConfig_j, Main_ID("MiniFigureRunAway"))) == 0.0f)
					legoGlobs.MiniFigureRunAway = 10.0f;

				if ((legoGlobs.DrainTime = Config_GetRealValue(legoConfig_j, Main_ID("DrainTime"))) == 0.0f)
					legoGlobs.DrainTime = 10.0f;
				legoGlobs.DrainTime *= STANDARD_FRAMERATE;

				legoGlobs.ReinforceHits = Config_GetIntValue(legoConfig_j, Main_ID("ReinforceHits"));
				if (legoGlobs.ReinforceHits == 0)
					legoGlobs.ReinforceHits = 4;

				legoGlobs.MedPolyRange = Config_GetRealValue(legoConfig_j, Main_ID("MedPolyRange"));
				legoGlobs.HighPolyRange = Config_GetRealValue(legoConfig_j, Main_ID("HighPolyRange"));
				legoGlobs.MinEnergyForEat = Config_GetRealValue(legoConfig_j, Main_ID("MinEnergyForEat"));

				Lego_LoadMiscObjects(legoConfig_j);

				pointersArray_m = Gods98::Config_FindArray(legoConfig_j, Lego_ID("Pointers"));
				Pointer_Load(pointersArray_m);
				Pointer_SetCurrent_IfTimerFinished(Pointer_Standard);

				if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
					// Message_Argument is passed by value as a plain 32-bit word (its constructor is not inlined here).
					typedef void (__cdecl* RegisterHotKeyFunc)(Gods98::Keys, Message_Type, LegoObject*, uint32, const Point2I*);
					((RegisterHotKeyFunc)Message_RegisterHotKeyEvent)(Gods98::Keys::KEY_ONE, Message_FirstPerson, nullptr, 0, nullptr);
					((RegisterHotKeyFunc)Message_RegisterHotKeyEvent)(Gods98::Keys::KEY_TWO, Message_FirstPerson, nullptr, 1, nullptr);
					((RegisterHotKeyFunc)Message_RegisterHotKeyEvent)(Gods98::Keys::KEY_FOUR, Message_TrackObject, nullptr, 0, nullptr);
					((RegisterHotKeyFunc)Message_RegisterHotKeyEvent)(Gods98::Keys::KEY_THREE, Message_TopView, nullptr, 0, nullptr);
				}

				Smoke_LoadTextures("MiscAnims\\Smoke", "Smoke", 3);
				DamageText_LoadTextures("Interface\\FONTS\\HealthFont", "a000_");

				dialogCenter_d.x = 0.0f;
				dialogCenter_d.y = 0.0f;

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "Image"));
				if (dialogStr_n) {
					legoGlobs.DialogImage = Gods98::Image_LoadBMP(dialogStr_n);
					if (legoGlobs.DialogImage) {
						Gods98::Image_SetupTrans(legoGlobs.DialogImage, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
						dialogCenter_d.x = (real32)(Gods98::noinline(appWidth)() / 2) - (legoGlobs.DialogImage->width / 2);
						dialogCenter_d.y = (real32)(Gods98::noinline(appHeight)() / 2) - (legoGlobs.DialogImage->height / 2);
					}
				}

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "TitleWindow"));
				if (dialogStr_n) {
					numParts_o = Gods98::Util_Tokenise(dialogStr_n, windowParts, "|");
					if (numParts_o == 4) {
						windowRect_d.x = (real32)std::atoi(windowParts[0]) + dialogCenter_d.x;
						windowRect_d.y = (real32)std::atoi(windowParts[1]) + dialogCenter_d.y;
						windowRect_d.width = (real32)std::atoi(windowParts[2]);
						windowRect_d.height = (real32)std::atoi(windowParts[3]);
						legoGlobs.DialogTextWndTitle = Gods98::TextWindow_Create(legoGlobs.fontBriefingHi, &windowRect_d, 0x40);
					}
				}

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "TextWindow"));
				if (dialogStr_n) {
					numParts_o = Gods98::Util_Tokenise(dialogStr_n, windowParts, "|");
					if (numParts_o == 4) {
						windowRect_d.x = (real32)std::atoi(windowParts[0]) + dialogCenter_d.x;
						windowRect_d.y = (real32)std::atoi(windowParts[1]) + dialogCenter_d.y;
						windowRect_d.width = (real32)std::atoi(windowParts[2]);
						windowRect_d.height = (real32)std::atoi(windowParts[3]);
						legoGlobs.DialogTextWndMessage = Gods98::TextWindow_Create(legoGlobs.fontBriefingLo, &windowRect_d, 0x100);
					}
				}

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "OkWindow"));
				if (dialogStr_n) {
					numParts_o = Gods98::Util_Tokenise(dialogStr_n, windowParts, "|");
					if (numParts_o == 4) {
						windowRect_d.x = (real32)std::atoi(windowParts[0]) + dialogCenter_d.x;
						windowRect_d.y = (real32)std::atoi(windowParts[1]) + dialogCenter_d.y;
						windowRect_d.width = (real32)std::atoi(windowParts[2]);
						windowRect_d.height = (real32)std::atoi(windowParts[3]);
						legoGlobs.DialogTextWndOK = Gods98::TextWindow_Create(legoGlobs.fontBriefingLo, &windowRect_d, 0x100);
					}
				}

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "CancelWindow"));
				if (dialogStr_n) {
					numParts_o = Gods98::Util_Tokenise(dialogStr_n, windowParts, "|");
					if (numParts_o == 4) {
						windowRect_d.x = (real32)std::atoi(windowParts[0]) + dialogCenter_d.x;
						windowRect_d.y = (real32)std::atoi(windowParts[1]) + dialogCenter_d.y;
						windowRect_d.width = (real32)std::atoi(windowParts[2]);
						windowRect_d.height = (real32)std::atoi(windowParts[3]);
						legoGlobs.DialogTextWndCancel = Gods98::TextWindow_Create(legoGlobs.fontBriefingLo, &windowRect_d, 0x100);
					}
				}

				dialogStr_n = Gods98::Config_GetStringValue(legoConfig_j, Lego_ID("Dialog", "ContrastOverlay"));
				if (dialogStr_n) {
					legoGlobs.DialogContrastOverlay = Gods98::Image_LoadBMP(dialogStr_n);
					if (legoGlobs.DialogContrastOverlay) {
						Gods98::Image_SetupTrans(legoGlobs.DialogContrastOverlay, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
					}
				}

				legoGlobs.flags1 |= (GAME1_RADARON|GAME1_RADAR_TRACKOBJECTVIEW);

				Gods98::File_ErrorFile((const char*)legoGlobs.rootCont, "animtex\\dirt"); // Dust_Setup (logging removed)

				legoGlobs.radarZoom = 15.0f;
				legoGlobs.radarScreenRect.x = 16.0f;
				legoGlobs.radarScreenRect.y = 13.0f;
				legoGlobs.radarScreenRect.width = 151.0f;
				legoGlobs.radarScreenRect.height = 151.0f;

				Effect_Load_RockFallStylesAll(legoConfig_j, legoGlobs.gameName, legoGlobs.rootCont);

				Lego_LoadToolTips(legoConfig_j);
				Object_LoadToolTipIcons(legoConfig_j);
				Lego_LoadUpgradeNames(legoConfig_j);
				Lego_LoadInfoMessages(legoConfig_j);
				Info_SetOverFlowImageFile("Interface\\MessageTabs\\infoOverFlow.bmp");
				Lego_LoadTextMessages(legoConfig_j);

				Lego_LoadPanels(legoConfig_j, Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
				Panel_Crystals_Initialise("Interface\\RightPanel\\SmallCrystal.bmp", "Interface\\RightPanel\\UsedCrystal.bmp", "Interface\\RightPanel\\NoSmallCrystal.bmp");
				Panel_AirMeter_Initialise("Interface\\AirMeter\\msgpanel_air_juice.bmp", 85, 6, 236, "Interface\\AirMeter\\msgpanel_noair.bmp", 21, 0);
				Panel_CryOreSideBar_Initialise("Interface\\RightPanel\\crystalsidebar_ore.bmp", 615, 434, 423);

				Lego_LoadPanelButtons(legoConfig_j, Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
				Lego_LoadTutorialIcon(legoConfig_j);

				Interface_InitBuildItems();
				Interface_LoadMenuItems(legoConfig_j, legoGlobs.gameName);
				Interface_LoadItemPanels(legoConfig_j, legoGlobs.gameName);
				Interface_LoadPlusMinusImages("Interface\\Dependencies\\+.bmp", "Interface\\Dependencies\\=.bmp");

				Reward_LoadGraphics(legoConfig_j, legoGlobs.gameName);
				Reward_Initialise();

				Panel_LoadInterfaceButtons_ScrollInfo();
				Panel_Button_Hide(Panel_Radar, PanelButton_Radar_ZoomIn, true);
				Panel_Button_Hide(Panel_Radar, PanelButton_Radar_ZoomOut, true);

				Front_ResetSaveNumber();
				if (Front_IsFrontEndEnabled()) Front_Initialise(legoGlobs.config);

				Advisor_Initialise(legoGlobs.gameName, legoGlobs.cameraMain, legoGlobs.viewMain);
				Advisor_InitViewport(200.0f);
				Advisor_LoadAnims(legoConfig_j, legoGlobs.gameName);
				if (Config_GetBoolOrFalse(legoConfig_j, Main_ID("DisplayAdvisor"))) {
					Advisor_LoadPositions(legoConfig_j, legoGlobs.gameName, Gods98::noinline(appWidth)(), Gods98::noinline(appHeight)());
				}

				if (legoGlobs.flags1 & GAME1_USESFX) Lego_SetSoundOn(true);

				if (Gods98::noinline(Main_ProgrammerMode)() <= 2 && Config_GetBoolOrFalse(legoConfig_j, Main_ID("FrontEnd"))) {
					Loader_display_loading_bar(nullptr);
					Front_RunScreenMenuType(Menu_Screen_Title);
					if (Front_IsTriggerAppQuit()) return false;
					startLevelName_j = Front_GetSelectedLevel();
				}
				else {
					startLevelName_j = Gods98::noinline(Main_GetStartLevel)();
					if (startLevelName_j == nullptr) startLevelName_j = Gods98::Config_GetTempStringValue(legoConfig_j, Main_ID("startlevel"));
				}
				Front_LoadOptionParameters(true, false);

				if (Lego_LoadLevel((char*)startLevelName_j)) {
					SFX_Random_PlaySoundNormal(SFX_AmbientLoop, true);
					return true;
				}
			}

			Gods98::Config_Free(legoConfig_j);
			}}}}}
		}
		Gods98::Container_Shutdown();
	}
	return false;
}
#pragma optimize("", on)
#ifdef LEGORR_RESTORE_FOR_MACRO
#undef LEGORR_RESTORE_FOR_MACRO
#define for if (0) ; else for
#endif

// <LegoRR.exe @004232e0>

bool32 __cdecl LegoRR::Lego_MainLoop(real32 elapsed)
{
	bool32 keyDownT, keyDownR, keyDownAddSelection;
	real32 elapsedReal = elapsed;
	real32 elapsedWorld;
	SFX_ID airBeatSFX = SFX_NULL;

	if (Gods98::Main_ProgrammerMode() == 10 && !Lego_EndLevel()) return false;

	if (legoGlobs.flags1 & GAME1_FREEZEINTERFACE) elapsed = 0.0f;

	Lego_HandleRenameInput(elapsedReal);

	legoGlobs.elapsedAbs = elapsed;
	if (legoGlobs.viewMode == ViewMode_FP && Gods98::Main_ProgrammerMode() < 2) elapsedWorld = elapsed;
	else elapsedWorld = noinline(Lego_GetGameSpeed)() * elapsed;

	Teleporter_Update(elapsedWorld);
	Lego_CheckAllUnitsTeleportedUp();
	Level_UpdateEmergeTimeouts(noinline(Lego_GetLevel)(), elapsed);
	Lego_UpdateFallins(elapsedWorld);
	Lego_UpdateSlugEmergeTimer(elapsedWorld);

	if (legoGlobs.flags2 & GAME2_CALLTOARMS) {
		if (legoGlobs.cameraFP != nullptr && legoGlobs.cameraFP->contCam != nullptr &&
			legoGlobs.dirLightCallToArms != nullptr && !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE))
		{
			Gods98::Container_Hide(legoGlobs.dirLightCallToArms, false);
			Gods98::Container_AddRotation(legoGlobs.dirLightCallToArms, Gods98::Container_Combine::After, 0.0f, 1.0f, 0.0f, elapsed * 0.1f);
		}
	}
	else if (legoGlobs.cameraFP != nullptr && legoGlobs.cameraFP->contCam != nullptr && legoGlobs.dirLightCallToArms != nullptr) {
		Gods98::Container_Hide(legoGlobs.dirLightCallToArms, true);
	}

	if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE) && ((legoGlobs.flags1 & GAME1_CAMERAGOTO) || legoGlobs.gotoSmooth)) {
		if (legoGlobs.gotoSmooth) {
			real32 smoothSpeed = (1.0f / elapsed) * 5.0f;
			Vector3F camPos;
			Point2F diff;
			Gods98::Container_GetPosition(legoGlobs.cameraMain->cont3, nullptr, &camPos);
			legoGlobs.gotoNewPos.x = ((camPos.x * smoothSpeed) + legoGlobs.gotoTargetPos.x) / (smoothSpeed + 1.0f);
			legoGlobs.gotoNewPos.y = ((camPos.y * smoothSpeed) + legoGlobs.gotoTargetPos.y) / (smoothSpeed + 1.0f);
			diff.x = legoGlobs.gotoNewPos.x - camPos.x;
			diff.y = legoGlobs.gotoNewPos.y - camPos.y;
			if ((real32)std::sqrt((diff.x * diff.x) + (diff.y * diff.y)) < 2.0f) legoGlobs.gotoSmooth = false;
		}
		Camera_SetTopdownPosition(legoGlobs.cameraMain, legoGlobs.gotoNewPos.x, legoGlobs.gotoNewPos.y);
		legoGlobs.flags1 &= ~GAME1_CAMERAGOTO;
	}

	if (legoGlobs.flags1 & GAME1_LEVELSTART) {
		elapsedWorld = 1.0f;
		legoGlobs.flags1 &= ~GAME1_LEVELSTART;
	}

	if (!Lego_HandleKeys(elapsedWorld, elapsed, &keyDownT, &keyDownR, &keyDownAddSelection)) return false;

	if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) Lego_HandleRadarInput();

	AITask_UpdateAll(elapsedWorld);
	Level_UpdateEffects(legoGlobs.currLevel, elapsedWorld);
	DamageText_UpdateAll(elapsed);
	LegoObject_UpdateAll(elapsedWorld);
	Weapon_Update(elapsedWorld);
	Erosion_Update(elapsedWorld);
	Level_BlockActivity_UpdateAll(legoGlobs.currLevel, elapsedWorld);
	Message_Update();
	Camera_Update(legoGlobs.cameraMain, legoGlobs.currLevel, elapsed, elapsedWorld);
	Camera_Update(legoGlobs.cameraTrack, legoGlobs.currLevel, elapsed, elapsedWorld);
	Camera_Update(legoGlobs.cameraFP, legoGlobs.currLevel, elapsed, elapsedWorld);
	Construction_UpdateAll(elapsedWorld);
	Interface_UpdateHoverSound(elapsedReal);
	Lego_UpdateVisibleBlocks(elapsed, false);
	LegoObject_HideAllCertainObjects();
	ElectricFence_UpdateAll(elapsedWorld);
	Lego_HandleWorld(elapsedReal, elapsed, keyDownT, keyDownR, keyDownAddSelection);
	Map3D_Update(legoGlobs.currLevel->map, elapsedWorld);
	Water_Update(legoGlobs.currLevel, elapsedWorld);
	Gods98::Sound3D_UpdateListener();
	Smoke_Update(elapsedWorld);
	SpiderWeb_Update(elapsedWorld);
	LightEffects_Update(elapsedWorld);
	Info_UpdateTimers(elapsedReal);

	if (legoGlobs.randomFallins) Fallin_Update(elapsedWorld);

	if ((legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) && (Gods98::INPUT.Key_Map[Gods98::Keys::KEY_F6] && (Gods98::INPUT.prevKey_Map[Gods98::Keys::KEY_F6] ^ Gods98::INPUT.Key_Map[Gods98::Keys::KEY_F6]))) {
		legoGlobs.randomFallins = !legoGlobs.randomFallins;
		Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\nFallin Mode %s", (legoGlobs.randomFallins ? "On" : "Off"));
	}

	Gods98::Container_Hide(legoGlobs.ambientLight, false);

	if (legoGlobs.viewMode == ViewMode_Top) {
		if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) Gods98::Container_Hide(legoGlobs.rootSpotlight, false);
		Gods98::Container_Hide(legoGlobs.spotlightTop, false);
		Gods98::Viewport_Clear(legoGlobs.viewMain, true);
		Gods98::Viewport_Render(legoGlobs.viewMain, legoGlobs.rootCont, elapsed);
		Gods98::Container_Hide(legoGlobs.spotlightTop, true);
		Gods98::Container_Hide(legoGlobs.rootSpotlight, true);
	}
	else if (legoGlobs.viewMode == ViewMode_FP) {
		Roof_Hide(false);
		Roof_Update();
		LegoObject_FP_SetRanges(legoGlobs.objectFP, legoGlobs.cameraFP->contCam, legoGlobs.MedPolyRange, legoGlobs.HighPolyRange, true);
		LegoObject_SwapPolyFP(legoGlobs.objectFP, Camera_GetFPCameraFrame(legoGlobs.cameraFP), true);
		Lego_UpdateSceneFog(true, elapsedWorld);
		if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) {
			Gods98::Container_Hide(legoGlobs.pointLightFP, false);
			if (legoGlobs.dirLightFP != nullptr) {
				Gods98::Container_AddRotation(legoGlobs.dirLightFP, Gods98::Container_Combine::After, 0.0f, 1.0f, 0.0f, elapsed * 0.01f);
				Gods98::Container_Hide(legoGlobs.dirLightFP, false);
			}
		}
		Gods98::Viewport_Clear(legoGlobs.viewMain, true);
		Gods98::Viewport_Render(legoGlobs.viewMain, legoGlobs.rootCont, elapsed);
		Gods98::Container_Hide(legoGlobs.pointLightFP, true);
		if (legoGlobs.dirLightFP != nullptr) Gods98::Container_Hide(legoGlobs.dirLightFP, true);
		Lego_UpdateSceneFog(false, elapsedWorld);
		LegoObject_SwapPolyFP(legoGlobs.objectFP, Camera_GetFPCameraFrame(legoGlobs.cameraFP), false);
		LegoObject_FP_SetRanges(legoGlobs.objectFP, nullptr, 0.0f, 0.0f, false);
		Roof_HideAllVisibleBlocks();
		Roof_Hide(true);
		Level_RemoveAll_ProMeshes();
	}

	Gods98::Container_Hide(legoGlobs.ambientLight, true);

	if (Panel_IsFullyOpen(Panel_Radar)) legoGlobs.flags1 |= GAME1_RADARON;
	else legoGlobs.flags1 &= ~GAME1_RADARON;

	if (legoGlobs.viewMode == ViewMode_Top) {
		Lego_DrawAllSelectedUnitBoxes(legoGlobs.viewMain);
		Lego_DrawAllLaserTrackerBoxes(legoGlobs.viewMain);
		Encyclopedia_DrawSelectBox(legoGlobs.viewMain);
	}
	Lego_DrawDragSelectionBox(legoGlobs.currLevel);

	if (!(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) Bubble_DrawAllObjInfos(elapsed);

	if ((legoGlobs.flags1 & GAME1_RADARON) && (legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTVIEW)) {
		Gods98::Viewport_Clear(legoGlobs.viewTrack, true);
		if (!(legoGlobs.flags1 & GAME1_RADAR_NOTRACKOBJECT)) {
			Lego_UpdateVisibleBlocks(elapsedWorld, true);
			LegoObject_HideAllCertainObjects();
			Gods98::Container_Hide(legoGlobs.spotlightTrack, false);
			if (legoGlobs.cameraFP != nullptr && legoGlobs.cameraFP->contCam != nullptr && legoGlobs.dirLightCallToArms != nullptr) {
				Gods98::Container_Hide(legoGlobs.dirLightCallToArms, true);
			}
			Gods98::Viewport_Render(legoGlobs.viewTrack, legoGlobs.rootCont, elapsed);
			Gods98::Container_Hide(legoGlobs.spotlightTrack, true);
			Map3D_HideVisibleBlocksList(legoGlobs.currLevel->map);
		}
	}

	Gods98::Graphics_Finalise3D();
	Smoke_HideAll(true);
	SFX_Update(elapsedReal);

	if (legoGlobs.viewMode == ViewMode_Top && !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE)) {
		Level_UpdateTutorialBlockFlashing(legoGlobs.currLevel, legoGlobs.viewMain, elapsedWorld, elapsed);
		NERPsRuntime_DrawTutorialIcon(legoGlobs.currLevel, legoGlobs.viewMain, elapsedWorld, elapsed);
	}

	Map3D_HideVisibleBlocksList(legoGlobs.currLevel->map);

	{
		const bool32 inRadarMapView = ((legoGlobs.flags1 & GAME1_RADARON) && (legoGlobs.flags1 & GAME1_RADAR_MAPVIEW));
		if (inRadarMapView) Lego_DrawRadarMap();
		LegoObject_UpdateAllRadarSurvey(elapsedWorld, inRadarMapView);
	}

	if (legoGlobs.flags1 & GAME1_RENDERPANELS) {
		// Left uninitialised as in the original (the exe passes whatever is in the slot when there is no level).
		uint32 crystalsTotal, crystalsFree;
		if (!(legoGlobs.flags1 & GAME1_RADARON)) Panel_Draw(Panel_RadarFill, elapsed);
		Panel_Draw(Panel_Radar, elapsed);
		if ((legoGlobs.flags1 & GAME1_RADARON) && (legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTVIEW) &&
			!(legoGlobs.flags1 & GAME1_RADAR_NOTRACKOBJECT))
		{
			Panel_Draw(Panel_RadarOverlay, elapsed);
		}
		Panel_Draw(Panel_MessagesSide, elapsed);
		Panel_Draw(Panel_CameraControl, elapsed);
		Panel_Draw(Panel_TopPanel, elapsed);
		Panel_Draw(Panel_PriorityList, elapsed);
		Priorities_Draw();
		Panel_Draw(Panel_Encyclopedia, elapsed);
		Encyclopedia_Update(elapsed);
		if (!(legoGlobs.flags2 & GAME2_INMENU)) Interface_DrawCurrentMenu();
		Interface_UpdateFlashAndSlide(elapsed);
		Panel_Draw(Panel_CrystalSideBar, elapsed);
		Panel_Crystals_Draw((legoGlobs.currLevel ? legoGlobs.currLevel->crystals : crystalsTotal),
							(legoGlobs.currLevel ? (legoGlobs.currLevel->crystals - legoGlobs.currLevel->crystalsDrained) : crystalsFree),
							elapsedWorld);
		Panel_CryOreSideBar_Draw();
		Panel_PrintF(Panel_CrystalSideBar, legoGlobs.fontToolTip, 16, 469, true, "%i",
					 (legoGlobs.currLevel->ore + (legoGlobs.currLevel->studs * 5)));
		Panel_Draw(Panel_Information, elapsed);
		ScrollInfo_Update(false);
		Info_DrawPanel(elapsed);
		Panel_Draw(Panel_InfoDock, elapsed);
		Info_Draw(elapsed);
	}

	HelpWindow_Draw();
	if (Objective_IsShowing()) Advisor_Update(elapsedReal);
	else Advisor_Update(elapsed);
	Gods98::Sound_Update(legoGlobs.flags1 & GAME1_MUSICPLAYING);

	if (!(legoGlobs.flags1 & GAME1_DEBUG_NONERPS)) NERPsRuntime_Execute(elapsed);

	Objective_Update(legoGlobs.textOnlyWindow, legoGlobs.currLevel, elapsedWorld, elapsedReal);

	if (Gods98::Main_ProgrammerMode() < 2) {
		if (legoGlobs.currLevel->MaxStolen != 0 && (uint32)legoGlobs.currLevel->crystalsStolen >= legoGlobs.currLevel->MaxStolen) {
			Objective_SetStatus(LevelStatus::LEVELSTATUS_FAILED_CRYSTALS);
		}
		if (LegoObject_GetLevelObjectsBuilt(LegoObject_Path, (LegoObject_ID)0, 0, true) == 0) {
			uint32 pilotsPresent = 0;
			for (uint32 lvl = 0; lvl < Stats_GetLevels(LegoObject_MiniFigure, LegoObject_ID_Pilot); lvl++) {
				pilotsPresent += LegoObject_GetLevelObjectsBuilt(LegoObject_MiniFigure, LegoObject_ID_Pilot, lvl, true);
			}
			if (pilotsPresent == 0 && noinline(Lego_GetLevel)()->status == LevelStatus::LEVELSTATUS_INCOMPLETE) {
				Objective_SetStatus(LevelStatus::LEVELSTATUS_FAILED);
			}
		}
	}

	Text_Update(elapsed);

	if ((legoGlobs.flags2 & GAME2_MENU_HASNEXT) && legoGlobs.NextButtonImage != nullptr) {
		Gods98::Image_DisplayScaled(legoGlobs.NextButtonImage, nullptr, &legoGlobs.menuNextPoint, nullptr);
	}
	if ((legoGlobs.flags2 & GAME2_MENU_HASPREVIOUS) && legoGlobs.BackArrowImage != nullptr) {
		Gods98::Image_DisplayScaled(legoGlobs.BackArrowImage, nullptr, &legoGlobs.menuPrevPoint, nullptr);
	}
	if ((legoGlobs.flags2 & GAME2_MESSAGE_HASNEXT) && legoGlobs.NextButtonImage != nullptr &&
		(!(legoGlobs.flags2 & GAME2_CAMERAMOVING) || Interface_GetFlashingState()))
	{
		Gods98::Image_DisplayScaled(legoGlobs.NextButtonImage, nullptr, &legoGlobs.NextButtonPos, nullptr);
	}
	if ((legoGlobs.flags2 & GAME2_MESSAGE_HASREPEAT) && legoGlobs.RepeatButtonImage != nullptr) {
		Gods98::Image_DisplayScaled(legoGlobs.RepeatButtonImage, nullptr, &legoGlobs.RepeatButtonPos, nullptr);
	}

	if ((legoGlobs.flags2 & GAME2_INOPTIONSMENU) && Front_IsFrontEndEnabled() && Front_Options_Update(elapsed, Menu_Modal_Options)) {
		legoGlobs.flags2 &= ~GAME2_INOPTIONSMENU;
		if (!Objective_IsShowing()) Lego_SetPaused(false, false);
		else legoGlobs.flags1 |= GAME1_PAUSED;
	}

	Lego_DrawRenameInput(elapsedReal);

	if (legoGlobs.flags1 & GAME1_PAUSED) {
		if (Front_IsFrontEndEnabled() && Front_Options_Update(elapsed, Menu_Modal_Paused)) {
			legoGlobs.flags1 ^= GAME1_PAUSED;
			if (Front_IsTriggerMissionQuit()) {
				Lego_QuitLevel();
				noinline(Lego_GetLevel)()->status = LevelStatus::LEVELSTATUS_FAILED_CRYSTALS;
				RewardQuota_CountUnits();
				if (legoGlobs.flags1 & GAME1_MUSICPLAYING) {
					legoGlobs.flags2 |= GAME2_MUSICREADY;
					Lego_SetMusicPlaying(false);
				}
			}
			else if (!Objective_IsShowing()) {
				Lego_SetPaused(false, false);
			}
		}
		else {
			Pointer_Update(elapsedReal);
			Pointer_DrawPointer(Gods98::msx(), Gods98::msy());
		}
	}
	else {
		Pointer_Update(elapsedReal);
		if (legoGlobs.renameInput == nullptr) Pointer_DrawPointer(Gods98::msx(), Gods98::msy());
	}

	if (Front_IsTriggerMissionRestart() == true || Gods98::Main_ProgrammerMode() == 11) Front_RestartLevel();

	if (legoGlobs.flags1 & GAME1_DEBUG_SHOWVERTEXMODE) {
		Gods98::Font_PrintF(legoGlobs.fontTallYellow, 10, 10, "%s mode", ((legoGlobs.flags1 & GAME1_VERTEXMODE) ? "Vertex" : "Block"));
	}

	if ((legoGlobs.flags1 & GAME1_VERTEXMODE) && legoGlobs.digVertexShowPointer) {
		Vector4F transform;
		Vector3F vertPos;
		Map3D_GetBlockFirstVertexPosition(legoGlobs.currLevel->map, legoGlobs.digVertexBlockPos.x, legoGlobs.digVertexBlockPos.y, &vertPos);
		Gods98::Viewport_Transform(legoGlobs.viewMain, &transform, &vertPos);
		transform.x /= transform.w;
		transform.y /= transform.w;
		Pointer_SetCurrent_IfTimerFinished(Pointer_Drill);
		Pointer_DrawPointer((sint32)transform.x, (sint32)transform.y);
		legoGlobs.flags1 &= ~GAME1_VERTEXLOCKONPOINTER;
	}

	ToolTip_Update(Gods98::msx(), Gods98::msy(), elapsedReal);

	if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
		if ((Gods98::INPUT.Key_Map[Gods98::Keys::KEY_FIVE] && (Gods98::INPUT.prevKey_Map[Gods98::Keys::KEY_FIVE] ^ Gods98::INPUT.Key_Map[Gods98::Keys::KEY_FIVE])) || (Gods98::INPUT.Key_Map[Gods98::Keys::KEY_SIX] && (Gods98::INPUT.prevKey_Map[Gods98::Keys::KEY_SIX] ^ Gods98::INPUT.Key_Map[Gods98::Keys::KEY_SIX])) ||
			(Gods98::INPUT.Key_Map[Gods98::Keys::KEY_SEVEN] && (Gods98::INPUT.prevKey_Map[Gods98::Keys::KEY_SEVEN] ^ Gods98::INPUT.Key_Map[Gods98::Keys::KEY_SEVEN])) || (Gods98::INPUT.Key_Map[Gods98::Keys::KEY_EIGHT] && (Gods98::INPUT.prevKey_Map[Gods98::Keys::KEY_EIGHT] ^ Gods98::INPUT.Key_Map[Gods98::Keys::KEY_EIGHT])))
		{
			gamectrlGlobs.dbgUpgradeChangeTimer = 1.0f;
		}
		if (gamectrlGlobs.dbgUpgradeChangeTimer > 0.0f) {
			uint32 unitsCount;
			LegoObject** selectedUnits = Message_GetSelectedUnits2(&unitsCount);
			if (unitsCount != 0) {
				LegoObject* primaryUnit = selectedUnits[0];
				const UpgradesModel* upgrades;
				if (primaryUnit->type == LegoObject_Building) upgrades = &primaryUnit->building->upgrades;
				else if (primaryUnit->type == LegoObject_Vehicle) upgrades = &primaryUnit->vehicle->upgrades;
				else upgrades = nullptr;
				if (upgrades != nullptr) {
					const uint32 upgLvl = upgrades->currentLevel;
					Gods98::Font_PrintF(legoGlobs.fontStandard, 0, 0, "Upgrade - (%i%i%i%i)",
										((upgLvl >> 3) & 1), ((upgLvl >> 2) & 1), ((upgLvl >> 1) & 1), (upgLvl & 1));
				}
			}
			gamectrlGlobs.dbgUpgradeChangeTimer -= 0.1f;
		}
	}

	if (updateGlobs.dripSFXTimer < 0.0f) {
		SFX_Random_PlaySoundNormal(SFX_Drip, false);
		updateGlobs.dripSFXTimer = Gods98::Maths_RandRange(75.0f, 125.0f);
	}
	if (updateGlobs.ambientSFXTimer < 0.0f) {
		SFX_Random_PlaySoundNormal(SFX_Ambient, false);
		updateGlobs.ambientSFXTimer = Gods98::Maths_RandRange(250.0f, 750.0f);
	}
	updateGlobs.dripSFXTimer -= elapsed;
	updateGlobs.ambientSFXTimer -= elapsed;

	if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
		real32 speedChange;
		speedChange = (Gods98::INPUT.Key_Map[Gods98::Keys::KEYPAD_9] ? 1.0f : (Gods98::INPUT.Key_Map[Gods98::Keys::KEYPAD_8] ? -1.0f : 0.0f));
		if (0.0f != speedChange) {
			gamectrlGlobs.dbgSpeedChangeTimer = 25.0f;
			Lego_SetGameSpeed(noinline(Lego_GetGameSpeed)() + (speedChange * elapsed * 0.01f));
			if (noinline(Lego_GetGameSpeed)() > 3.0f) Lego_SetGameSpeed(3.0f);
			if (noinline(Lego_GetGameSpeed)() < 0.0f) Lego_SetGameSpeed(0.0f);
		}
		if (gamectrlGlobs.dbgSpeedChangeTimer > 0.0f) {
			Gods98::Font_PrintF(legoGlobs.fontStandard, 10, 80, "Game Speed %0.0f%%", (double)(noinline(Lego_GetGameSpeed)() * 100.0f));
		}
		gamectrlGlobs.dbgSpeedChangeTimer -= elapsed;
	}

	if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
		if (-1.0f == updateGlobs.dbgRollOffFactorValue) {
			updateGlobs.dbgRollOffFactorValue = Gods98::Sound3D_SetRollOffFactor(-1.0f);
		}
		if (Gods98::INPUT.Key_Map[Gods98::Keys::KEY_NINE]) {
			updateGlobs.dbgRollOffFactorValue -= 0.05f;
			updateGlobs.dbgRollOffFactorValue = Gods98::Sound3D_SetRollOffFactor(updateGlobs.dbgRollOffFactorValue);
			gamectrlGlobs.dbgRollOffChangeTimer = 25.0f;
		}
		else if (Gods98::INPUT.Key_Map[Gods98::Keys::KEY_ZERO]) {
			updateGlobs.dbgRollOffFactorValue -= -0.05f; // the exe subtracts a negative constant here
			updateGlobs.dbgRollOffFactorValue = Gods98::Sound3D_SetRollOffFactor(updateGlobs.dbgRollOffFactorValue);
			gamectrlGlobs.dbgRollOffChangeTimer = 25.0f;
		}
		if (gamectrlGlobs.dbgRollOffChangeTimer > 0.0f) {
			Gods98::Font_PrintF(legoGlobs.fontStandard, 10, 80, "3D sound fall off: %f", (double)updateGlobs.dbgRollOffFactorValue);
		}
		gamectrlGlobs.dbgRollOffChangeTimer -= elapsed;
	}

	if (!(legoGlobs.flags1 & GAME1_DEBUG_NONERPS)) NERPsRuntime_UpdateTimers(elapsed);
	else Gods98::Font_PrintF(legoGlobs.fontStandard, 0, 0, "NoNERPS");

	if (legoGlobs.currLevel->oxygenLevel <= 0.0f) {
		Info_Send(Info_AirOut, nullptr, nullptr, nullptr);
	}
	else if (legoGlobs.currLevel->oxygenLevel < (legoGlobs.currLevel->oxygenLevelMessage - 5.0f)) {
		if (legoGlobs.currLevel->oxygenLevel <= 10.0f) {
			Info_Send(Info_AirLow, nullptr, nullptr, nullptr);
			Text_DisplayMessage(Text_AirSupplyLow, true, false);
		}
		else {
			Info_Send(Info_AirDepleting, nullptr, nullptr, nullptr);
			Text_DisplayMessage(Text_AirSupplyRunningOut, true, false);
		}
		legoGlobs.currLevel->oxygenLevelMessage = legoGlobs.currLevel->oxygenLevel;
	}
	else if (legoGlobs.currLevel->oxygenLevel > legoGlobs.currLevel->oxygenLevelMessage) {
		if (legoGlobs.currLevel->oxygenLevel == 100.0f) Info_Send(Info_AirRestored, nullptr, nullptr, nullptr);
		legoGlobs.currLevel->oxygenLevelMessage = legoGlobs.currLevel->oxygenLevel;
	}

	if (legoGlobs.currLevel->oxygenLevel <= 10.0f) {
		if (!Panel_AirMeter_IsOxygenLow() && SFX_GetType("SND_AirBeat", &airBeatSFX)) {
			SFX_Random_PlaySoundNormal(airBeatSFX, true);
		}
		if (SFX_GetType("SND_AirBeat", &airBeatSFX)) {
			sint32 airBeatNewVol = (sint32)(((real32)Gods98::Sound3D_MinVolume() * 0.1f) * (legoGlobs.currLevel->oxygenLevel * 0.1f));
			if (airBeatNewVol != SFX_Random_GetBufferVolume(airBeatSFX)) {
				SFX_Random_SetBufferVolume(airBeatSFX, airBeatNewVol);
			}
		}
		Panel_AirMeter_SetOxygenLow(true);
	}
	else {
		if (Panel_AirMeter_IsOxygenLow() && SFX_GetType("SND_AirBeat", &airBeatSFX)) {
			SFX_Sound3D_StopSound(SFX_Random_GetSound3DHandle(airBeatSFX));
		}
		Panel_AirMeter_SetOxygenLow(false);
	}

	legoGlobs.timerGame_e3c -= elapsedWorld;
	return true;
}

// <LegoRR.exe @00424cf0>
void __cdecl LegoRR::Lego_Shutdown_Quick(void)
{
	Lego_Exit();
}

// This is only called as a ProgrammerMode_10 setting, where proper cleanup is performed.

// <LegoRR.exe @00424d00>

void __cdecl LegoRR::Lego_Shutdown_Full(void)
{
	Loader_display_shutdown();

	Reward_Shutdown();

	Lego_SetMusicPlaying(false); // End music.
	Lego_SetSoundOn(false);

	Level_Free();

	Interface_Shutdown();

	Gods98::Config_Free(legoGlobs.config);
	Gods98::Viewport_Remove(legoGlobs.viewMain);
	Gods98::Container_Remove(legoGlobs.rootCont);

	Camera_Free(legoGlobs.cameraMain);
	Camera_Free(legoGlobs.cameraTrack);
	Camera_Free(legoGlobs.cameraFP);

	// FIXME: There seems to be memory cleanup for lang*_name, but not lang*_theName...

	// Free vehicle object data:
	for (uint32 i = 0; i < legoGlobs.vehicleCount; i++) {
		Vehicle_Remove(&legoGlobs.vehicleData[i]);
		Gods98::Mem_Free(legoGlobs.vehicleName[i]);
	}
	Gods98::Mem_Free(legoGlobs.vehicleName);
	Gods98::Mem_Free(legoGlobs.langVehicle_name);
	Gods98::Mem_Free(legoGlobs.vehicleData);

	// Free minifigure object data:
	for (uint32 i = 0; i < legoGlobs.miniFigureCount; i++) {
		Creature_Remove(&legoGlobs.miniFigureData[i]);
		Gods98::Mem_Free(legoGlobs.miniFigureName[i]);
	}
	Gods98::Mem_Free(legoGlobs.miniFigureName);
	Gods98::Mem_Free(legoGlobs.langMiniFigure_name);
	Gods98::Mem_Free(legoGlobs.miniFigureData);

	// Free monster object data:
	for (uint32 i = 0; i < legoGlobs.rockMonsterCount; i++) {
		Creature_Remove(&legoGlobs.rockMonsterData[i]);
		Gods98::Mem_Free(legoGlobs.rockMonsterName[i]);
	}
	Gods98::Mem_Free(legoGlobs.rockMonsterName);
	Gods98::Mem_Free(legoGlobs.langRockMonster_name);
	Gods98::Mem_Free(legoGlobs.rockMonsterData);

	// Free upgrade part object data:
	for (uint32 i = 0; i < legoGlobs.upgradeCount; i++) {
		Upgrade_Part_Remove(&legoGlobs.upgradeData[i]);
		Gods98::Mem_Free(legoGlobs.upgradeName[i]);
	}
	Gods98::Mem_Free(legoGlobs.upgradeName);
	Gods98::Mem_Free(legoGlobs.langUpgrade_name);
	Gods98::Mem_Free(legoGlobs.upgradeData);

	// Free building object data:
	for (uint32 i = 0; i < legoGlobs.buildingCount; i++) {
		Building_Remove(&legoGlobs.buildingData[i]);
		Gods98::Mem_Free(legoGlobs.buildingName[i]);
	}
	Gods98::Mem_Free(legoGlobs.buildingName);
	Gods98::Mem_Free(legoGlobs.langBuilding_name);
	Gods98::Mem_Free(legoGlobs.buildingData);

	Gods98::Mem_Free(legoGlobs.langPowerCrystal_name);
	Gods98::Mem_Free(legoGlobs.langOre_name);
	Gods98::Mem_Free(legoGlobs.langProcessedOre_name);
	Gods98::Mem_Free(legoGlobs.langDynamite_name);
	Gods98::Mem_Free(legoGlobs.langBarrier_name);
	Gods98::Mem_Free(legoGlobs.langElectricFence_name);
	Gods98::Mem_Free(legoGlobs.langSpiderWeb_name);
	Gods98::Mem_Free(legoGlobs.langOohScary_name);
	Gods98::Mem_Free(legoGlobs.langPath_name);

	Gods98::TextWindow_Remove(legoGlobs.textOnlyWindow);

	Gods98::Font_Remove(legoGlobs.fontStandard);
	Gods98::Font_Remove(legoGlobs.fontToolTip);

	Effect_RemoveAll_RockFall();
	AITask_Shutdown();
	LegoObject_Shutdown();

	Gods98::Container_Shutdown();
	Gods98::Viewport_Shutdown();

	if (Gods98::Main_ProgrammerMode() == 10) {
		Loader_Shutdown(Gods98::Sound_IsInitialised() ? "LoaderProfile.txt" : "LoaderProfileNoSound.txt");
	}
	else {
		Loader_Shutdown(nullptr);
	}

	// TextWindow_Shutdown: an empty function the linker folded into 0x484f50.
	void __cdecl vcm_00484c90(void);
	vcm_00484c90();

	Gods98::Image_Shutdown();
	Gods98::Lws_Shutdown();
	Gods98::Sound3D_ShutDown();
	((void (__cdecl*)(const Area2F*, uint32))Gods98::DirectDraw_Clear)(nullptr, 0); // black
}

// Simply halts music playback, then calls std::exit(0);
// (LRR_Exit)
// <LegoRR.exe @004250a0>

__declspec(noreturn) void __cdecl LegoRR::Lego_Exit(void)
{
	Lego_SetMusicPlaying(false); // End music.
	std::exit(0);
}

#endif

// Returning FALSE will naturally exit the program (as handled by Lego_MainLoop).
// 
// keyDownT is unused, and no keybinds exist.
// keyDownR is unused, but debug keybinds exist for the rewards screen.
// keyDownAddSelection is only needed by Lego_HandleWorld().
// <LegoRR.exe @004250c0>

bool32 __cdecl LegoRR::Lego_HandleKeys(real32 elapsedGame, real32 elapsedInterface, OUT bool32* keyDownT, OUT bool32* keyDownR, OUT bool32* keyDownAddSelection)
{
	LegoObject* obj;
	Point2F screenPos;
	Vector3F wPos;
	Gods98::Container* cont;

	if ((legoGlobs.flags2 & GAME2_ALLOWRENAME) && (!Gods98::INPUT.Key_Map[0x1c] && Gods98::INPUT.prevKey_Map[0x1c]) &&
		legoGlobs.viewMode == ViewMode_Top && !(legoGlobs.flags1 & GAME1_FREEZEINTERFACE) &&
		(obj = Message_GetPrimarySelectedUnit()) != nullptr && obj->type == LegoObject_MiniFigure &&
		(obj->abilityFlags || obj->objLevel))
	{
		cont = LegoObject_GetActivityContainer(obj);
		Gods98::Container_GetPosition(cont, nullptr, &wPos);
		wPos.z -= StatsObject_GetCollHeight(obj) * 0.5f;
		Gods98::Viewport_WorldToScreen(legoGlobs.viewMain, &screenPos, &wPos);
		if (screenPos.x >= 40.0f && screenPos.y >= 40.0f &&
			screenPos.x <= (real32)Gods98::appWidth() - 40.0f && screenPos.y <= (real32)Gods98::appHeight() - 80.0f)
		{
			Lego_SetPaused(false, true);
			if (obj->customName == nullptr) {
				LegoObject_SetCustomName(obj, "Object");
				obj->customName[0] = '\0';
			}
			legoGlobs.renameInput = obj->customName;
			legoGlobs.renamePosition.x = screenPos.x;
			legoGlobs.renamePosition.y = screenPos.y;
		}
	}

	if (Gods98::INPUT.Key_Map[1] && !(legoGlobs.flags2 & GAME2_INOPTIONSMENU) && !HelpWindow_IsEnabled_AndFlags_3_AndNoTutorialFlags() &&
		!Objective_IsShowing() && !(legoGlobs.flags1 & GAME1_LEVELENDING))
	{
		if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
			if (Gods98::INPUT.Key_Map[0x39]) {
				Gods98::Sound3D_ShutDown();
				Lego_Exit();
			}
			else if (Gods98::INPUT.Key_Map[0x1c]) return false;
		}
		Lego_SetPaused(false, true);
		legoGlobs.flags1 |= GAME1_PAUSED;
	}
	else if (Gods98::INPUT.Key_Map[1] && !(legoGlobs.flags2 & GAME2_INOPTIONSMENU) && !HelpWindow_IsEnabled_AndFlags_3_AndNoTutorialFlags() &&
			 !Objective_IsShowing() && !(legoGlobs.flags1 & GAME1_LEVELENDING))
	{
		Gods98::Sound3D_ShutDown();
		Lego_Exit();
	}

	if (legoGlobs.flags2 & GAME2_LEVELEXITING) {
		if (!Front_IsFrontEndEnabled() || Gods98::INPUT.Key_Map[0x39]) {
			Gods98::Sound3D_ShutDown();
			Lego_Exit();
		}
		else {
			if (Gods98::INPUT.Key_Map[0x1c]) return false;
			if (!Lego_EndLevel()) return false;
		}
	}

	*keyDownT = false;
	*keyDownR = false;
	*keyDownAddSelection = false;

	if (!(legoGlobs.flags1 & (GAME1_LEVELENDING | GAME1_FREEZEINTERFACE))) {
		Interface_DoF2InterfaceKeyAction();

		if ((Gods98::INPUT.Key_Map[0x39] && (Gods98::INPUT.prevKey_Map[0x39] ^ Gods98::INPUT.Key_Map[0x39]))) Bubble_ToggleObjectUIsAlwaysVisible();

		if (Gods98::INPUT.Key_Map[0x2a] || Gods98::INPUT.Key_Map[0x36]) *keyDownAddSelection = true;

		if (legoGlobs.viewMode == ViewMode_Top && !(NERPFunc__GetTutorialFlags(nullptr) & TUTORIAL_FLAG_NOCAMERA)) {
			if (Gods98::INPUT.Key_Map[0xd0]) Camera_AddTilt(legoGlobs.cameraMain, elapsedInterface * 0.02f);
			if (Gods98::INPUT.Key_Map[0xc8]) Camera_AddTilt(legoGlobs.cameraMain, elapsedInterface * -0.02f);
			if (Gods98::INPUT.Key_Map[0xcb]) Camera_AddRotation(legoGlobs.cameraMain, elapsedInterface * 0.02f);
			if (Gods98::INPUT.Key_Map[0xcd]) Camera_AddRotation(legoGlobs.cameraMain, elapsedInterface * -0.02f);
			if (Gods98::INPUT.Key_Map[0x0c]) Camera_AddZoom(legoGlobs.cameraMain, elapsedInterface * 3.0f);
			if (Gods98::INPUT.Key_Map[0x0d]) Camera_AddZoom(legoGlobs.cameraMain, elapsedInterface * -3.0f);
		}

		if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
			if (Gods98::INPUT.Key_Map[0x47]) Lego_SetGameSpeed(3.0f);
			if (Gods98::INPUT.Key_Map[0x14]) *keyDownT = true;
			if (Gods98::INPUT.Key_Map[0x13]) *keyDownR = true;
			if ((Gods98::INPUT.Key_Map[0x26] && (Gods98::INPUT.prevKey_Map[0x26] ^ Gods98::INPUT.Key_Map[0x26])) && !Lego_EndLevel()) return false;

			if (Gods98::INPUT.Key_Map[0x1d] && (Gods98::INPUT.Key_Map[0x21] && (Gods98::INPUT.prevKey_Map[0x21] ^ Gods98::INPUT.Key_Map[0x21]))) {
				if (legoGlobs.flags1 & GAME1_SHOWFPS) legoGlobs.flags1 &= ~GAME1_SHOWFPS;
				else legoGlobs.flags1 |= GAME1_SHOWFPS;
				Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\nFrame Rate Monitor: %s", ((legoGlobs.flags1 & GAME1_SHOWFPS) ? "ON" : "OFF"));
			}

			if (legoGlobs.flags1 & GAME1_RADARON) {
				if (Gods98::INPUT.Key_Map[0x0f] && (Gods98::INPUT.prevKey_Map[0x0f] ^ Gods98::INPUT.Key_Map[0x0f])) {
				if (legoGlobs.flags1 & GAME1_RADAR_TRACKOBJECTVIEW) {
					legoGlobs.flags1 &= ~GAME1_RADAR_TRACKOBJECTVIEW;
					legoGlobs.flags1 |= GAME1_RADAR_MAPVIEW;
					Panel_Button_Hide(Panel_Radar, (PanelButton_Type)2, false);
					Panel_Button_Hide(Panel_Radar, (PanelButton_Type)3, false);
				}
				else {
					legoGlobs.flags1 |= GAME1_RADAR_TRACKOBJECTVIEW;
					legoGlobs.flags1 &= ~GAME1_RADAR_MAPVIEW;
					Panel_Button_Hide(Panel_Radar, (PanelButton_Type)2, true);
					Panel_Button_Hide(Panel_Radar, (PanelButton_Type)3, true);
				}
			}
			}

			if (Gods98::INPUT.Key_Map[0x1d]) {
				if ((Gods98::INPUT.Key_Map[0x22] && (Gods98::INPUT.prevKey_Map[0x22] ^ Gods98::INPUT.Key_Map[0x22]))) {
					if (legoGlobs.flags1 & GAME1_SHOWMEMORY) legoGlobs.flags1 &= ~GAME1_SHOWMEMORY;
					else legoGlobs.flags1 |= GAME1_SHOWMEMORY;
					Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\nMemory Monitor: %s", ((legoGlobs.flags1 & GAME1_SHOWMEMORY) ? "ON" : "OFF"));
				}
				if (Gods98::INPUT.Key_Map[0x1d] && (Gods98::INPUT.Key_Map[0x1c] && (Gods98::INPUT.prevKey_Map[0x1c] ^ Gods98::INPUT.Key_Map[0x1c]))) {
					if (legoGlobs.flags1 & GAME1_DEBUG_NOCLIP_FPS) legoGlobs.flags1 &= ~GAME1_DEBUG_NOCLIP_FPS;
					else legoGlobs.flags1 |= GAME1_DEBUG_NOCLIP_FPS;
				}
			}
		}

		if (legoGlobs.viewMode == ViewMode_FP && !(legoGlobs.objectFP->flags2 & LIVEOBJ2_THROWING)) {
			if (Gods98::INPUT.Key_Map[0xc8]) LegoObject_FP_Move(legoGlobs.objectFP, 1, 0, 0.0f);
			if (Gods98::INPUT.Key_Map[0xd0]) LegoObject_FP_Move(legoGlobs.objectFP, -1, 0, 0.0f);
			if (Gods98::INPUT.Key_Map[0xcb]) LegoObject_FP_Move(legoGlobs.objectFP, 0, 0, -0.05f);
			if (Gods98::INPUT.Key_Map[0xcd]) LegoObject_FP_Move(legoGlobs.objectFP, 0, 0, 0.05f);
			if (Gods98::INPUT.Key_Map[0x2c]) LegoObject_FP_Move(legoGlobs.objectFP, 0, -1, 0.0f);
			if (Gods98::INPUT.Key_Map[0x2d]) LegoObject_FP_Move(legoGlobs.objectFP, 0, 1, 0.0f);
		}

		if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
			if ((Gods98::INPUT.Key_Map[0x1f] && (Gods98::INPUT.prevKey_Map[0x1f] ^ Gods98::INPUT.Key_Map[0x1f]))) {
				if (legoGlobs.flags1 & GAME1_USESFX) {
					Lego_SetSoundOn(false);
				}
				else {
					Lego_SetSoundOn(true);
					SFX_Random_PlaySoundNormal(SFX_AmbientLoop, true);
				}
				Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\nSound Effects: %s", ((legoGlobs.flags1 & GAME1_USESFX) ? "ON" : "OFF"));
			}
			if ((Gods98::INPUT.Key_Map[0x32] && (Gods98::INPUT.prevKey_Map[0x32] ^ Gods98::INPUT.Key_Map[0x32]))) {
				if (legoGlobs.flags1 & GAME1_MUSICPLAYING) Lego_SetMusicPlaying(0);
				else Lego_SetMusicPlaying(1);
				Gods98::TextWindow_PrintF(legoGlobs.textOnlyWindow, "\nMusic: %s", ((legoGlobs.flags1 & GAME1_MUSICPLAYING) ? "ON" : "OFF"));
			}
		}

		if ((legoGlobs.flags2 & GAME2_ALLOWEDITMODE) && (Gods98::INPUT.Key_Map[0x52] && (Gods98::INPUT.prevKey_Map[0x52] ^ Gods98::INPUT.Key_Map[0x52]))) {

			Camera_EnableFreeMovement(legoGlobs.cameraMain, false);

			SelectPlace_Hide(legoGlobs.selectPlace, true);
		}

		if ((legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) && (Gods98::INPUT.Key_Map[0x2c] && (Gods98::INPUT.prevKey_Map[0x2c] ^ Gods98::INPUT.Key_Map[0x2c]))) {
			Camera_Shake(legoGlobs.cameraMain, 5.0f, 25.0f);
			if (Message_GetPrimarySelectedUnit() != nullptr) {
				Message_GetPrimarySelectedUnit()->flags1 |= LIVEOBJ1_EATING;
				LegoObject_SetActivity(Message_GetPrimarySelectedUnit(), Activity_Eat, 0);
				LegoObject_UpdateActivityChange(Message_GetPrimarySelectedUnit());
				AITask_DoAnimationWait(Message_GetPrimarySelectedUnit());
			}
		}
	}

{
	bool32 leftReleased = false;
	bool32 exitGame = false;
	bool32 nextKeyPressed;
	if (gamectrlGlobs.handleKeysLastLeftMouseButtonDown && !Gods98::mslb()) leftReleased = true;
	if (!Gods98::INPUT.Key_Map[0x39] || !(Gods98::INPUT.prevKey_Map[0x39] ^ Gods98::INPUT.Key_Map[0x39])) nextKeyPressed = false;
	else nextKeyPressed = true;

	if (!Objective_HandleKeys(nextKeyPressed, leftReleased, &exitGame) &&
		!HelpWindow_IsEnabled_AndFlags_3_AndNoTutorialFlags() && !Objective_IsShowing() &&
		!(legoGlobs.flags1 & GAME1_LEVELENDING) && !(legoGlobs.flags2 & GAME2_INOPTIONSMENU))
	{
		if ((Gods98::INPUT.Key_Map[0x19] && (Gods98::INPUT.prevKey_Map[0x19] ^ Gods98::INPUT.Key_Map[0x19]))) {
			Lego_SetPaused(true, false);
			legoGlobs.flags1 ^= GAME1_PAUSED;
		}
		if (!Gods98::mainGlobs.active) {
			if (Gods98::Config_GetBoolValue(legoGlobs.config, Gods98::Config_BuildStringID(legoGlobs.gameName, "Main", "LoseFocusAndPause", 0)) == BoolTri::BOOL3_TRUE &&
				!(legoGlobs.flags1 & GAME1_LEVELENDING))
			{
				Lego_SetPaused(false, true);
				if (!(legoGlobs.flags1 & GAME1_PAUSED)) legoGlobs.flags1 |= GAME1_PAUSED;
			}
		}
	}

	gamectrlGlobs.handleKeysLastLeftMouseButtonDown = Gods98::mslb();
	if (exitGame) return false;

	if (legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) {
		if (Gods98::INPUT.Key_Map[0x2a]) {
			if (Gods98::INPUT.Key_Map[6]) {
				updateGlobs.currentBaseLightLevel += 0.02f;
				Gods98::Container_Light_SetSpotPenumbra(legoGlobs.rootSpotlight, updateGlobs.currentBaseLightLevel);
			}
			if (Gods98::INPUT.Key_Map[7]) {
				gamectrlGlobs.dbgCursorLightLevel += 0.02f;
				Gods98::Container_Light_SetSpotUmbra(legoGlobs.rootSpotlight, gamectrlGlobs.dbgCursorLightLevel);
			}
		}
		else {
			if (Gods98::INPUT.Key_Map[6]) {
				updateGlobs.currentBaseLightLevel -= 0.02f;
				Gods98::Container_Light_SetSpotPenumbra(legoGlobs.rootSpotlight, updateGlobs.currentBaseLightLevel);
			}
			if (Gods98::INPUT.Key_Map[7]) {
				gamectrlGlobs.dbgCursorLightLevel -= 0.02f;
				Gods98::Container_Light_SetSpotUmbra(legoGlobs.rootSpotlight, gamectrlGlobs.dbgCursorLightLevel);
			}
		}
	}

	if ((legoGlobs.flags2 & GAME2_ALLOWDEBUGKEYS) || (Gods98::mainGlobs.flags & Gods98::MainFlags::MAIN_FLAG_DEBUGCOMPLETE)) {
		if (Gods98::INPUT.Key_Map[0x1d]) {
			if ((Gods98::INPUT.Key_Map[0x20] && (Gods98::INPUT.prevKey_Map[0x20] ^ Gods98::INPUT.Key_Map[0x20]))) NERPFunc__SetLevelFail(nullptr);
			if ((Gods98::INPUT.Key_Map[0x1f] && (Gods98::INPUT.prevKey_Map[0x1f] ^ Gods98::INPUT.Key_Map[0x1f]))) NERPFunc__SetLevelCompleted(nullptr);
		}
		if (Gods98::INPUT.Key_Map[0x9d] && (Gods98::INPUT.Key_Map[0x1f] && (Gods98::INPUT.prevKey_Map[0x1f] ^ Gods98::INPUT.Key_Map[0x1f]))) Objective_SetStatus(LEVELSTATUS_FAILED_CRYSTALS);
		if (Gods98::INPUT.Key_Map[0x18]) legoGlobs.currLevel->oxygenLevel -= 1.0f;
	}
	return true;
}
}

#pragma endregion
