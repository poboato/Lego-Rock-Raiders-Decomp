// Reward.h : 
//

#pragma once

#include "../Gods98/Flic.h"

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

enum RewardUIState : uint32 // [LegoRR/Rewards.c|enum:0x4|type:uint]
{
	REWARDSTATE_0      = 0,
	REWARDSTATE_1      = 1,
	REWARDSTATE_2      = 2,
	REWARDSTATE_3      = 3,
	REWARDSTATE__COUNT = 4,
};
assert_sizeof_at(RewardUIState, 0x4, 44);

enum RewardScrollLabelMode : uint32 // [LegoRR/Rewards.c|enum:0x4|type:uint] Inclusive mode, None does nothing, WINDOW also performs IMAGE and TEXT, IMAGE also performs TEXT, TEXT does only that
{
	REWARDSCROLL_MODE_NONE   = 0,
	REWARDSCROLL_MODE_WINDOW = 1,
	REWARDSCROLL_MODE_IMAGE  = 2,
	REWARDSCROLL_MODE_TEXT   = 3,
};
assert_sizeof_at(RewardScrollLabelMode, 0x4, 54);

enum RewardItemFlags : uint32 // [LegoRR/Rewards.c|flags:0x4|type:uint]
{
	REWARDITEM_FLAG_NONE               = 0,
	REWARDITEM_FLAG_VALUETEXT          = 0x1,
	REWARDITEM_FLAG_IMAGES             = 0x2,
	REWARDITEM_FLAG_FLIC               = 0x4,
	REWARDITEM_FLAG_NAMETEXT           = 0x10,
	REWARDITEM_FLAG_NAMETEXT_HALFTRANS = 0x20,
	REWARDITEM_FLAG_BOXIMAGES          = 0x40,
};
flags_enum(RewardItemFlags); assert_sizeof_at(RewardItemFlags, 0x4, 67);

enum RewardScrollFlags : uint32 // [LegoRR/Rewards.c|flags:0x4|type:uint]
{
	REWARDSCROLL_NONE  = 0,
	REWARDSCROLL_UNK_1 = 0x1,
	REWARDSCROLL_UNK_2 = 0x2,
};
flags_enum(RewardScrollFlags); assert_sizeof_at(RewardScrollFlags, 0x4, 76);

enum RewardScrollLabelFlags : uint32 // [LegoRR/Rewards.c|flags:0x4|type:uint]
{
	REWARDSCROLL_LABEL_NONE     = 0,
	REWARDSCROLL_LABEL_CENTERED = 0x1,
	REWARDSCROLL_LABEL_NOSCROLL = 0x2,
};
flags_enum(RewardScrollLabelFlags); assert_sizeof_at(RewardScrollLabelFlags, 0x4, 85);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct RewardScrollLabel // [LegoRR/Rewards.c|struct:0x20]
{
	/*00,4*/	RewardScrollLabelMode mode; // (0=none, 1=txtWnd+, 2=image+, 3=font+)
	/*04,4*/	real32 xPos;
	/*08,4*/	real32 yPos; // (vertSpacing?)
	/*0c,4*/	Gods98::TextWindow* textWnd;
	/*10,4*/	Gods98::Image* image;
	/*14,4*/	char* text;
	/*18,4*/	Gods98::Font* font;
	/*1c,4*/	RewardScrollLabelFlags flags; // ( 1 = centered??, 2 = ? )
	/*20*/
};
assert_sizeof_at(RewardScrollLabel, 0x20, 107);

struct RewardScroll // [LegoRR/Rewards.c|struct:0x28]
{
	/*00,4*/	real32 yInitial; // (init: appHeight() / 20.0f)
	/*04,4*/	real32 xPos; // (init: 0.0f)
	/*08,4*/	real32 yPos; // (init: appHeight() / 20.0f) scrollCountdown??
	/*0c,4*/	real32 width; // (init: appWidth())
	/*10,4*/	real32 height; // (init: appHeight() - appHeight() / 3.5f)
	/*14,4*/	real32 scrollSpeed;
	/*18,4*/	real32 curScrollY; // (init: set to 400.0 after Create function)
	/*1c,4*/	uint32 labelCount;
	/*20,4*/	RewardScrollLabel** labels;
	/*24,4*/	RewardScrollFlags flags;
	/*28*/
};
assert_sizeof_at(RewardScroll, 0x28, 124);

struct RewardBuildingCounts // [LegoRR/Rewards.c|struct:0x198]
{
	/*000,190*/	char* nameTable[100];
	/*190,4*/	uint32 count;
	/*194,4*/	uint32 numPrevLevels_unk;
	/*198*/
};
assert_sizeof_at(RewardBuildingCounts, 0x198, 134);

struct RewardLevelItem // [LegoRR/Rewards.c|struct:0x210]
{
	/*000,4*/	RewardItemFlags flags; // (0x4 = flic)
	/*004,20*/	char name[32];
	/*024,4*/	real32 Importance;
	/*028,4*/	sint32 Quota;
	/*02c,4*/	undefined field_0x2c_0x2f[4];
	/*030,4*/	real32 countdownRatio; // Elapsed / Countdown Timers
	/*034,4*/	real32 countdown; // Countdown timer
	/*038,4*/	real32 percentFloat;
	/*03c,4*/	uint32 numGenerated;
	/*040,4*/	uint32 numDestroyed;
	/*044,4*/	uint32 numAttacked; // For every weapon attack
	/*048,4*/	real32 damageTaken;
	/*04c,4*/	undefined field_0x4c_0x4f[4];
	/*050,4*/	sint32 percentInt;
	/*054,80*/	char Text[128]; // (TODO: size me)
	/*0d4,80*/	char valueText[128];
	/*154,8*/	Point2I TextPosition;
	/*15c,8*/	Point2I ImagePosition;
	/*164,8*/	Point2I BoxImagePosition;
	/*16c,80*/	char FlicName[128]; // (TODO: size me)
	/*1ec,8*/	Size2I FlicSize;
	/*1f4,8*/	Point2I FlicPosition;
	/*1fc,4*/	Gods98::Flic* Flic;
	/*200,4*/	Gods98::Image* Image;
	/*204,4*/	Gods98::Font* Font;
	/*208,4*/	char* SoundName;
	/*20c,4*/	Gods98::Image* BoxImage;
	/*210*/
};
assert_sizeof_at(RewardLevelItem, 0x210, 168);

struct RewardLevel // [LegoRR/Rewards.c|struct:0x318c]
{
	/*0000,4*/	bool32 Enabled;
	/*0004,4*/	bool32 saveHasCapture;
	/*0008,20*/	Gods98::Image saveCaptureImage;
	/*0028,198*/	RewardBuildingCounts buildingCounts;
	/*01c0,4*/	sint32 Modifier;
	/*01c4,4*/	undefined field_0x1c4_0x1c7[4];
	/*01c8,4*/	undefined4 blockCount;
	/*01cc,4*/	uint32 uintConstructCount_1cc;
	/*01d0,4*/	uint32 uintConstruct_1d0;
	/*01d4,1900*/	char buildingNameBuffers[100][64];
	/*1ad4,30*/	undefined field_0x1ad4_0x1b03[48];
	/*1b04,4*/	real32 float_1b04;
	/*1b08,4*/	real32 float_1b08;
	/*1b0c,4*/	real32 float_1b0c;
	/*1b10,14*/	undefined field_0x1b10_0x1b23[20];
	/*1b24,4*/	sint32 percentInt_1b24; // rounded integer form of float_1b0c
	/*1b28,80*/	undefined field_0x1b28_0x1ba7[128];
	/*1ba8,80*/	char valueText_1ba8[128]; // decimal text form of float_1b0c
	/*1c28,bc*/	undefined field_0x1c28_0x1ce3[188];
	/*1ce4,4*/	sint32 itemCount; // (init: 10)
	/*1ce8,4*/	RewardLevelItem* itemPtr; // (init: &items_TABLE)
	/*1cec,14a0*/	RewardLevelItem items[10];
	/*318c*/
};
assert_sizeof_at(RewardLevel, 0x318c, 197);

struct Reward_Globs // [LegoRR/Rewards.c|struct:0x3250|tags:GLOBS]
{
	/*0000,4*/	bool32 display; // (cfg: Display, default: false) Is the rewards screen shown on mission end?
	/*0004,4*/	bool32 centerText; // (cfg: CentreText, default: false)
	/*0008,4*/	undefined4 reserved1;
	/*000c,4*/	real32 timer; // (cfg: Timer, default: 76.9375f)
	/*0010,4*/	RewardLevel* base; // base reward state template
	/*0014,4*/	RewardLevel* level; // level requirements reward state
	/*0018,4*/	Gods98::Image* wallpaper; // (cfg: Wallpaper)
	/*001c,318c*/	RewardLevel current; // current reward state, modified during gameplay
	/*31a8,4*/	real32 scrollSpeed; // (cfg: ScrollSpeed)
	/*31ac,4*/	real32 vertSpacing; // (cfg: VertSpacing)
	/*31b0,c*/	undefined4 reserved2[3];
	/*31bc,4*/	char* fontName; // (cfg: Font)
	/*31c0,4*/	Gods98::Font* font; // (cfg: Font)
	/*31c4,4*/	char* titleFontName; // (cfg: TitleFont)
	/*31c8,4*/	Gods98::Font* titleFont; // (cfg: TitleFont)
	/*31cc,4*/	char* backFontName; // (cfg: BackFont)
	/*31d0,4*/	Gods98::Font* backFont; // (cfg: BackFont)
	/*31d4,4*/	Gods98::Config* config;
	/*31d8,4*/	const char* gameName;
	/*31dc,4*/	RewardScroll* scroll;
	/*31e0,8*/	Point2F saveButtonPosition; // (cfg: SaveButton[4,5])
	/*31e8,4*/	Gods98::Image* saveButton; // (cfg: SaveButton[0])
	/*31ec,4*/	Gods98::Image* saveButton_hi; // (cfg: SaveButton[1])
	/*31f0,4*/	Gods98::Image* saveButton_in; // (cfg: SaveButton[2])
	/*31f4,4*/	Gods98::Image* saveButton_dim; // (cfg: SaveButton[3])
	/*31f8,8*/	Point2F advanceButtonPosition; // (cfg: AdvanceButton[4,5])
	/*3200,4*/	Gods98::Image* advanceButton; // (cfg: AdvanceButton[0])
	/*3204,4*/	Gods98::Image* advanceButton_hi; // (cfg: AdvanceButton[1])
	/*3208,4*/	Gods98::Image* advanceButton_in; // (cfg: AdvanceButton[2])
	/*320c,4*/	Gods98::Image* advanceButton_dim; // (cfg: AdvanceButton[3])
	/*3210,4*/	char* completeText; // (cfg: CompleteText)
	/*3214,4*/	char* failedText; // (cfg: FailedText)
	/*3218,4*/	char* quitText; // (cfg: QuitText)
	/*321c,8*/	Point2I textPos; // (cfg: TextPos)
	/*3224,20*/	char statusMessage[32];
	/*3244,4*/	bool32 displayText; // (cfg: DisplayText, default: true)
	/*3248,4*/	bool32 displayImages; // (cfg: DisplayImages, default: true)
	/*324c,4*/	bool32 displayFlics; // (cfg: DisplayFlics, default: true)
	/*3250*/
};
assert_sizeof_at(Reward_Globs, 0x3250, 242);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00552980>
extern Reward_Globs rewardGlobs;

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




// <LegoRR.exe @0045f030>
//#define Reward_Initialise ((bool32 (__cdecl* )(void))0x0045f2f0)
bool32 __cdecl Reward_Initialise(void);

// <LegoRR.exe @0045f1f0>
//#define Reward_LoadItemSounds ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f4b0)
void __cdecl Reward_LoadItemSounds(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f230>
//#define Reward_LoadItemFonts ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f4f0)
void __cdecl Reward_LoadItemFonts(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f290>
//#define Reward_LoadItemBoxImages ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f550)
void __cdecl Reward_LoadItemBoxImages(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f3e0>
//#define Reward_LoadItemImages ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f6a0)
void __cdecl Reward_LoadItemImages(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f530>
//#define Reward_LoadItemText ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f7f0)
void __cdecl Reward_LoadItemText(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f5f0>
//#define Reward_LoadItemFlics ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045f8b0)
void __cdecl Reward_LoadItemFlics(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f750>
//#define Reward_Shutdown ((void (__cdecl* )(void))0x0045fa10)
void __cdecl Reward_Shutdown(void);

// <LegoRR.exe: address not established>
//#define Reward_FreeItemImage ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045fa70)
void __cdecl Reward_FreeItemImage(RewardLevelItem* rewardItem);

// <LegoRR.exe: address not established>
//#define Reward_FreeItemFont ((void (__cdecl* )(RewardLevelItem* rewardItem))0x0045fa90)
void __cdecl Reward_FreeItemFont(RewardLevelItem* rewardItem);

// <LegoRR.exe @0045f7f0>
//#define Reward_LoadGraphics ((bool32 (__cdecl* )(const Gods98::Config* config, const char* gameName))0x0045fab0)
bool32 __cdecl Reward_LoadGraphics(const Gods98::Config* config, const char* gameName);

// <LegoRR.exe @0045faf0>
//#define Reward_LoadButtons ((bool32 (__cdecl* )(const Gods98::Config* config, const char* gameName))0x0045fdb0)
bool32 __cdecl Reward_LoadButtons(const Gods98::Config* config, const char* gameName);

// <LegoRR.exe @0045fda0>
//#define Reward_CreateLevel ((bool32 (__cdecl* )(void))0x00460060)
bool32 __cdecl Reward_CreateLevel(void);

// <LegoRR.exe @004600a0>
//#define Reward_LoadLevelItemImportance ((void (__cdecl* )(RewardLevelItem* rewardItem))0x00460360)
void __cdecl Reward_LoadLevelItemImportance(RewardLevelItem* rewardItem);

// <LegoRR.exe @00460140>
//#define Reward_LoadLevelItemQuota ((void (__cdecl* )(RewardLevelItem* rewardItem))0x00460400)
void __cdecl Reward_LoadLevelItemQuota(RewardLevelItem* rewardItem);

// <LegoRR.exe @004601e0>
//#define Reward_FreeLevel ((void (__cdecl* )(void))0x004604a0)
void __cdecl Reward_FreeLevel(void);

// <LegoRR.exe @004601f0>
//#define GetRewardLevel2 ((RewardLevel* (__cdecl* )(undefined4 unused_rewardID))0x004604b0)
RewardLevel* __cdecl GetRewardLevel2(undefined4 unused_rewardID);

// <LegoRR.exe @00460200>
//#define GetRewardLevel ((RewardLevel* (__cdecl* )(void))0x004604c0)
RewardLevel* __cdecl GetRewardLevel(void);

// <LegoRR.exe @00460220>
uint32 __cdecl RewardQuota_CountUnits(void);

// <LegoRR.exe @00460290>
RewardBuildingCounts* __cdecl RewardQuota_CountBuildings(RewardBuildingCounts* buildingCounts);

// DATA: RewardBuildingCounts*
// <LegoRR.exe @00460310>
bool32 __cdecl RewardQuota_LiveObjectCallback_CountBuildings(LegoObject* liveObj, void* search);

// <LegoRR.exe @00460360>
bool32 __cdecl Reward_Prepare(void);

// <LegoRR.exe @00460910>
uint32 __cdecl Reward_GetLevelObjectsBuilt(const char* objName, sint32 objLevel, bool32 currentLevel);

// <LegoRR.exe @00460950>
bool32 __cdecl Reward_PrepareCalculate(void);

// <LegoRR.exe @00460f00>
bool32 __cdecl Reward_PrepareScroll(void);

// <LegoRR.exe @00461070>
bool32 __cdecl Reward_PrepareValueText(void);

// <LegoRR.exe @00461410>
bool32 __cdecl Reward_Show(void);

// <LegoRR.exe @00461790>
//#define Reward_DrawItem ((void (__cdecl* )(RewardLevelItem* rewardItem, RewardItemFlags flags, Reward_Type rewardType))0x00461a50)
void __cdecl Reward_DrawItem(RewardLevelItem* rewardItem, RewardItemFlags flags, Reward_Type rewardType);

// <LegoRR.exe @00461c90>
void __cdecl Reward_DrawScore(Reward_Type rewardType);

// <LegoRR.exe @00461dd0>
void __cdecl Reward_HandleButtons(RewardUIState* state, bool32* saved);

// <LegoRR.exe @00462030>
//#define Reward_GotoSaveMenu ((void (__cdecl* )(void))0x004622f0)
void __cdecl Reward_GotoSaveMenu(void);

// <LegoRR.exe @00462270>
//#define Reward_GotoAdvance ((void (__cdecl* )(void))0x00462530)
void __cdecl Reward_GotoAdvance(void);

// <LegoRR.exe @00462390>
void __cdecl Reward_HandleDebugKeys(Reward_Type* rewardType, RewardUIState* state, bool32* finished, real32* timer);

// <LegoRR.exe @00462460>
void __cdecl Reward_PlayFlic(RewardLevelItem* rewardItem);

// <LegoRR.exe @004624a0>
sint32 __cdecl Reward_UpdateState(Reward_Type* rewardType, RewardUIState* state, real32* timer);

// <LegoRR.exe @00462600>
uint32 __cdecl Reward_DrawAllValues(Reward_Type* rewardType, bool32* finished);

// <LegoRR.exe @00462700>
//#define Reward_LoopUpdate ((void (__cdecl* )(real32 elapsedSeconds))0x004629c0)
void __cdecl Reward_LoopUpdate(real32 elapsedSeconds);

// <LegoRR.exe @00462780>
bool32 __cdecl Reward_LoopBegin(void);

// <LegoRR.exe @00462800>
void __cdecl RewardQuota_UpdateTimers(real32 elapsedGame);

// <LegoRR.exe @00462830>
void __cdecl RewardQuota_WallDestroyed(void);

// <LegoRR.exe @00462850>
void __cdecl RewardQuota_CavernDiscovered(void);

// <LegoRR.exe @00462870>
void __cdecl RewardQuota_RockMonsterGenerated(void);

// <LegoRR.exe: address not established>
void __cdecl RewardQuota_RockMonsterDestroyed(void);

// <LegoRR.exe @00462890>
void __cdecl RewardQuota_RockMonsterAttacked(void);

// <LegoRR.exe @004628a0>
void __cdecl RewardQuota_RockMonsterDamageDealt(real32 damage);

// <LegoRR.exe @004628c0>
void __cdecl RewardQuota_MiniFigureDamageTaken(real32 damage);

// <LegoRR.exe @004628e0>
//#define RewardScroll_Create ((RewardScroll* (__cdecl* )(OUT RewardScroll** scroll, real32 zero, real32 heightDiv20, real32 width, real32 bottomSubDiv3pt5, real32 scrollSpeed))0x00462ba0)
RewardScroll* __cdecl RewardScroll_Create(OUT RewardScroll** scroll, real32 zero, real32 heightDiv20, real32 width, real32 bottomSubDiv3pt5, real32 scrollSpeed);

// <LegoRR.exe @00462960>
//#define RewardScroll_Free ((bool32 (__cdecl* )(IN OUT RewardScroll** scroll))0x00462c20)
bool32 __cdecl RewardScroll_Free(IN OUT RewardScroll** scroll);

// <LegoRR.exe @004629d0>
//#define RewardScroll_AddLabel ((RewardScrollLabel* (__cdecl* )(RewardScroll* scroll, const char* text, Gods98::Font* font, real32 xPos, real32 yPos, RewardScrollLabelFlags labelFlags))0x00462c90)
RewardScrollLabel* __cdecl RewardScroll_AddLabel(RewardScroll* scroll, const char* text, Gods98::Font* font, real32 xPos, real32 yPos, RewardScrollLabelFlags labelFlags);

// <LegoRR.exe @00462ab0>
//#define RewardScroll_SetWrapDistance ((void (__cdecl* )(RewardScroll* scroll, real32 curScrollY))0x00462d70)
void __cdecl RewardScroll_SetWrapDistance(RewardScroll* scroll, real32 curScrollY);

// <LegoRR.exe @00462ac0>
//#define RewardScroll_AddFlags ((void (__cdecl* )(RewardScroll* scroll, RewardScrollFlags flags))0x00462d80)
void __cdecl RewardScroll_AddFlags(RewardScroll* scroll, RewardScrollFlags flags);

// <LegoRR.exe @00462ad0>
//#define RewardScroll_DrawLabels ((bool32 (__cdecl* )(RewardScroll* scroll))0x00462d90)
bool32 __cdecl RewardScroll_DrawLabels(RewardScroll* scroll);

#pragma endregion

}
