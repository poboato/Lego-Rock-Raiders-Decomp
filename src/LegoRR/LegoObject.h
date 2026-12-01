// Object.h : 
//

#pragma once

#include "../Gods98/geometry.h"
#include "../Gods98/undefined.h"

#include "../Gods98/ListSet.hpp"
#include "../Gods98/Containers.h"
#include "../Gods98/Images.h"

#include "GameCommon.h"
#include "Routing.h"
#include "ObjectRecall.h"				// For SaveStruct_18

namespace LegoRR
{; // !<---

/**********************************************************************************
 ******** Forward Declarations
 **********************************************************************************/

#pragma region Forward Declarations

struct MeshLOD; // MeshLOD.h

// Moved to ObjectRecall.h, as a temporary location that both FrontEnd.h and Object.h can rely on without needing to include these heavy modules.
#if false
namespace Dummy {

	struct SaveStruct_18
	{
		/*00,18*/ undefined field_0x0_0x17[24];
		/*18*/
	};
	assert_sizeof_at(SaveStruct_18, 0x18, 38);
};
#endif

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

#define OBJECT_MAXLISTS				32			// 2^32 - 1 possible objects...

#define OBJECT_MAXHIDDENOBJECTS		200			// Max OL objects that are not exposed on level start.

#pragma endregion

/**********************************************************************************
 ******** Function Typedefs
 **********************************************************************************/

#pragma region Function Typedefs

typedef bool32 (__cdecl* LegoObject_RunThroughListsCallback)(LegoObject* liveObj, void* data);

typedef bool32 (__cdecl* LegoObject_RouteChooseBlockCallback)(LegoObject* liveObj, const Point2I* blockPos, void* data);

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum RouteAction : uint8 // [LegoRR/Text.c|enum:0x1|type:byte]
{
	ROUTE_ACTION_NONE        = 0,
	ROUTE_ACTION_UNK_1       = 1,
	ROUTE_ACTION_REINFORCE   = 2,
	ROUTE_ACTION_GATHERROCK  = 3,
	ROUTE_ACTION_CLEAR       = 4,
	ROUTE_ACTION_UNK_5       = 5,
	ROUTE_ACTION_REPAIRDRAIN = 6,
	ROUTE_ACTION_STORE       = 7,
	ROUTE_ACTION_DROP        = 8,
	ROUTE_ACTION_PLACE       = 9,
	ROUTE_ACTION_UNK_10      = 10,
	ROUTE_ACTION_EAT         = 11,
	ROUTE_ACTION_UNK_12      = 12,
	ROUTE_ACTION_UNK_13      = 13,
	ROUTE_ACTION_TRAIN       = 14,
	ROUTE_ACTION_UPGRADE     = 15,
	ROUTE_ACTION_UNK_16      = 16,
	ROUTE_ACTION_UNK_17      = 17,
	ROUTE_ACTION_RECHARGE    = 18,
	ROUTE_ACTION_DOCK        = 19,
	ROUTE_ACTION_ATTACK      = 20,
	ROUTE_ACTION_21          = 21,
};
assert_sizeof_at(RouteAction, 0x1, 99);

enum LiveFlags1 : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint]
{
	LIVEOBJ1_NONE              = 0,
	LIVEOBJ1_MOVING            = 0x1,
	LIVEOBJ1_LIFTING           = 0x2,
	LIVEOBJ1_TURNING           = 0x4,
	LIVEOBJ1_DRILLING          = 0x8,
	LIVEOBJ1_DRILLINGSTART     = 0x10,
	LIVEOBJ1_UNUSED_20         = 0x20, // Likely unused, but included to fill in the gaps.
	LIVEOBJ1_REINFORCING       = 0x40,
	LIVEOBJ1_TURNRIGHT         = 0x80,
	LIVEOBJ1_EXPANDING         = 0x100,
	LIVEOBJ1_GATHERINGROCK     = 0x200,
	LIVEOBJ1_CARRYING          = 0x400,
	LIVEOBJ1_UNK_800           = 0x800,
	LIVEOBJ1_GETTINGHIT        = 0x1000,
	LIVEOBJ1_STORING           = 0x2000,
	LIVEOBJ1_UNK_4000          = 0x4000,
	LIVEOBJ1_WAITING           = 0x8000,
	LIVEOBJ1_SPIDERCANWANDER   = 0x10000,
	LIVEOBJ1_ENTERING_WALLHOLE = 0x20000, // This is a vague guess based on activity names... or something or other.
	LIVEOBJ1_CLEARING          = 0x40000,
	LIVEOBJ1_PLACING           = 0x80000,
	LIVEOBJ1_CRUMBLING         = 0x100000,
	LIVEOBJ1_TELEPORTINGDOWN   = 0x200000,
	LIVEOBJ1_TELEPORTINGUP     = 0x400000,
	LIVEOBJ1_RUNNINGAWAY       = 0x800000,
	LIVEOBJ1_REPAIRDRAINING    = 0x1000000, // Multi-use flag for repairing an object, or draining from an object...
	LIVEOBJ1_CAUGHTINWEB       = 0x2000000,
	LIVEOBJ1_SLIPPING          = 0x4000000,
	LIVEOBJ1_SCAREDBYPLAYER    = 0x8000000,
	LIVEOBJ1_UNUSED_10000000   = 0x10000000, // Likely unused, but included to fill in the gaps.
	LIVEOBJ1_RESTING           = 0x20000000,
	LIVEOBJ1_EATING            = 0x40000000,
	LIVEOBJ1_CANTDO            = 0x80000000, // Activity_FloatOn
};
flags_enum(LiveFlags1); assert_sizeof_at(LiveFlags1, 0x4, 138);

enum LiveFlags2 : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint]
{
	LIVEOBJ2_NONE                 = 0,
	LIVEOBJ2_THROWING             = 0x1,
	LIVEOBJ2_THROWN               = 0x2,
	LIVEOBJ2_UNK_4                = 0x4, // OL object flag? Related to driving? Route to object and get in?
	LIVEOBJ2_DRIVING              = 0x8,
	LIVEOBJ2_FINDINGDRIVER        = 0x10,
	LIVEOBJ2_DEPARTING            = 0x20,
	LIVEOBJ2_GETTINGTOOL          = 0x40,
	LIVEOBJ2_FLOCKS_BATATTACKING  = 0x80, // Observed with Flocks
	LIVEOBJ2_GETTINGUP            = 0x100,
	LIVEOBJ2_BUILDPATH            = 0x200,
	LIVEOBJ2_TRAINING             = 0x400,
	LIVEOBJ2_UNK_800              = 0x800, // Related to eating.
	LIVEOBJ2_SHOWDAMAGEDELAY      = 0x1000, // Flag is set while taking damage, and is unset when trying to display damage.
											// Damage is not displayed unless this flag is unset for one tick without taking damage.
	LIVEOBJ2_SHOWDAMAGENUMBERS    = 0x2000, // Object has taken damage and needs to show it.
	LIVEOBJ2_PUSHED               = 0x4000,
	LIVEOBJ2_UPGRADING            = 0x8000,
	LIVEOBJ2_TRIGGERFRAMECALLBACK = 0x10000, // What this actually does isn't clear.
	LIVEOBJ2_ACTIVITYCHANGING     = 0x20000,
	LIVEOBJ2_BUMPDAMAGING         = 0x40000,
	LIVEOBJ2_UNK_80000            = 0x80000,
	LIVEOBJ2_GETTINGSERVICED      = 0x100000,
	LIVEOBJ2_ATTACKINGPATH        = 0x200000,
	LIVEOBJ2_FIRINGLASER          = 0x400000,
	LIVEOBJ2_FIRINGPUSHER         = 0x800000,
	LIVEOBJ2_FIRINGFREEZER        = 0x1000000,
	LIVEOBJ2_ACTIVEELECTRICFENCE  = 0x2000000,
	LIVEOBJ2_ATTACKINGMONSTER     = 0x4000000,
	LIVEOBJ2_FROZEN               = 0x8000000,
	LIVEOBJ2_RECHARGING           = 0x10000000,
	LIVEOBJ2_WAKINGUP             = 0x20000000,
	LIVEOBJ2_DAMAGESHAKING        = 0x40000000, // Shaking effect when buildings are getting hit by RMonsters/boulders(?)
	LIVEOBJ2_UNK_80000000         = 0x80000000,
};
flags_enum(LiveFlags2); assert_sizeof_at(LiveFlags2, 0x4, 178);

enum LiveFlags3 : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint]
{
	LIVEOBJ3_NONE           = 0,
	LIVEOBJ3_UNK_1          = 0x1, // Set for MiniFigure types, but haven't found usage yet.
	LIVEOBJ3_CANDIG         = 0x2,
	LIVEOBJ3_CANREINFORCE   = 0x4,
	LIVEOBJ3_CANTURN        = 0x8,
	LIVEOBJ3_CANFIRSTPERSON = 0x10,
	LIVEOBJ3_CANCARRY       = 0x20, // Only checked in LegoObject_FinishArrival and Interface_ObjectCallback_CanPickUp.
	                                // LegoObject_FinishArrival sets this flag to true for Building types if they can store or process.
	LIVEOBJ3_CANPICKUP      = 0x40, // True for MiniFigures, and true for Vehicles with CANCARRY+CROSSLAND.
	                                // Only checked in Interface_ObjectCallback_CanPickUp.
	LIVEOBJ3_CANYESSIR      = 0x80, // Allows the unit to respond with SFX_YesSir.
	LIVEOBJ3_CANSELECT      = 0x100, // This isn't fool-proof. It's still near-impossible to select RMonsters,
	                                 // since they manage to interrupt the selection immediately after...
	LIVEOBJ3_UNK_200        = 0x200, // Set for RockMonster types, but haven't found usage yet.
	LIVEOBJ3_UNK_400        = 0x400,
	LIVEOBJ3_UNUSED_800     = 0x800, // Observed on Rock Raider being pummeled by RockFallin.
	LIVEOBJ3_CENTERBLOCKIDLE = 0x1000, // Used for vehicles. These units will only idle in the center of a block. Ignored if STATS1_ROUTEAVOIDANCE.
	                                   // Only used in LegoObject_Route_Begin.
	LIVEOBJ3_UNK_2000       = 0x2000,
	LIVEOBJ3_UNK_4000       = 0x4000,
	LIVEOBJ3_CANDYNAMITE    = 0x8000,
	LIVEOBJ3_UNK_10000      = 0x10000, // Seen when an object starts ticking down, but also seen in a ton of other activities.
	LIVEOBJ3_SIMPLEOBJECT   = 0x20000, // Guess at usage, for resources or other objects that don't do anything on their own.
	LIVEOBJ3_CANDAMAGE      = 0x40000,
	LIVEOBJ3_UPGRADEPART    = 0x80000, // When running through the list of all LegoObjects, this flag states to ignore this object.
	                                   // (99% of the calls to Run through lists ignore objects with this flag).
	LIVEOBJ3_ALLOWCULLING_UNK = 0x100000, // States that an object can be hidden when over certain types of non-floor blocks.
	                                      // For example, if a building with this flag is founded on blocks that are all hidden, then it'll be hidden too.
										  // This flag is only set for PowerCrystals/Ore, but is unset in a lot of places, so it's a one-time deal.
										  // Maybe CANUNCOVER or CANCULL(?)
	LIVEOBJ3_SELECTED       = 0x200000, // Object is selected (required to enter laser tracker mode, because double select).
	LIVEOBJ3_AITASK_UNK_400000 = 0x400000, // Only checked in AITask_Callback_UpdateObject.
	LIVEOBJ3_REMOVING       = 0x800000,
	LIVEOBJ3_UNK_1000000    = 0x1000000,
	LIVEOBJ3_UNK_2000000    = 0x2000000,
	LIVEOBJ3_CANGATHER      = 0x4000000,
	LIVEOBJ3_MONSTER_UNK_8000000 = 0x8000000, // Flag for RockMonster type, only checked in LegoObject_CanCarryObject.
	LIVEOBJ3_CANROUTERUBBLE = 0x10000000,
	LIVEOBJ3_HASPOWER       = 0x20000000,
	LIVEOBJ3_UNK_40000000   = 0x40000000,
	LIVEOBJ3_POWEROFF       = 0x80000000,
};
flags_enum(LiveFlags3); assert_sizeof_at(LiveFlags3, 0x4, 225);

enum LiveFlags4 : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint]
{
	LIVEOBJ4_NONE          = 0,
	LIVEOBJ4_LASERTRACKERMODE   = 0x1, // Used by the object whose mounted laser is currently being aimed (red selection box).
	LIVEOBJ4_DOUBLESELECTREADY  = 0x2, // Required to enter laser tracker mode. Set during PTL_ClearSelection if LIVEOBJ3_SELECTED, 
	LIVEOBJ4_UNK_4         = 0x4,
	LIVEOBJ4_UNK_8         = 0x8,
	LIVEOBJ4_UNK_10        = 0x10,
	LIVEOBJ4_CALLTOARMS    = 0x20, 
	LIVEOBJ4_DOCKOCCUPIED       = 0x40, // Used when a building water entrance is occupied (for both vehicle and building). Linked by routeToObject.
	LIVEOBJ4_ENTRANCEOCCUPIED   = 0x80, // Used when a building land entrance is occupied (for both vehicle and building). Linked by routeToObject.
	LIVEOBJ4_USEDBYCONSTRUCTION = 0x100, // Used when resource is placed in construction zone (reserved, and not for use?).
	LIVEOBJ4_DONTSHOWHELPWINDOW = 0x200, // Prevents showing the help window for this object. This is set for OL objects and objects exposed in a new cavern.
	LIVEOBJ4_CRYORECOSTDROPPED  = 0x800, // Used when teleporing-up a constructed object to signal that its resource costs have been returned (spawned).
	LIVEOBJ4_UNK_1000      = 0x1000,
	LIVEOBJ4_UNK_2000      = 0x2000,
	LIVEOBJ4_UNK_4000      = 0x4000,
	LIVEOBJ4_UNK_8000      = 0x8000,
	LIVEOBJ4_UNK_10000     = 0x10000,
	LIVEOBJ4_UNK_20000     = 0x20000,
	LIVEOBJ4_UNK_40000     = 0x40000,
	LIVEOBJ4_ENGINESOUNDPLAYING = 0x80000,
	LIVEOBJ4_DRILLSOUNDPLAYING  = 0x100000,
	LIVEOBJ4_UNK_200000    = 0x200000,
	LIVEOBJ4_UNK_400000    = 0x400000,
};
flags_enum(LiveFlags4); assert_sizeof_at(LiveFlags4, 0x4, 254);

// LiveFlags5 has been replaced by `LegoObject_AbilityFlags`.
#if false
enum LiveFlags5 : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint] These flags contain LiveObject abilities, and are the one of the fields stored/restored with ObjectRecall.
{
	LIVEOBJ5_NONE             = 0,
	LIVEOBJ5_ABILITY_PILOT    = 0x1,
	LIVEOBJ5_ABILITY_SAILOR   = 0x2,
	LIVEOBJ5_ABILITY_DRIVER   = 0x4,
	LIVEOBJ5_ABILITY_DYNAMITE = 0x8,
	LIVEOBJ5_ABILITY_REPAIR   = 0x10,
	LIVEOBJ5_ABILITY_SCANNER  = 0x20,
};
flags_enum(LiveFlags5); assert_sizeof_at(LiveFlags5, 0x4, 269);
#endif

enum RouteFlags : uint8 // [LegoRR/LegoObject.c|flags:0x1|type:byte]
{
	ROUTE_FLAG_NONE         = 0,
	ROUTE_DIRECTION_MASK    = 0x3,
	ROUTE_FLAG_GOTOBUILDING = 0x4,
	ROUTE_FLAG_UNK_8        = 0x8,
	ROUTE_UNK_MASK_c        = 0xc,
	ROUTE_FLAG_UNK_10       = 0x10, // Related to CrossTerrainType 2.
	ROUTE_FLAG_UNK_20       = 0x20,
	ROUTE_FLAG_RUNAWAY      = 0x40,
};
flags_enum(RouteFlags); assert_sizeof_at(RouteFlags, 0x1, 284);

flags_scoped(LegoObject_GlobFlags) : uint32 // [LegoRR/LegoObject.c|flags:0x4|type:uint] LegoObject_GlobFlags, ReservedPool LiveObject INITFLAGS
{
	OBJECT_GLOB_FLAG_NONE             = 0,
	OBJECT_GLOB_FLAG_INITIALISED      = 0x1,
	OBJECT_GLOB_FLAG_REMOVING         = 0x2,  // Currently in the object update loop.
	OBJECT_GLOB_FLAG_POWERUPDATING    = 0x4,  // Currently in the PowerGrid update loop.
	OBJECT_GLOB_FLAG_POWERNEEDSUPDATE = 0x8,  // The PowerGrid has requested an object, but we're currently in the update loop (`OBJECT_GLOB_FLAG_UPDATING`).
	OBJECT_GLOB_FLAG_UPDATING         = 0x10, // Used by LegoObject_UpdateAll.
	OBJECT_GLOB_FLAG_LEVELENDING      = 0x20, // set/unset by LegoObject_SetGlobFlag20, which is called by:
	                                          //   set(false) by Lego_LoadLevel
										      //   set(true)  by Lego_SetLoadFlag_StartTeleporter (for objective crystals failed)
										      //   set(true)  by Objective_SetCompleteStatus
	OBJECT_GLOB_FLAG_CYCLEUNITS       = 0x40, // Units have been cycled at least once since start of level.
};
flags_scoped_end_at(LegoObject_GlobFlags, 0x4, 301);

#pragma endregion

/**********************************************************************************
 ******** Typedefs
 **********************************************************************************/

#pragma region Typedefs

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

struct FlocksOrientationAnimData_14 // [LegoRR/LegoObject.c|struct:0x14] Passed to LegoObject_Flocks_Callback_SubdataOrientationAnim.
{
	/*00,4*/	real32 elapsed;
	/*04,4*/	real32 height;        // StatsObject_GetFlocks_Height
	/*08,4*/	bool32 smooth;        // STATS1_FLOCKS_SMOOTH
	/*0c,4*/	bool32 onGround;      // STATS1_FLOCKS_ONGROUND
	/*10,4*/	bool32 animateByPitch; // STATS1_FLOCKS_ANIMATEBYPITCH
	/*14*/
};
assert_sizeof_at(FlocksOrientationAnimData_14, 0x14, 328);

struct FlocksDestroyItem // [LegoRR/LegoObject.c|struct:0x10] A non-quick-destroy flock that keeps animating until its items reach their goal.
{
	/*00,4*/	Flocks* flocks;
	/*04,4*/	FlocksDestroyItem* next;
	/*08,4*/	uint32 sflags1; // StatsFlags1
	/*0c,4*/	real32 height;
	/*10*/
};
assert_sizeof_at(FlocksDestroyItem, 0x10, 338);

struct SearchViewportWindow_14 // [LegoRR/search.c|struct:0x14] Drag-selection rectangle in viewport space.
{
	/*00,4*/	Gods98::Viewport* view;
	/*04,8*/	Point2F dragStart; // Top-left corner (min x, min y).
	/*0c,8*/	Point2F dragEnd;   // Bottom-right corner (max x, max y).
	/*14*/
};
assert_sizeof_at(SearchViewportWindow_14, 0x14, 347);

struct SearchObjectBlockXY_c // [LegoRR/search.c|struct:0xc]
{
	/*0,4*/	LegoObject* resultObj;
	/*4,4*/	sint32 bx;
	/*8,4*/	sint32 by;
	/*c*/
};
assert_sizeof_at(SearchObjectBlockXY_c, 0xc, 356);

struct SearchObjectMouseXY_c // [LegoRR/search.c|struct:0xc]
{
	/*0,4*/	LegoObject** refObj;
	/*4,4*/	real32 mouseX;
	/*8,4*/	real32 mouseY;
	/*c*/
};
assert_sizeof_at(SearchObjectMouseXY_c, 0xc, 365);

enum SearchObjectFindFlags : uint32
{
	SEARCHOBJ_FLAG_NONE            = 0,
	SEARCHOBJ_FLAG_STOREOBJECTS    = 0x1,     // store able to spawn objType/objID
	SEARCHOBJ_FLAG_PROCESSOR       = 0x2,     // ore/crystal processing building for objType
	SEARCHOBJ_FLAG_SNACK           = 0x4,     // snack-serving (SNAXULIKE)
	SEARCHOBJ_FLAG_TOOLSTORE       = 0x8,
	SEARCHOBJ_FLAG_SMALLTELEPORTER = 0x10,
	SEARCHOBJ_FLAG_BIGTELEPORTER   = 0x20,
	SEARCHOBJ_FLAG_BUILDING        = 0x40,    // building that does NOT store objects
	SEARCHOBJ_FLAG_UPGRADEBUILDING = 0x80,    // upgradeable building not already interacting
	SEARCHOBJ_FLAG_TRAINING        = 0x100,   // building that trains `abilityFlags`
	SEARCHOBJ_FLAG_WATERTELEPORTER = 0x200,
	SEARCHOBJ_FLAG_ACTIVE          = 0x400,   // value passed as IsActive's ignoreUnpowered
	SEARCHOBJ_FLAG_MANTELEPORTER   = 0x800,
	SEARCHOBJ_FLAG_DOCKS           = 0x1000,  // the level's Docks building
	SEARCHOBJ_FLAG_POWEREDBUILDING = 0x2000,  // powered (not self-powered / generating)
	SEARCHOBJ_FLAG_REJECTFLAG      = 0x4000,  // reject objects with flags4 & LIVEOBJ4_UNK_10
};
flags_enum(SearchObjectFindFlags); assert_sizeof_at(SearchObjectFindFlags, 0x4, 386);

/// Criteria for the generic object search (`LegoObject_Callback_SearchFind`).
/// The callback walks every object, tests it against the selected `flags` bits,
/// and keeps the *nearest* match within `maxDistance` (each hit shrinks it).
struct SearchObjectFind_c // [LegoRR/search.c|struct:0x24]
{
	/*00,4*/	LegoObject* resultObj;        // OUT: nearest match, or nullptr
	/*04,4*/	real32 x;                     // search origin (world position)
	/*08,4*/	real32 y;
	/*0c,4*/	real32 maxDistance;           // current best distance (updated per hit)
	/*10,4*/	SearchObjectFindFlags flags;  // which criteria apply
	/*14,4*/	LegoObject_Type objType;
	/*18,4*/	LegoObject_ID objID;
	/*1c,4*/	uint32 objLevel;
	/*20,4*/	LegoObject_AbilityFlags abilityFlags; // for the training search
	/*24*/
};
assert_sizeof_at(SearchObjectFind_c, 0x24, 405);

struct RoutingBlock // [LegoRR/Routing.c|struct:0x14]
{
	/*00,8*/	Point2I	blockPos;
	/*08,8*/	Point2F	blockOffset; // In range of [0.0,1.0], where 0.5 is the center of the block.
	/*10,1*/	RouteFlags flagsByte;
	/*11,1*/	RouteAction actionByte;
	/*12,2*/	undefined field_0x12_0x13[2];
	/*14*/
};
assert_sizeof_at(RoutingBlock, 0x14, 417);

struct HiddenObject // [LegoRR/LegoObject.c|struct:0x2c] Name is only guessed
{
	/*00,8*/	Point2I blockPos;     // (ol: xPos, yPos -> blockPos)
	/*08,8*/	Point2F worldPos;     // (ol: xPos, yPos)
	/*10,4*/	real32 heading;       // (ol: heading -> radians)
	/*14,4*/	ObjectModel* model;   // (ol: type)
	/*18,4*/	LegoObject_Type type; // (ol: type)
	/*1c,4*/	LegoObject_ID id;     // (ol: type)
	/*20,4*/	real32 health;        // (ol: health)
	/*24,4*/	char* olistID;        // (ol: Object%i)
	/*28,4*/	char* olistDrivingID; // (ol: driving)
	/*2c*/
};
assert_sizeof_at(HiddenObject, 0x2c, 433);

struct LegoObject // [LegoRR/LegoObject.c|struct:0x40c|tags:LISTSET]
{
	/*000,4*/       LegoObject_Type type;
	/*004,4*/       LegoObject_ID id;
	/*008,4*/       char* customName; // max size is 11 (NOT null-terminated)
	/*00c,4*/       VehicleModel* vehicle; // Model for vehicle objects only.
	/*010,4*/       CreatureModel* miniFigure; // Model for mini-figure objects only.
	/*014,4*/       CreatureModel* rockMonster; // Model for monster objects only.
	/*018,4*/       BuildingModel* building; // Model for building objects only.
	/*01c,4*/       Gods98::Container* other; // Model for simple objects only.
	/*020,4*/       Upgrade_PartModel* upgradePart; // First upgrade part model in linked list of parts.
	/*024,4*/       RoutingBlock* routeBlocks; // Unknown pointer, likely in large allocated table
	/*028,4*/       uint32 routeBlocksTotal; // total blocks to travel for current route
	/*02c,4*/       uint32 routeBlocksCurrent; // number of blocks traveled (up to routingBlocksTotal)
	/*030,25c*/		BezierCurve routingCurve; // BezierCurve/Catmull-rom spline data
	/*28c,4*/		real32 routeCurveTotalDist;
	/*290,4*/		real32 routeCurveCurrDist;
	/*294,4*/		real32 routeCurveInitialDist; // Used as spill-over when distance traveled is beyond routeCurveTotalDist.
	/*298,8*/       Point2F routeDir;
	/*2a0,c*/       Vector3F tempPosition; // Last position used for finding new face direction when moving.
										   // Only ever used as a temporary variable.
	/*2ac,c*/       Vector3F faceDirection; // 1.0 to -1.0 directions that determine rotation with atan2
	/*2b8,4*/       real32 faceDirectionLength; // faceDirection length (faceDirection may be Vector4F...)
	/*2bc,4*/       sint32 strafeSignFP; // (direction sign only, does higher numbers do not affect speed)
	/*2c0,4*/       sint32 forwardSignFP; // (direction sign only, does higher numbers do not affect speed)
	/*2c4,4*/       real32 rotateSpeedFP;
	/*2c8,c*/       Vector3F dirVector_2c8; // Always (0.0f, 0.0f, 0.0f)
	/*2d4,4*/       real32 animTime;
	/*2d8,4*/       uint32 animRepeat; // Number of times an activity animation is set to repeat (i.e. number of jumping jacks/reinforce hits). Zero is default.
	/*2dc,4*/       Gods98::Container* cameraNull;
	/*2e0,4*/       uint32 cameraFrame;
	/*2e4,4*/       Gods98::Container* contMiniTeleportUp;
	/*2e8,4*/       const char* activityName1;
	/*2ec,4*/       const char* activityName2; // Seems to be used with related objects like driven, swapped with activityName1.
	/*2f0,4*/       AITask* aiTask; // Linked list of tasks (or null). Linked using the `AITask::next` field.
	/*2f4,8*/       Point2F targetBlockPos; // (init: -1.0f, -1.0f)
	/*2fc,4*/       LegoObject* routeToObject; // other half of object_300
	/*300,4*/       LegoObject* interactObject; // Used in combination with routeToObject for Upgrade station and RM boulders.
	/*304,4*/       LegoObject* carryingThisObject;
	/*308,17*/      LegoObject* carriedObjects[6]; // (includes carried vehicles)
	/*320,4*/		uint32 carryingIndex; // Index of carried object in holder's carriedObjects list.
	/*324,4*/       uint32 numCarriedObjects;
	/*328,4*/       uint32 carryNullFrames;
	/*32c,4*/       Flocks* flocks;
	/*330,4*/       uint32 objLevel;
	/*334,4*/       ObjectStats* stats;
	/*338,4*/       real32 aiTimer_338;
	/*33c,4*/       real32 carryRestTimer_33c;
	/*340,4*/       real32 health; // (init: -1.0f)
	/*344,4*/       real32 energy; // (init: -1.0f)
	/*348,4*/       sint32* stolenCrystalLevels; // (alloc: new int[6]) Each element is the count stolen for a level, index 0 only seems to be used for recovery
	/*34c,4*/       LOD_PolyLevel polyLOD;
	/*350,4*/       sint32 drillSoundHandle; // Handle returned by SFX_Play functions
	/*354,4*/       sint32 engineSoundHandle; // Handle returned by SFX_Play functions
	/*358,4*/       real32 weaponSlowDeath;
	/*35c,4*/       uint32 weaponID;
	/*360,4*/       real32 weaponRechargeTimer;
	/*364,4*/       LegoObject* freezeObject; // (bi-directional link between frozen RockMonster and IceCube)
	/*368,4*/       real32 freezeTimer;
	/*36c,4*/       LegoObject* driveObject; // (bi-directional link between driver and driven)
	/*370,14*/      LegoObject_ToolType carriedTools[5];
	/*384,4*/       uint32 numCarriedTools;
	/*388,4*/       real32 bubbleTimer;
	/*38c,4*/       Gods98::Image* bubbleImage;
	/*390,4*/       uint32 teleporter_modeFlags;
	/*394,4*/       uint32 teleporter_teleportFlags;
	/*398,4*/       TeleporterService* teleporter;
	/*39c,c*/       Vector3F beamVector_39c; // (used for unkWeaponTypes 1-3 "Lazer", "Pusher", "Freezer")
	/*3a8,c*/       Vector3F weaponVector_3a8; // (used for unkWeaponType 4 "Lazer")
	/*3b4,8*/       Point2F pushingVec2D;
	/*3bc,4*/		real32 pushingDist;
	/*3c0,4*/       LegoObject* throwObject; // (bi-directional link between thrower and thrown)
	/*3c4,4*/       LegoObject* projectileObject; // Projectile fired from weapon.
	/*3c8,4*/       undefined4 field_3c8; // (unused?)
	/*3cc,4*/       LegoObject* teleportDownObject;
	/*3d0,4*/       real32 damageNumbers; // Used to display damage text over objects.
	/*3d4,4*/       real32 elapsedTime1; // elapsed time counter 1 (for training, and something with vehicles)
	/*3d8,4*/       real32 elapsedTime2; // elapsed time counter 2 (for upgrading and one other thing)
	/*3dc,4*/       real32 eatWaitTimer; // Unit will try to find food once the timer reaches 125.
	/*3e0,4*/       LiveFlags1 flags1;
	/*3e4,4*/       LiveFlags2 flags2;
	/*3e8,4*/       LiveFlags3 flags3; // (assigned 0, flags?)
	/*3ec,4*/       LiveFlags4 flags4;
	/*3f0,4*/       LegoObject_AbilityFlags abilityFlags; // (orig: flags5) Trained ability flags, and saved in ObjectRecall.
	/*3f4,4*/       undefined4 field_3f4;
	/*3f8,4*/       bool32 bool_3f8;
	/*3fc,4*/       real32 hurtSoundTimer; // Timer resets after reaching (hurtSoundDuration * 2).
	/*400,4*/       real32 hurtSoundDuration;
	/*404,4*/       LegoObject_UpgradeType upgradingType; // New upgrade type added as mask to vehicle level when upgrade is finished.
	/*408,4*/       LegoObject* nextFree; // (for listSet)
	/*40c*/
};
assert_sizeof_at(LegoObject, 0x40c, 528);

// Shared search payload for dynamite damage and bird-scarer callbacks.
struct SearchDynamiteRadius
{
	LegoObject* liveObj;
	Point2F worldPos;
	real32 radius;
	real32 maxDamage;
	real32 wakeRadius;
};
assert_sizeof_at(SearchDynamiteRadius, 0x18, 539);

struct LegoObject_Globs // [LegoRR/LegoObject.c|struct:0xc644|tags:GLOBS]
{
	/*0000,80*/     LegoObject* listSet[OBJECT_MAXLISTS];
	/*0080,4*/      LegoObject* freeList;
	/*0084,4b0*/    SFX_ID objectTtSFX[LegoObject_Type_Count][LegoObject_ID_Count]; // [objType:20][objID:15]
	/*0534,13c*/    const char* activityName[Activity_Type_Count]; // [activityType:79]
	/*0670,4*/      real32* routeBuildListScores;
	/*0674,4*/      uint32* routeBuildListLengths;
	/*0678,4*/      uint32 routeBuildListCount;
	/*067c,4*/      real32 radarSurveyCycleTimer; // Timer for how often survey scans update.
	/*0680,4*/      uint32 listCount;
	/*0684,4*/      LegoObject_GlobFlags flags;
	/*0688,2c*/     sint32 toolNullIndex[LegoObject_ToolType_Count]; // [toolType:11]
	/*06b4,4b00*/   uint32 objectTotalLevels[LegoObject_Type_Count][LegoObject_ID_Count][OBJECT_MAXLEVELS]; // [objType:20][objID:15][objLevel:16]
	/*51b4,4b00*/   uint32 objectPrevLevels[LegoObject_Type_Count][LegoObject_ID_Count][OBJECT_MAXLEVELS]; // [objType:20][objID:15][objLevel:16]
	/*9cb4,4*/      LegoObject_AbilityFlags NERPs_TrainFlags;
	/*9cb8,4*/      LegoObject* startFPMiniFigure; // MINIFIGOBJ_004e9448
	/*9cbc,a0*/     Point2I slugHoleBlocks[20];
	/*9d5c,50*/     Point2I rechargeSeamBlocks[10];
	/*9dac,4*/      uint32 slugHoleCount;
	/*9db0,4*/      uint32 rechargeSeamCount;
	/*9db4,2260*/   HiddenObject hiddenObjects[OBJECT_MAXHIDDENOBJECTS];
	/*c014,4*/      uint32 hiddenObjectCount;
	/*c018,4*/      real32 dischargeBuildup; // When >= 1.0f, consume one crystal.
	/*c01c,18*/     SaveStruct_18 savestruct18_c01c;
	/*c034,400*/    LegoObject* cycleUnits[OBJECT_MAXCYCLEUNITS];
	/*c434,4*/      uint32 cycleUnitCount;
	/*c438,4*/      uint32 cycleBuildingCount;
	/*c43c,190*/    LegoObject* liveObjArray100_c43c[100]; // Used for water docking vehicles?
	/*c5cc,4*/      uint32 uintCount_c5cc; // Count for liveObjArray100_c43c
	/*c5d0,18*/     const char* abilityName[LegoObject_AbilityType_Count]; // [abilityType:6]
	/*c5e8,18*/     Gods98::Image* ToolTipIcons_Abilities[LegoObject_AbilityType_Count]; // [abilityType:6] (cfg: ToolTipIcons)
	/*c600,2c*/     Gods98::Image* ToolTipIcons_Tools[LegoObject_ToolType_Count]; // [toolType:11] (cfg: ToolTipIcons)
	/*c62c,4*/      Gods98::Image* ToolTipIcon_Blank; // (cfg: ToolTipIcons::Blank)
	/*c630,4*/      Gods98::Image* ToolTipIcon_Ore; // (cfg: ToolTipIcons::Ore)
	/*c634,4*/      uint32 BuildingsTeleported;
	/*c638,4*/      real32 s_sound3DUpdateTimer;
	/*c63c,4*/      undefined4 s_stepCounter_c63c; // (static, counter %4 for step SFX) DAT_004ebdcc
	/*c640,4*/      FlocksDestroyItem* s_FlocksDestroy_c640; // (static, list of flocks finishing their destroy animation, see LegoObject_FlocksDestroy) PTR_004ebdd0
	/*c644*/
};
assert_sizeof_at(LegoObject_Globs, 0xc644, 583);

//using LegoObject_ListSet = ListSet::WrapperCollection<LegoObject_Globs>;

#pragma endregion

/**********************************************************************************
 ******** Classes
 **********************************************************************************/

#pragma region Classes

class LegoObject_ListSet : public ListSet::WrapperCollection<LegoObject_Globs>
{
public:
	LegoObject_ListSet(LegoObject_Globs& cont)
		: ListSet::WrapperCollection<LegoObject_Globs>(cont)
	{
	}

private:

};

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// Static variable used in LegoObject_Callback_Update.
// <LegoRR.exe: address not established>
extern real32 s_objectDamageShakeTimer; // = 1.0f;

// <LegoRR.exe @004de790>
extern LegoObject_Globs objectGlobs;

// Static variable used in LegoObject_Callback_Update. Assigned to but never used.
// <LegoRR.exe: address not established>
extern LegoObject* s_currentUpdateObject;

extern LegoObject_ListSet objectListSet;

#pragma endregion

/**********************************************************************************
 ******** Macros
 **********************************************************************************/

#pragma region Macros

#define Activity_RegisterName(n)		    (objectGlobs.activityName[n]=#n)
#define AbilityType_RegisterName(n)         (objectGlobs.abilityName[n]=#n)

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00436c20>
//#define LegoObject_Initialise ((void (__cdecl* )(void))0x00436ee0)
void __cdecl LegoObject_Initialise(void);

// <LegoRR.exe @00437050>
//#define LegoObject_Shutdown ((void (__cdecl* )(void))0x00437310)
void __cdecl LegoObject_Shutdown(void);

// <LegoRR.exe @004370b0>
//#define Object_Save_CopyStruct18 ((void (__cdecl* )(OUT SaveStruct_18* saveStruct18))0x00437370)
void __cdecl Object_Save_CopyStruct18(OUT SaveStruct_18* saveStruct18);

// <LegoRR.exe @004370d0>
//#define Object_Save_OverwriteStruct18 ((void (__cdecl* )(SaveStruct_18* saveStruct18))0x00437390)
void __cdecl Object_Save_OverwriteStruct18(OPTIONAL const SaveStruct_18* saveStruct18);

// <LegoRR.exe @00437100>
//#define LegoObject_GetObjectsBuilt ((sint32 (__cdecl* )(LegoObject_Type objType, bool32 excludeToolStore))0x004373c0)
uint32 __cdecl LegoObject_GetObjectsBuilt(LegoObject_Type objType, bool32 excludeToolStore);

// <LegoRR.exe @00437150>
//#define Object_LoadToolTipIcons ((void (__cdecl* )(const Gods98::Config* config))0x00437410)
void __cdecl Object_LoadToolTipIcons(const Gods98::Config* config);

// <LegoRR.exe @004372a0>
//#define LegoObject_CleanupLevel ((void (__cdecl* )(void))0x00437560)
void __cdecl LegoObject_CleanupLevel(void);

// Used for consuming and producing unpowered crystals after weapon discharge.
// <LegoRR.exe @00437300>
//#define LegoObject_AddCrystalDischarge ((void (__cdecl* )(LegoObject* liveObj, sint32 weaponID, real32 coef))0x004375c0)
void __cdecl LegoObject_AddCrystalDischarge(LegoObject* liveObj, sint32 weaponID, real32 coef);

// <LegoRR.exe @004373d0>
//#define LegoObject_DoOpeningClosing ((bool32 (__cdecl* )(LegoObject* liveObj, bool32 open))0x00437690)
bool32 __cdecl LegoObject_DoOpeningClosing(LegoObject* liveObj, bool32 open);

// <LegoRR.exe @00437440>
//#define LegoObject_CleanupObjectLevels ((void (__cdecl* )(void))0x00437700)
void __cdecl LegoObject_CleanupObjectLevels(void);

// <LegoRR.exe @00437460>
//#define LegoObject_GetLevelObjectsBuilt ((uint32 (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, bool32 currentCount))0x00437720)
uint32 __cdecl LegoObject_GetLevelObjectsBuilt(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, bool32 currentCount);

// <LegoRR.exe @004374a0>
//#define LegoObject_GetPreviousLevelObjectsBuilt ((uint32 (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel))0x00437760)
uint32 __cdecl LegoObject_GetPreviousLevelObjectsBuilt(LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel);

// <LegoRR.exe @004374d0>
//#define LegoObject_IncLevelPathsBuilt ((void (__cdecl* )(bool32 incCurrent))0x00437790)
void __cdecl LegoObject_IncLevelPathsBuilt(bool32 incCurrent);

// Removes all route-to references that match the specified object.
// Does nothing if routeToObj is a Boulder type.
// <LegoRR.exe @004374f0>
//#define LegoObject_RemoveRouteToReferences ((void (__cdecl* )(LegoObject* routeToObj))0x004377b0)
void __cdecl LegoObject_RemoveRouteToReferences(LegoObject* routeToObj);

// Removes the route-to reference if it matches the specified object.
// DATA: LegoObject* routeToObj
// <LegoRR.exe @00437510>
//#define LegoObject_Callback_RemoveRouteToReference ((bool32 (__cdecl* )(LegoObject* liveObj, void* pRouteToObj))0x004377d0)
bool32 __cdecl LegoObject_Callback_RemoveRouteToReference(LegoObject* liveObj, void* pRouteToObj);

// <LegoRR.exe @00437540>
//#define LegoObject_Remove ((bool32 (__cdecl* )(LegoObject* liveObj))0x00437800)
bool32 __cdecl LegoObject_Remove(LegoObject* liveObj);

// <LegoRR.exe @004377b0>
//#define LegoObject_RunThroughListsSkipUpgradeParts ((bool32 (__cdecl* )(LegoObject_RunThroughListsCallback callback, void* data))0x00437a70)
bool32 __cdecl LegoObject_RunThroughListsSkipUpgradeParts(LegoObject_RunThroughListsCallback callback, void* data);

// <LegoRR.exe @004377d0>
//#define LegoObject_RunThroughLists ((bool32 (__cdecl* )(LegoObject_RunThroughListsCallback callback, void* data, bool32 skipIgnoreMeObjs))0x00437a90)
bool32 __cdecl LegoObject_RunThroughLists(LegoObject_RunThroughListsCallback callback, void* data, bool32 skipUpgradeParts);

// <LegoRR.exe @00437880>
//#define LegoObject_SetCustomName ((void (__cdecl* )(LegoObject* liveObj, OPTIONAL const char* newCustomName))0x00437b40)
void __cdecl LegoObject_SetCustomName(LegoObject* liveObj, OPTIONAL const char* newCustomName);

// <LegoRR.exe @004378e0>
//#define HiddenObject_RemoveAll ((void (__cdecl* )(void))0x00437ba0)
void __cdecl HiddenObject_RemoveAll(void);

// <LegoRR.exe @00437940>
//#define HiddenObject_ExposeBlock ((void (__cdecl* )(const Point2I* blockPos))0x00437c00)
void __cdecl HiddenObject_ExposeBlock(const Point2I* blockPos);

// <LegoRR.exe @00437c20>
//#define HiddenObject_Add ((void (__cdecl* )(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, Point2F* worldPos, real32 heading, real32 health, const char* olistID, const char* olistDrivingID))0x00437ee0)
void __cdecl HiddenObject_Add(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, const Point2F* worldPos, real32 heading, real32 health, const char* olistID, const char* olistDrivingID);

// <LegoRR.exe @00437cc0>
//#define LegoObject_CanShootObject ((bool32 (__cdecl* )(LegoObject* liveObj))0x00437f80)
bool32 __cdecl LegoObject_CanShootObject(LegoObject* liveObj);

// <LegoRR.exe @00437d00>
//#define LegoObject_Create ((LegoObject* (__cdecl* )(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID))0x00437fc0)
LegoObject* __cdecl LegoObject_Create(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @004382c0>
//#define LegoObject_Create_internal ((LegoObject* (__cdecl* )(void))0x00438580)
LegoObject* __cdecl LegoObject_Create_internal(void);

// <LegoRR.exe @00438310>
//#define LegoObject_AddList ((void (__cdecl* )(void))0x004385d0)
void __cdecl LegoObject_AddList(void);

// <LegoRR.exe @00438390>
//#define LegoObject_GetNumBuildingsTeleported ((uint32 (__cdecl* )(void))0x00438650)
uint32 __cdecl LegoObject_GetNumBuildingsTeleported(void);

// <LegoRR.exe @004383a0>
//#define LegoObject_SetNumBuildingsTeleported ((void (__cdecl* )(uint32 numTeleported))0x00438660)
void __cdecl LegoObject_SetNumBuildingsTeleported(uint32 numTeleported);

// <LegoRR.exe @004383b0>
//#define LegoObject_SetCrystalPoweredColour ((void (__cdecl* )(LegoObject* liveObj, bool32 powered))0x00438670)
void __cdecl LegoObject_SetCrystalPoweredColour(LegoObject* liveObj, bool32 powered);

// <LegoRR.exe @00438460>
//#define LegoObject_FinishArrival ((void (__cdecl* )(LegoObject* liveObj))0x00438720)
void __cdecl LegoObject_FinishArrival(LegoObject* liveObj);

// <LegoRR.exe @00438580>
//#define LegoObject_SetPowerOn ((void (__cdecl* )(LegoObject* liveObj, bool32 on))0x00438840)
void __cdecl LegoObject_SetPowerOn(LegoObject* liveObj, bool32 on);

// This seems to be a catch-all type function to see if an object is "active".
// 
// For buildings, it must be receiving power, and NOT be powered-off.
// Aside from that, there are many other checks based on various flags states, and also health.
// 
// When ignoreUnpowered is true, powered state will not be checked.
// 
// Old name: LegoObject_CheckCondition_AndIsPowered
// <LegoRR.exe @004385b0>
//#define LegoObject_IsActive ((bool32 (__cdecl* )(LegoObject* liveObj, bool32 ignoreUnpowered))0x00438870)
bool32 __cdecl LegoObject_IsActive(LegoObject* liveObj, bool32 ignoreUnpowered);

// <LegoRR.exe @00438610>
//#define LegoObject_CreateInWorld ((LegoObject* (__cdecl* )(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, real32 xPos, real32 yPos, real32 heading))0x004388d0)
LegoObject* __cdecl LegoObject_CreateInWorld(ObjectModel* objModel, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel, real32 xPos, real32 yPos, real32 heading);

// <LegoRR.exe @00438670>
//#define LegoObject_FindPoweredBuildingAtBlockPos ((LegoObject* (__cdecl* )(const Point2I* blockPos))0x00438930)
LegoObject* __cdecl LegoObject_FindPoweredBuildingAtBlockPos(const Point2I* blockPos);

// DATA: SearchObjectBlockXY_c* search
// <LegoRR.exe @004386b0>
//#define LegoObject_Callback_FindPoweredBuildingAtBlockPos ((bool32 (__cdecl* )(LegoObject* liveObj, void* pSearch))0x00438970)
bool32 __cdecl LegoObject_Callback_FindPoweredBuildingAtBlockPos(LegoObject* liveObj, void* pSearch);

// <LegoRR.exe @00438720>
//#define LegoObject_AddThisDrainedCrystals ((bool32 (__cdecl* )(LegoObject* liveObj, sint32 crystalDrainedAmount))0x004389e0)
bool32 __cdecl LegoObject_AddThisDrainedCrystals(LegoObject* liveObj, sint32 crystalDrainedAmount);

// <LegoRR.exe @00438770>
//#define LegoObject_GetBuildingUpgradeCost ((bool32 (__cdecl* )(LegoObject* liveObj, OPTIONAL OUT uint32* oreCost))0x00438a30)
bool32 __cdecl LegoObject_GetBuildingUpgradeCost(LegoObject* liveObj, OPTIONAL OUT uint32* oreCost);

// <LegoRR.exe @004387f0>
//#define LegoObject_UpgradeBuilding ((void (__cdecl* )(LegoObject* liveObj))0x00438ab0)
void __cdecl LegoObject_UpgradeBuilding(LegoObject* liveObj);

// <LegoRR.exe @004388b0>
//#define LegoObject_HasEnoughOreToUpgrade ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 objLevel))0x00438b70)
bool32 __cdecl LegoObject_HasEnoughOreToUpgrade(LegoObject* liveObj, uint32 objLevel);

// <LegoRR.exe @00438960>
//#define LegoObject_FindNearestPoweredBuilding ((undefined4 (__cdecl* )(LegoObject* opt_liveObj, bool32 param_2))0x00438c20)
undefined4 __cdecl LegoObject_FindNearestPoweredBuilding(LegoObject* opt_liveObj, bool32 param_2);

// <LegoRR.exe @004389e0>
//#define LegoObject_FindNearestDocks ((undefined4 (__cdecl* )(LegoObject* liveObj, bool32 param_2))0x00438ca0)
undefined4 __cdecl LegoObject_FindNearestDocks(LegoObject* liveObj, bool32 param_2);

// <LegoRR.exe @00438a60>
//#define LegoObject_FindStoreForObject ((LegoObject* (__cdecl* )(const Point2I* blockPos, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel))0x00438d20)
LegoObject* __cdecl LegoObject_FindStoreForObject(const Point2I* blockPos, LegoObject_Type objType, LegoObject_ID objID, uint32 objLevel);

// <LegoRR.exe @00438ae0>
//#define LegoObject_FindResourceProcessingBuilding ((LegoObject* (__cdecl* )(LegoObject* liveObj, const Point2I* blockPos, LegoObject_Type objType, uint32 objLevel))0x00438da0)
LegoObject* __cdecl LegoObject_FindResourceProcessingBuilding(LegoObject* liveObj, const Point2I* blockPos, LegoObject_Type objType, uint32 objLevel);

// <LegoRR.exe: address not established>
//#define LegoObject_SearchNearest ((undefined4 (__cdecl* )(LegoObject* liveObj, undefined4 param_2))0x00438e40)
undefined4 __cdecl LegoObject_SearchNearest(LegoObject* liveObj, undefined4 param_2);

// <LegoRR.exe @00438bf0>
//#define LegoObject_FindNearestTeleporterOrBuilding ((undefined4 (__cdecl* )(LegoObject* liveObj))0x00438eb0)
undefined4 __cdecl LegoObject_FindNearestTeleporterOrBuilding(LegoObject* liveObj);

// <LegoRR.exe @00438c60>
//#define LegoObject_FindSnackServingBuilding ((LegoObject* (__cdecl* )(LegoObject* liveObj))0x00438f20)
LegoObject* __cdecl LegoObject_FindSnackServingBuilding(LegoObject* liveObj);

// <LegoRR.exe @00438cd0>
//#define LegoObject_FindBigTeleporter ((LegoObject* (__cdecl* )(const Point2F* worldPos))0x00438f90)
LegoObject* __cdecl LegoObject_FindBigTeleporter(const Point2F* worldPos);

// <LegoRR.exe @00438d30>
//#define LegoObject_FindSmallTeleporter ((LegoObject* (__cdecl* )(const Point2F* worldPos))0x00438ff0)
LegoObject* __cdecl LegoObject_FindSmallTeleporter(const Point2F* worldPos);

// <LegoRR.exe @00438d90>
//#define LegoObject_FindWaterTeleporter ((LegoObject* (__cdecl* )(const Point2F* worldPos))0x00439050)
LegoObject* __cdecl LegoObject_FindWaterTeleporter(const Point2F* worldPos);

// <LegoRR.exe @00438df0>
//#define Level_GetBuildingAtPosition ((LegoObject* (__cdecl* )(const Point2F* worldPos))0x004390b0)
LegoObject* __cdecl Level_GetBuildingAtPosition(const Point2F* worldPos);

// <LegoRR.exe @00438e50>
//#define LegoObject_FindTrainingBuilding ((undefined4 (__cdecl* )(LegoObject* liveObj, OPTIONAL const Point2F* worldPos, LegoObject_AbilityFlags abilityFlags))0x00439110)
undefined4 __cdecl LegoObject_FindTrainingBuilding(LegoObject* liveObj, OPTIONAL const Point2F* worldPos, LegoObject_AbilityFlags abilityFlags);

// <LegoRR.exe @00438ed0>
//#define LegoObject_HasTraining ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject_AbilityFlags abilityFlags))0x00439190)
bool32 __cdecl LegoObject_HasTraining(LegoObject* liveObj, LegoObject_AbilityFlags abilityFlags);

// <LegoRR.exe @00438f60>
//#define LegoObject_IsDocksBuilding ((bool32 (__cdecl* )(LegoObject* liveObj))0x00439220)
bool32 __cdecl LegoObject_IsDocksBuilding(LegoObject* liveObj);

// <LegoRR.exe @00438fb0>
//#define LegoObject_Callback_SearchFind ((bool32 (__cdecl* )(LegoObject* liveObj, sint32** search))0x00439270)
bool32 __cdecl LegoObject_Callback_SearchFind(LegoObject* liveObj, SearchObjectFind_c* search);

// <LegoRR.exe @00439200>
//#define LegoObject_CanStoredObjectTypeBeSpawned ((bool32 (__cdecl* )(LegoObject_Type objType))0x004394c0)
bool32 __cdecl LegoObject_CanStoredObjectTypeBeSpawned(LegoObject_Type objType);

// <LegoRR.exe @00439240>
//#define LegoObject_Callback_CanSpawnStoredObjects ((bool32 (__cdecl* )(LegoObject* liveObj1, LegoObject* spawnObj))0x00439500)
bool32 __cdecl LegoObject_Callback_CanSpawnStoredObjects(LegoObject* liveObj1, LegoObject* spawnObj);

// <LegoRR.exe @00439280>
void __cdecl LegoObject_PTL_GenerateFromCryOre(const Point2I* blockPos);

// <LegoRR.exe @00439340>
void __cdecl LegoObject_PTL_GenerateCrystalsAndOre(const Point2I* blockPos, uint32 objLevel);

// <LegoRR.exe @00439370>
//#define Level_GenerateCrystal ((void (__cdecl* )(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage))0x00439630)
void __cdecl Level_GenerateCrystal(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage);

// <LegoRR.exe @004394b0>
//#define Level_GenerateOre ((void (__cdecl* )(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage))0x00439770)
void __cdecl Level_GenerateOre(const Point2I* blockPos, uint32 objLevel, OPTIONAL const Point2F* worldPos, bool32 showInfoMessage);

// <LegoRR.exe @004395e0>
//#define LegoObject_GetLangName ((const char* (__cdecl* )(LegoObject* liveObj))0x004398a0)
const char* __cdecl LegoObject_GetLangName(LegoObject* liveObj);

// <LegoRR.exe @004396c0>
//#define Object_GetTypeName ((const char* (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID))0x00439980)
const char* __cdecl Object_GetTypeName(LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @00439790>
//#define Object_GetLangTheName ((const char* (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID))0x00439a50)
const char* __cdecl Object_GetLangTheName(LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @00439860>
//#define Object_GetLangName ((const char* (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID))0x00439b20)
const char* __cdecl Object_GetLangName(LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @00439930>
//#define LegoObject_GetTypeAndID ((void (__cdecl* )(LegoObject* liveObj, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID))0x00439bf0)
void __cdecl LegoObject_GetTypeAndID(LegoObject* liveObj, OUT LegoObject_Type* objType, OUT LegoObject_ID* objID);

// <LegoRR.exe @00439950>
//#define Object_LoadToolNames ((void (__cdecl* )(const Gods98::Config* config, const char* gameName))0x00439c10)
void __cdecl Object_LoadToolNames(const Gods98::Config* config, const char* gameName);

// <LegoRR.exe @00439990>
//#define LegoObject_RequestPowerGridUpdate ((void (__cdecl* )(void))0x00439c50)
void __cdecl LegoObject_RequestPowerGridUpdate(void);

// <LegoRR.exe @004399c0>
//#define LegoObject_IsVehicleDoneLoading ((bool32 (__cdecl* )(LegoObject* liveObj))0x00439c80)
bool32 __cdecl LegoObject_IsVehicleDoneLoading(LegoObject* liveObj);

// <LegoRR.exe @00439a20>
bool32 __cdecl LegoObject_TryCollectObject(LegoObject* liveObj, LegoObject* targetObj);

// <LegoRR.exe @00439b80>
//#define LegoObject_CanVehicleDeliver ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* otherObj))0x00439e40)
bool32 __cdecl LegoObject_CanVehicleDeliver(LegoObject* liveObj, LegoObject* otherObj);

// <LegoRR.exe @00439bd0>
//#define LegoObject_CanCarryObject ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* targetObj, bool32 param_3))0x00439e90)
bool32 __cdecl LegoObject_CanCarryObject(LegoObject* liveObj, LegoObject* targetObj, bool32 param_3);

// <LegoRR.exe @00439c80>
//#define LegoObject_CompleteVehicleUpgrade ((void (__cdecl* )(LegoObject* liveObj))0x00439f40)
void __cdecl LegoObject_CompleteVehicleUpgrade(LegoObject* liveObj);

// <LegoRR.exe @00439cd0>
//#define LegoObject_SetLevel ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 newLevel))0x00439f90)
bool32 __cdecl LegoObject_SetLevel(LegoObject* liveObj, uint32 newLevel);

// <LegoRR.exe @00439cf0>
//#define LegoObject_IsSmallTeleporter ((bool32 (__cdecl* )(LegoObject* liveObj))0x00439fb0)
bool32 __cdecl LegoObject_IsSmallTeleporter(LegoObject* liveObj);

// <LegoRR.exe @00439d10>
//#define LegoObject_IsBigTeleporter ((bool32 (__cdecl* )(LegoObject* liveObj))0x00439fd0)
bool32 __cdecl LegoObject_IsBigTeleporter(LegoObject* liveObj);

// <LegoRR.exe @00439d30>
//#define LegoObject_IsWaterTeleporter ((bool32 (__cdecl* )(LegoObject* liveObj))0x00439ff0)
bool32 __cdecl LegoObject_IsWaterTeleporter(LegoObject* liveObj);

// <LegoRR.exe @00439d50>
//#define LegoObject_FindAdjacentCrossBlock ((bool32 (__cdecl* )(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos))0x0043a010)
bool32 __cdecl LegoObject_FindAdjacentCrossBlock(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos);

// <LegoRR.exe @00439e10>
//#define LegoObject_FindGetOutAtLandBlock ((bool32 (__cdecl* )(LegoObject* liveObj, OUT Point2I* blockPos))0x0043a0d0)
bool32 __cdecl LegoObject_FindGetOutAtLandBlock(LegoObject* liveObj, OUT Point2I* blockPos);

// <LegoRR.exe @00439e40>
//#define LegoObject_FindGetInAtLandBlock ((bool32 (__cdecl* )(LegoObject* liveObj, const Point2I* blockPos))0x0043a100)
bool32 __cdecl LegoObject_FindGetInAtLandBlock(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @00439e70>
void __cdecl LegoObject_DropCarriedObject(LegoObject* liveObj, bool32 putAway);

// <LegoRR.exe @0043a120>
bool32 __cdecl LegoObject_TryRequestOrDumpCarried(LegoObject* liveObj, const Point2I* blockPos, const Point2F* worldPos, bool32 place, bool32 setRouteFlag8);

// <LegoRR.exe @0043a300>
bool32 __cdecl LegoObject_TryDepositCarried(LegoObject* liveObj, LegoObject* destObj);

// <LegoRR.exe @0043a5f0>
//#define LegoObject_GetDepositNull ((Gods98::Container* (__cdecl* )(LegoObject* liveObj))0x0043a8b0)
Gods98::Container* __cdecl LegoObject_GetDepositNull(LegoObject* liveObj);

// <LegoRR.exe @0043a650>
LegoObject* __cdecl LegoObject_SpawnCarryableObject(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel);

// <LegoRR.exe @0043a7c0>
//#define LegoObject_CanSpawnCarryableObject ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID))0x0043aa80)
bool32 __cdecl LegoObject_CanSpawnCarryableObject(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @0043a850>
//#define LegoObject_PutAwayCarriedObject ((void (__cdecl* )(LegoObject* liveObj, LegoObject* carriedObj))0x0043ab10)
void __cdecl LegoObject_PutAwayCarriedObject(LegoObject* liveObj, LegoObject* carriedObj);

// <LegoRR.exe @0043a8f0>
void __cdecl LegoObject_AddCrystalsStored(LegoObject* liveObj_unused, uint32 crystalAmount);

// <LegoRR.exe @0043a910>
void __cdecl LegoObject_AddOreStored(LegoObject* liveObj_unused, uint32 oreAmount);

// <LegoRR.exe @0043a930>
//#define LegoObject_WaterVehicle_Unregister ((void (__cdecl* )(LegoObject* liveObj))0x0043abf0)
void __cdecl LegoObject_WaterVehicle_Unregister(LegoObject* liveObj);

// <LegoRR.exe @0043a960>
//#define LegoObject_WaterVehicle_Register ((void (__cdecl* )(LegoObject* liveObj))0x0043ac20)
void __cdecl LegoObject_WaterVehicle_Register(LegoObject* liveObj);

// <LegoRR.exe @0043a9e0>
//#define LegoObject_RegisterVehicle__callsForWater ((void (__cdecl* )(LegoObject* liveObj))0x0043aca0)
void __cdecl LegoObject_RegisterVehicle__callsForWater(LegoObject* liveObj);

// <LegoRR.exe @0043a9f0>
//#define LegoObject_TryStampAtCrystalCarrier ((void (__cdecl* )(LegoObject* liveObj1, LegoObject* liveObj2))0x0043acb0)
void __cdecl LegoObject_TryStampAtCrystalCarrier(LegoObject* liveObj1, LegoObject* liveObj2);

// <LegoRR.exe @0043aab0>
void __cdecl LegoObject_RockMonster_TryStampPath(LegoObject* liveObj);

// <LegoRR.exe @0043abf0>
//#define LegoObject_AttackPath ((void (__cdecl* )(LegoObject* liveObj))0x0043aeb0)
void __cdecl LegoObject_AttackPath(LegoObject* liveObj);

// <LegoRR.exe @0043ac90>
//#define LegoObject_Callback_StampMiniFigureWithCrystal ((bool32 (__cdecl* )(LegoObject* targetObj, LegoObject* stamperObj))0x0043af50)
bool32 __cdecl LegoObject_Callback_StampMiniFigureWithCrystal(LegoObject* targetObj, void* pStamperObj);

// <LegoRR.exe @0043ad50>
//#define LegoObject_TryGenerateSlug ((LegoObject* (__cdecl* )(LegoObject* originObj, LegoObject_ID objID))0x0043b010)
LegoObject* __cdecl LegoObject_TryGenerateSlug(LegoObject* originObj, LegoObject_ID objID);





// <LegoRR.exe @0043aea0>
LegoObject* __cdecl LegoObject_TryGenerateRMonsterAtRandomBlock(void);

// Fails if `objType != LegoObject_RockMonster`.
// <LegoRR.exe @0043af30>
LegoObject* __cdecl LegoObject_TryGenerateRMonster(CreatureModel* objModel, LegoObject_Type objType, LegoObject_ID objID, uint32 bx, uint32 by);

// <LegoRR.exe @0043b270>
//#define LegoObject_UpdateAll ((void (__cdecl* )(real32 elapsedGame))0x0043b530)
void __cdecl LegoObject_UpdateAll(real32 elapsedGame);

// <LegoRR.exe @0043b320>
//#define LegoObject_RemoveAll ((void (__cdecl* )(void))0x0043b5e0)
void __cdecl LegoObject_RemoveAll(void);

// RunThroughLists wrapper for LegoObject_Remove.
// <LegoRR.exe @0043b350>
//#define LegoObject_Callback_Remove ((bool32 (__cdecl* )(LegoObject* liveObj, void* unused))0x0043b610)
bool32 __cdecl LegoObject_Callback_Remove(LegoObject* liveObj, void* unused);

// <LegoRR.exe @0043b360>
//#define LegoObject_DoPickSphereSelection ((bool32 (__cdecl* )(uint32 mouseX, uint32 mouseY, LegoObject** selectedObj))0x0043b620)
bool32 __cdecl LegoObject_DoPickSphereSelection(uint32 mouseX, uint32 mouseY, LegoObject** selectedObj);

// <LegoRR.exe @0043b3b0>
//#define LegoObject_Callback_PickSphereSelection ((bool32 (__cdecl* )(LegoObject* liveObj, SearchObjectMouseXY_c* search))0x0043b670)
bool32 __cdecl LegoObject_Callback_PickSphereSelection(LegoObject* liveObj, SearchObjectMouseXY_c* search);

// <LegoRR.exe @0043b6c0>
//#define LegoObject_DoDragSelection ((void (__cdecl* )(Gods98::Viewport* view, const Point2F* dragStart, const Point2F* dragEnd))0x0043b980)
void __cdecl LegoObject_DoDragSelection(Gods98::Viewport* view, const Point2F* dragStart, const Point2F* dragEnd);

// <LegoRR.exe @0043b770>
//#define LegoObject_CallbackDoSelection ((bool32 (__cdecl* )(LegoObject* liveObj, SearchViewportWindow_14* search))0x0043ba30)
bool32 __cdecl LegoObject_CallbackDoSelection(LegoObject* liveObj, SearchViewportWindow_14* search);

// <LegoRR.exe @0043b820>
void __cdecl LegoObject_SwapPolyFP(LegoObject* liveObj, uint32 cameraNo, bool32 on);

// if onCont is true, position of cont will be used in search.
// <LegoRR.exe @0043b850>
void __cdecl LegoObject_FP_SetRanges(LegoObject* liveObj, Gods98::Container* cont, real32 medPolyRange, real32 highPolyRange, bool32 onCont);

// <LegoRR.exe @0043b8d0>
bool32 __cdecl LegoObject_FP_Callback_SwapPolyMeshParts(LegoObject* liveObj, void* data);

// <LegoRR.exe @0043baf0>
bool32 __cdecl LegoObject_IsBusy(LegoObject* liveObj);

// <LegoRR.exe @0043bb20>
void __cdecl LegoObject_UpdateBuildingDeposit(LegoObject* liveObj);

// <LegoRR.exe @0043bbc0>
void __cdecl LegoObject_FinishEnteringWallHole(LegoObject* liveObj);

// Called for both unit deaths from loss of health, and manual teleports to the LMS Explorer.
// Requires the objects health to be set to <= 0.0f beforehand.
// Requires that non-Building objects are not frozen, or in the middle of a teleport-down animation.
// <LegoRR.exe @0043bc40>
//#define LegoObject_UpdateRemoval ((void (__cdecl* )(LegoObject* liveObj))0x0043bf00)
void __cdecl LegoObject_UpdateRemoval(LegoObject* liveObj);

// <LegoRR.exe @0043c200>
bool32 __cdecl LegoObject_CanSupportOxygenForType(LegoObject_Type consumerType, LegoObject_ID consumerID, LegoObject_Type producerType, LegoObject_ID producerID);

// <LegoRR.exe @0043c280>
bool32 __cdecl LegoObject_Callback_SumOfOxygenCoefs(LegoObject* liveObj, real32* oxygenCoef);

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// <LegoRR.exe @0043c2b0>
//#define LegoObject_UpdateAllRadarSurvey ((void (__cdecl* )(real32 elapsedGame, bool32 inRadarMapView))0x0043c570)
void __cdecl LegoObject_UpdateAllRadarSurvey(real32 elapsedGame, bool32 inRadarMapView);

// DRAW MODE: Only Draw API drawing calls can be used within this function.
// DATA: bool32* inRadarMapView
// <LegoRR.exe @0043c2f0>
//#define LegoObject_Callback_UpdateRadarSurvey ((bool32 (__cdecl* )(LegoObject* liveObj, void* pInRadarMapView))0x0043c5b0)
bool32 __cdecl LegoObject_Callback_UpdateRadarSurvey(LegoObject* liveObj, void* pInRadarMapView);

// <LegoRR.exe @0043c3e0>
bool32 __cdecl LegoObject_CanFireAtRockMonster(LegoObject* liveObj);

// <LegoRR.exe @0043c440>
Weapon_KnownType __cdecl LegoObject_GetEquippedBeam(LegoObject* liveObj);

// Function cannot return true unless param_3 is non-zero.
// <LegoRR.exe @0043c490>
bool32 __cdecl LegoObject_IsTargetActiveAndValidWeapon(LegoObject* liveObj_unused, LegoObject* routeToObject, Weapon_KnownType knownWeapon);

// <LegoRR.exe @0043c4c0>
void __cdecl LegoObject_FireAtRockMonsterTarget(LegoObject* liveObj);

// <LegoRR.exe @0043c530>
void __cdecl LegoObject_UpdateAttackRockMonsterTask(LegoObject* liveObj);

// <LegoRR.exe @0043c570>
//#define LegoObject_UpdatePowerConsumption ((void (__cdecl* )(LegoObject* liveObj))0x0043c830)
void __cdecl LegoObject_UpdatePowerConsumption(LegoObject* liveObj);

// <LegoRR.exe @0043c650>
//#define LegoObject_CheckCanSteal ((bool32 (__cdecl* )(LegoObject* liveObj))0x0043c910)
bool32 __cdecl LegoObject_CheckCanSteal(LegoObject* liveObj);

// <LegoRR.exe @0043c6b0>
//#define LegoObject_UpdateElapsedTimes ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x0043c970)
void __cdecl LegoObject_UpdateElapsedTimes(LegoObject* liveObj, real32 elapsed);

// DATA: real32* pElapsed
// <LegoRR.exe @0043c810>
//#define LegoObject_Callback_Update ((bool32 (__cdecl* )(LegoObject* liveObj, real32* pElapsed))0x0043cad0)
bool32 __cdecl LegoObject_Callback_Update(LegoObject* liveObj, void* pElapsed);

// <LegoRR.exe @0043eea0>
//#define LegoObject_ProccessCarriedObjects ((void (__cdecl* )(LegoObject* liveObj))0x0043f160)
void __cdecl LegoObject_ProccessCarriedObjects(LegoObject* liveObj);

// <LegoRR.exe @0043f100>
//#define LegoObject_ClearDockOccupiedFlag ((void (__cdecl* )(LegoObject* unused_liveObj, LegoObject* liveObj))0x0043f3c0)
void __cdecl LegoObject_ClearDockOccupiedFlag(LegoObject* unused_liveObj, LegoObject* liveObj);

// <LegoRR.exe @0043f130>
//#define LegoObject_TriggerFrameCallback ((void (__cdecl* )(Gods98::Container* cont, void* data))0x0043f3f0)
void __cdecl LegoObject_TriggerFrameCallback(Gods98::Container* cont, void* data);

// <LegoRR.exe @0043f150>
//#define LegoObject_QueueTeleport ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID))0x0043f410)
bool32 __cdecl LegoObject_QueueTeleport(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID);

// <LegoRR.exe @0043f190>
//#define LegoObject_UpdateTeleporter ((void (__cdecl* )(LegoObject* liveObj))0x0043f450)
void __cdecl LegoObject_UpdateTeleporter(LegoObject* liveObj);

// Removes the first teleport-down reference that matches the specified object.
// <LegoRR.exe @0043f560>
//#define LegoObject_RemoveTeleportDownReference ((bool32 (__cdecl* )(LegoObject* teleportDownObj))0x0043f820)
bool32 __cdecl LegoObject_RemoveTeleportDownReference(LegoObject* teleportDownObj);

// Removes the teleport-down reference if it matches the specified object. Returns true on match.
// DATA: LegoObject* teleportDownObj
// <LegoRR.exe @0043f580>
//#define LegoObject_Callback_RemoveTeleportDownReference ((bool32 (__cdecl* )(LegoObject* liveObj, void* teleportDownObj))0x0043f840)
bool32 __cdecl LegoObject_Callback_RemoveTeleportDownReference(LegoObject* liveObj, void* pTeleportDownObj);

// <LegoRR.exe @0043f5b0>
//#define LegoObject_TrainMiniFigureInstant ((void (__cdecl* )(LegoObject* liveObj, LegoObject_AbilityFlags trainFlags))0x0043f870)
void __cdecl LegoObject_TrainMiniFigureInstant(LegoObject* liveObj, LegoObject_AbilityFlags trainFlags);

// <LegoRR.exe @0043f6a0>
//#define LegoObject_AddDamage2 ((void (__cdecl* )(LegoObject* liveObj, real32 damage, bool32 showVisual, real32 elapsed))0x0043f960)
void __cdecl LegoObject_AddDamage2(LegoObject* liveObj, real32 damage, bool32 showVisual, real32 elapsed);

// <LegoRR.exe @0043f7d0>
//#define LegoObject_UpdateEnergyHealthAndContact ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x0043fa90)
void __cdecl LegoObject_UpdateEnergyHealthAndContact(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @0043fb40>
//#define LegoObject_MiniFigurePlayHurtSound ((bool32 (__cdecl* )(LegoObject* liveObj, real32 elapsed, real32 damage))0x0043fe00)
bool32 __cdecl LegoObject_MiniFigurePlayHurtSound(LegoObject* liveObj, real32 elapsed, real32 damage);

// <LegoRR.exe @0043fc20>
bool32 __cdecl LegoObject_TryUnloadCarriedOnInvalidTerrain(LegoObject* carriedObj);

// <LegoRR.exe @0043fdc0>
//#define LegoObject_CanUnloadCarriedVehicle ((bool32 (__cdecl* )(LegoObject* liveObj))0x00440080)
bool32 __cdecl LegoObject_CanUnloadCarriedVehicle(LegoObject* liveObj);

// <LegoRR.exe @0043fe70>
//#define LegoObject_TryFindLoad ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* targetObj))0x00440130)
bool32 __cdecl LegoObject_TryFindLoad(LegoObject* liveObj, LegoObject* targetObj);

// <LegoRR.exe @0043fff0>
bool32 __cdecl LegoObject_TryDock(LegoObject* liveObj);

// <LegoRR.exe @00440130>
void __cdecl LegoObject_DockQueuedBoatsAtBlock(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @004401b0>
//#define LegoObject_UpdateDriverState ((bool32 (__cdecl* )(LegoObject* liveObj, bool32 param_2))0x00440470)
bool32 __cdecl LegoObject_UpdateDriverState(LegoObject* liveObj, bool32 param_2);

// <LegoRR.exe @004403d0>
//#define LegoObject_TryFindDriver ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* drivableObj))0x00440690)
bool32 __cdecl LegoObject_TryFindDriver(LegoObject* liveObj, LegoObject* drivableObj);

// <LegoRR.exe @004407b0>
void __cdecl LegoObject_DoDynamiteExplosionRadiusCallbacks(LegoObject* liveObj, real32 damageRadius, real32 maxDamage, real32 wakeRadius);

// <LegoRR.exe @00440800>
bool32 __cdecl LegoObject_Callback_DynamiteExplosion(LegoObject* liveObj, void* search);

// <LegoRR.exe @004408c0>
void __cdecl LegoObject_DoBirdScarerRadiusCallbacks(OPTIONAL LegoObject* liveObj, OPTIONAL const Point2F* wPos, real32 radius);

// DATA: SearchDynamiteRadius*
// <LegoRR.exe @00440920>
bool32 __cdecl LegoObject_Callback_BirdScarer(LegoObject* liveObj, void* search);

// <LegoRR.exe @004409e0>
//#define LegoObject_SetActivity ((void (__cdecl* )(LegoObject* liveObj, Activity_Type activityType, uint32 repeatCount))0x00440ca0)
void __cdecl LegoObject_SetActivity(LegoObject* liveObj, Activity_Type activityType, uint32 repeatCount);

// <LegoRR.exe @00440a10>
//#define LegoObject_UpdateCarrying ((void (__cdecl* )(LegoObject* liveObj))0x00440cd0)
void __cdecl LegoObject_UpdateCarrying(LegoObject* liveObj);

// <LegoRR.exe @00440bf0>
//#define LegoObject_SetBoulderTexture ((void (__cdecl* )(LegoObject* liveObj, Gods98::Container_Texture* contTexture))0x00440eb0)
void __cdecl LegoObject_SetBoulderTexture(LegoObject* liveObj, Gods98::Container_Texture* contTexture);

// <LegoRR.exe @00440c30>
//#define LegoObject_Route_BuildListToTarget ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count))0x00440ef0)
bool32 __cdecl LegoObject_Route_BuildListToTarget(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count);

// <LegoRR.exe @00440c70>
//#define LegoObject_Route_BuildListWithoutScore ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* coun, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data))0x00440f30)
bool32 __cdecl LegoObject_Route_BuildListWithoutScore(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data);

// <LegoRR.exe @004410f0>
//#define LegoObject_Route_BuildList ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data))0x004413b0)
bool32 __cdecl LegoObject_Route_BuildList(LegoObject* liveObj, uint32 bx, uint32 by, uint32 bxTarget, uint32 byTarget, OUT sint32** bxList, OUT sint32** byList, OUT uint32* count, OPTIONAL LegoObject_RouteChooseBlockCallback callback, void* data);

// <LegoRR.exe @00441700>
//#define LegoObject_Route_Begin ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 count, const sint32* bxList, const sint32* byList, OPTIONAL const Point2F* finalPosition))0x004419c0)
bool32 __cdecl LegoObject_Route_Begin(LegoObject* liveObj, uint32 count, const sint32* bxList, const sint32* byList, OPTIONAL const Point2F* finalPosition);

// <LegoRR.exe @00441940>
//#define LegoObject_Route_End ((void (__cdecl* )(LegoObject* liveObj, bool32 completed))0x00441c00)
void __cdecl LegoObject_Route_End(LegoObject* liveObj, bool32 completed);

// <LegoRR.exe @00441b30>
//#define LegoObject_Interrupt ((void (__cdecl* )(LegoObject* liveObj, bool32 actStand, bool32 dropCarried))0x00441df0)
void __cdecl LegoObject_Interrupt(LegoObject* liveObj, bool32 actStand, bool32 dropCarried);

// <LegoRR.exe @00441ea0>
void __cdecl LegoObject_DestroyBoulder_AndCreateExplode(LegoObject* liveObj);

// <LegoRR.exe @00441ed0>
//#define LegoObject_FireBeamWeaponAtObject ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* targetObj, Weapon_KnownType knownWeapon))0x00442190)
bool32 __cdecl LegoObject_FireBeamWeaponAtObject(LegoObject* liveObj, LegoObject* targetObj, Weapon_KnownType knownWeapon);

// <LegoRR.exe @004420d0>
//#define LegoObject_CreateWeaponProjectile ((void (__cdecl* )(LegoObject* liveObj, Weapon_KnownType knownWeapon))0x00442390)
void __cdecl LegoObject_CreateWeaponProjectile(LegoObject* liveObj, Weapon_KnownType knownWeapon);

// <LegoRR.exe @00442210>
//#define LegoObject_StartCrumbling ((void (__cdecl* )(LegoObject* liveObj))0x004424d0)
void __cdecl LegoObject_StartCrumbling(LegoObject* liveObj);

// <LegoRR.exe @00442260>
//#define LegoObject_GetPosition ((void (__cdecl* )(LegoObject* liveObj, OUT real32* xPos, OUT real32* yPos))0x00442520)
void __cdecl LegoObject_GetPosition(LegoObject* liveObj, OUT real32* xPos, OUT real32* yPos);

// <LegoRR.exe @004422a0>
//#define LegoObject_GetFaceDirection ((void (__cdecl* )(LegoObject* liveObj, OUT Point2F* dir2D))0x00442560)
void __cdecl LegoObject_GetFaceDirection(LegoObject* liveObj, OUT Point2F* dir2D);

// <LegoRR.exe @00442300>
//#define LegoObject_SetHeadingOrDirection ((void (__cdecl* )(LegoObject* liveObj, real32 theta, OPTIONAL const Vector3F* dir))0x004425c0)
void __cdecl LegoObject_SetHeadingOrDirection(LegoObject* liveObj, real32 theta, OPTIONAL const Vector3F* dir);

// <LegoRR.exe @00442480>
//#define LegoObject_GetHeading ((real32 (__cdecl* )(LegoObject* liveObj))0x00442740)
real32 __cdecl LegoObject_GetHeading(LegoObject* liveObj);

// <LegoRR.exe @004424f0>
//#define LegoObject_GetBlockPos ((bool32 (__cdecl* )(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by))0x004427b0)
bool32 __cdecl LegoObject_GetBlockPos(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by);

// <LegoRR.exe @00442540>
//#define LegoObject_GetWorldZCallback ((real32 (__cdecl* )(real32 xPos, real32 yPos, Map3D* map))0x00442800)
real32 __cdecl LegoObject_GetWorldZCallback(real32 xPos, real32 yPos, Map3D* map);

// The same as `LegoObject_GetWorldZCallback`, but returns a lower Z value with over Lake terrain.
// Objects wading in a lake (aka, not sailing) will have their Z lowered a bit, and have it at the lowest near the center of a lake BLOCK.
// <LegoRR.exe @00442560>
//#define LegoObject_GetWorldZCallback_Lake ((real32 (__cdecl* )(real32 xPos, real32 yPos, Map3D* map))0x00442820)
real32 __cdecl LegoObject_GetWorldZCallback_Lake(real32 xPos, real32 yPos, Map3D* map);

// <LegoRR.exe @004425f0>
//#define LegoObject_UpdateRoutingVectors ((void (__cdecl* )(LegoObject* liveObj, real32 xPos, real32 yPos))0x004428b0)
void __cdecl LegoObject_UpdateRoutingVectors(LegoObject* liveObj, real32 xPos, real32 yPos);

// <LegoRR.exe @004428a0>
//#define LegoObject_SetPositionAndHeading ((void (__cdecl* )(LegoObject* liveObj, real32 xPos, real32 yPos, real32 theta, bool32 assignHeading))0x00442b60)
void __cdecl LegoObject_SetPositionAndHeading(LegoObject* liveObj, real32 xPos, real32 yPos, real32 theta, bool32 assignHeading);

// <LegoRR.exe @00442b10>
//#define LegoObject_FP_UpdateMovement ((sint32 (__cdecl* )(LegoObject* liveObj, real32 elapsed, OUT real32* transSpeed))0x00442dd0)
sint32 __cdecl LegoObject_FP_UpdateMovement(LegoObject* liveObj, real32 elapsed, OUT real32* transSpeed);

// Recalculates the "sticky" position (and sometimes orientation) of an object based on the world.
// This refers to behaviours that have objects snap to certain planes and face certain directions.
// Example: All units' Z positions try to match the world's surface Z position.
// <LegoRR.exe @00442f80>
//#define LegoObject_UpdateWorldStickyPosition ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x00443240)
void __cdecl LegoObject_UpdateWorldStickyPosition(LegoObject* liveObj, real32 elapsed);

// Updates the sticky position/orientation of a vehicle's driver to match that of the vehicle.
// REQUIRES: liveObj->vehicle != NULL and liveObj->driveObject != NULL
// <LegoRR.exe @00443510>
//#define LegoObject_UpdateDriverStickyPosition ((void (__cdecl* )(LegoObject* drivenVehicleObj))0x004437d0)
void __cdecl LegoObject_UpdateDriverStickyPosition(LegoObject* drivenVehicleObj);

// <LegoRR.exe @00443670>
bool32 __cdecl LegoObject_TryWaiting(LegoObject* liveObj);

// <LegoRR.exe @004436f0>
//#define LegoObject_IsRockMonsterCanGather ((bool32 (__cdecl* )(LegoObject* liveObj))0x004439b0)
bool32 __cdecl LegoObject_IsRockMonsterCanGather(LegoObject* liveObj);

// <LegoRR.exe @00443710>
//#define LegoObject_FindNearestValidBlock ((bool32 (__cdecl* )(LegoObject* liveObj, const Point2I* blockPos, OUT Point2I* out_blockPos, undefined4 unused))0x004439d0)
bool32 __cdecl LegoObject_FindNearestValidBlock(LegoObject* liveObj, const Point2I* blockPos, OUT Point2I* out_blockPos, undefined4 unused);

// <LegoRR.exe @004437f0>
void __cdecl LegoObject_RockMonster_DoWakeUp(LegoObject* liveObj);

// <LegoRR.exe @00443840>
//#define LegoObject_IsBlockRoutable ((bool32 (__cdecl* )(LegoObject* liveObj, const Point2I* blockPos, bool32* pAllowWall))0x00443b00)
bool32 __cdecl LegoObject_IsBlockRoutable(LegoObject* liveObj, const Point2I* blockPos, bool32* pAllowWall);

// <LegoRR.exe @004438b0>
//#define LegoObject_Route_UpdateMovement ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x00443b70)
void __cdecl LegoObject_Route_UpdateMovement(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @004440a0>
void __cdecl LegoObject_TryDock_AtObject2FC(LegoObject* liveObj);

// <LegoRR.exe @004440f0>
void __cdecl LegoObject_UpdateCarryingEnergy(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @00444260>
//#define LegoObject_TryFindRandomRoute ((bool32 (__cdecl* )(LegoObject* liveObj))0x00444520)
bool32 __cdecl LegoObject_TryFindRandomRoute(LegoObject* liveObj);

// <LegoRR.exe @00444460>
//#define LegoObject_TryRunAway ((void (__cdecl* )(LegoObject* liveObj, const Point2F* dir))0x00444720)
void __cdecl LegoObject_TryRunAway(LegoObject* liveObj, const Point2F* dir);

// <LegoRR.exe @00444620>
void __cdecl LegoObject_DoSlip(LegoObject* liveObj);

// <LegoRR.exe @00444680>
//#define LegoObject_Route_BuildNextCurve ((bool32 (__cdecl* )(LegoObject* liveObj, bool32 useRoutingPos, bool32 flags3_8, bool32 notFlags1_10000))0x00444940)
bool32 __cdecl LegoObject_Route_BuildNextCurve(LegoObject* liveObj, bool32 useRoutingPos, bool32 flags3_8, bool32 notFlags1_10000);

// <LegoRR.exe @00444fb0>
//#define LegoObject_FaceTowardsCamera ((void (__cdecl* )(LegoObject* liveObj, const Point2F* newFaceDir))0x00445270)
void __cdecl LegoObject_FaceTowardsCamera(LegoObject* liveObj, const Point2F* newFaceDir);

// <LegoRR.exe @004451e0>
//#define LegoObject_Route_AvoidSolidAlongCurve ((void (__cdecl* )(LegoObject* liveObj))0x004454a0)
void __cdecl LegoObject_Route_AvoidSolidAlongCurve(LegoObject* liveObj);

// DATA: LegoObject** pOtherObj
// <LegoRR.exe @00445340>
//#define LegoObject_Callback_PushCurveFromObject ((bool32 (__cdecl* )(LegoObject* liveObj1, void* pOtherObj))0x00445600)
bool32 __cdecl LegoObject_Callback_PushCurveFromObject(LegoObject* liveObj, void* pOtherObj);

// <LegoRR.exe @004455a0>
//#define LegoObject_Route_IsBlockedAhead ((bool32 (__cdecl* )(LegoObject* liveObj))0x00445860)
bool32 __cdecl LegoObject_Route_IsBlockedAhead(LegoObject* liveObj);

// Update scaring?
// <LegoRR.exe @004456e0>
//#define LegoObject_UpdateSlipAndScare ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x004459a0)
void __cdecl LegoObject_UpdateSlipAndScare(LegoObject* liveObj, real32 elapsed);

// Only mini-figure units trained to use explosives are effected.
// <LegoRR.exe @00445770>
//#define LegoObject_Callback_ScareTrainedMiniFiguresAwayFromTickingDynamite ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* otherObj))0x00445a30)
bool32 __cdecl LegoObject_Callback_ScareTrainedMiniFiguresAwayFromTickingDynamite(LegoObject* liveObj, void* pOtherObj);

// <LegoRR.exe @00445830>
//#define LegoObject_Callback_SlipAndScare ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* otherObj))0x00445af0)
bool32 __cdecl LegoObject_Callback_SlipAndScare(LegoObject* liveObj, void* pOtherObj);

// <LegoRR.exe @00445d70>
//#define LegoObject_FindCollision ((LegoObject* (__cdecl* )(LegoObject* liveObj, const Point2F* param_2, real32 param_3, bool32 param_4))0x00446030)
LegoObject* __cdecl LegoObject_FindCollision(LegoObject* liveObj, const Point2F* param_2, real32 param_3, bool32 param_4);

// Data: sint32* (unsure)
// <LegoRR.exe @00445df0>
//#define LegoObject_Callback_CollisionRadius ((bool32 (__cdecl* )(LegoObject* liveObj, void* search))0x004460b0)
bool32 __cdecl LegoObject_Callback_CollisionRadius(LegoObject* liveObj, void* search);

// DATA: SearchCollision_14*
// <LegoRR.exe @004460f0>
//#define LegoObject_Callback_CollisionBox ((bool32 (__cdecl* )(LegoObject* liveObj, void* search))0x004463b0)
bool32 __cdecl LegoObject_Callback_CollisionBox(LegoObject* liveObj, void* search);

// <LegoRR.exe @00446610>
//#define LegoObject_CalculateSpeeds ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed, OUT real32* routeSpeed, OUT real32* transSpeed))0x004468d0)
void __cdecl LegoObject_CalculateSpeeds(LegoObject* liveObj, real32 elapsed, OUT real32* routeSpeed, OUT real32* transSpeed);

// <LegoRR.exe @004468c0>
//#define LegoObject_Route_AppendAdjacentBlock ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by))0x00446b80)
bool32 __cdecl LegoObject_Route_AppendAdjacentBlock(LegoObject* liveObj, uint32 bx, uint32 by);

// <LegoRR.exe @004469c0>
//#define LegoObject_Route_SelectEntryIntoBlock ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, bool32 useWideRange, OPTIONAL OUT Direction* direction, bool32 countIs8))0x00446c80)
bool32 __cdecl LegoObject_Route_SelectEntryIntoBlock(LegoObject* liveObj, uint32 bx, uint32 by, bool32 useWideRange, OPTIONAL OUT Direction* direction, bool32 countIs8);

// <LegoRR.exe @00446e40>
//#define LegoObject_RouteToDig ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, bool32 tunnelDig))0x00447100)
bool32 __cdecl LegoObject_RouteToDig(LegoObject* liveObj, uint32 bx, uint32 by, bool32 tunnelDig);

// <LegoRR.exe @004470d0>
//#define LegoObject_PTL_GatherRock ((bool32 (__cdecl* )(LegoObject* liveObj))0x00447390)
bool32 __cdecl LegoObject_PTL_GatherRock(LegoObject* liveObj);

// <LegoRR.exe @004471b0>
//#define LegoObject_RouteToBoulder ((bool32 (__cdecl* )(LegoObject* liveObj, uint32 bx, uint32 by, LegoObject* boulderObj))0x00447470)
bool32 __cdecl LegoObject_RouteToBoulder(LegoObject* liveObj, uint32 bx, uint32 by, LegoObject* boulderObj);

// <LegoRR.exe @00447210>
//#define LegoObject_PTL_AttackBuilding ((bool32 (__cdecl* )(LegoObject* liveObj1, LegoObject* targetObj))0x004474d0)
bool32 __cdecl LegoObject_PTL_AttackBuilding(LegoObject* liveObj1, LegoObject* targetObj);

// <LegoRR.exe @004473b0>
//#define LegoObject_TryRouteCarryingToObject ((bool32 (__cdecl* )(LegoObject* liveObj, sint32 bx, sint32 by, LegoObject* targetObj))0x00447670)
bool32 __cdecl LegoObject_TryRouteCarryingToObject(LegoObject* liveObj, sint32 bx, sint32 by, LegoObject* targetObj);

// <LegoRR.exe @004474f0>
//#define LegoObject_BumpDamageRouteObject ((void (__cdecl* )(LegoObject* liveObj))0x004477b0)
void __cdecl LegoObject_BumpDamageRouteObject(LegoObject* liveObj);

// <LegoRR.exe @004475c0>
//#define LegoObject_UpdateRepairDrain ((bool32 (__cdecl* )(LegoObject* liveObj))0x00447880)
bool32 __cdecl LegoObject_UpdateRepairDrain(LegoObject* liveObj);

// <LegoRR.exe @00447730>
bool32 __cdecl LegoObject_Add25EnergyAndSetHealth(LegoObject* liveObj);

// <LegoRR.exe @00447780>
//#define LegoObject_RockMonster_ResumeGatherAfterThrowFailure ((void (__cdecl* )(LegoObject* liveObj))0x00447a40)
void __cdecl LegoObject_RockMonster_ResumeGatherAfterThrowFailure(LegoObject* liveObj);

// <LegoRR.exe @004477d0>
//#define LegoObject_Route_AimCarriedObjectAtTarget ((void (__cdecl* )(LegoObject* liveObj))0x00447a90)
void __cdecl LegoObject_Route_AimCarriedObjectAtTarget(LegoObject* liveObj);

// <LegoRR.exe @00447900>
void __cdecl LegoObject_DoBuildingsCallback_AttackByBoulder(LegoObject* liveObj);

// <LegoRR.exe @00447920>
bool32 __cdecl LegoObject_Callback_StopBoulderAttackOnBuilding(LegoObject* liveObj, LegoObject* buildingLiveObj);

// <LegoRR.exe @00447950>
//#define LegoObject_Hit ((void (__cdecl* )(LegoObject* liveObj, OPTIONAL const Point2F* dir, bool32 reactToHit))0x00447c10)
void __cdecl LegoObject_Hit(LegoObject* liveObj, OPTIONAL const Point2F* dir, bool32 reactToHit);

// <LegoRR.exe @00447b00>
void __cdecl LegoObject_TeleportDownBuilding(LegoObject* liveObj);

// <LegoRR.exe @00447b30>
//#define LegoObject_MoveAnimation ((real32 (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x00447df0)
real32 __cdecl LegoObject_MoveAnimation(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @00447c40>
//#define LegoObject_UpdateActivityChange ((bool32 (__cdecl* )(LegoObject* liveObj))0x00447f00)
bool32 __cdecl LegoObject_UpdateActivityChange(LegoObject* liveObj);

// <LegoRR.exe @00447ea0>
//#define LegoObject_SimpleObject_MoveAnimation ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x00448160)
void __cdecl LegoObject_SimpleObject_MoveAnimation(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @004487c0>
void __cdecl LegoObject_Debug_DropActivateDynamite(LegoObject* liveObj);

// <LegoRR.exe @00448800>
bool32 __cdecl LegoObject_TryDynamite(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @00448880>
bool32 __cdecl LegoObject_PlaceCarriedBirdScarerAt(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @004489a0>
//#define LegoObject_PlaceBirdScarer_AndTickDown ((bool32 (__cdecl* )(LegoObject* liveObj))0x00448c60)
bool32 __cdecl LegoObject_PlaceBirdScarer_AndTickDown(LegoObject* liveObj);

// <LegoRR.exe @00448a60>
//#define LegoObject_TryElecFence ((bool32 (__cdecl* )(LegoObject* liveObj, const Point2I* blockPos))0x00448d20)
bool32 __cdecl LegoObject_TryElecFence(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @00448c50>
bool32 __cdecl LegoObject_TryBuildPath(LegoObject* liveObj);

// <LegoRR.exe @00448c90>
//#define LegoObject_TryUpgrade ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject* targetObj, sint32 targetObjLevel))0x00448f50)
bool32 __cdecl LegoObject_TryUpgrade(LegoObject* liveObj, LegoObject* targetObj, sint32 targetObjLevel);

// <LegoRR.exe @00448eb0>
bool32 __cdecl LegoObject_TryTrain(LegoObject* liveObj, LegoObject* targetObj, bool32 set_0xE_or0xF);

// <LegoRR.exe @00449010>
bool32 __cdecl LegoObject_TryRechargeCarried(LegoObject* liveObj);

// <LegoRR.exe @004490a0>
bool32 __cdecl LegoObject_TryRepairDrainObject(LegoObject* liveObj, LegoObject* targetObj, bool32 setRouteFlag20, bool32 setLive4Flag400000);

// <LegoRR.exe @00449240>
bool32 __cdecl LegoObject_TryReinforceBlock(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @004492b0>
bool32 __cdecl LegoObject_TryClear(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @004493e0>
bool32 __cdecl LegoObject_MiniFigureHasBeamEquipped(LegoObject* liveObj);

// <LegoRR.exe @00449430>
bool32 __cdecl LegoObject_TryAttackRockMonster(LegoObject* liveObj, LegoObject* targetObj);

// <LegoRR.exe @00449520>
bool32 __cdecl LegoObject_TryAttackObject(LegoObject* liveObj, LegoObject* targetObj);

// <LegoRR.exe @00449610>
bool32 __cdecl LegoObject_TryAttackPath(LegoObject* liveObj, const Point2I* blockPos);

// <LegoRR.exe @00449700>
bool32 __cdecl LegoObject_TryDepart(LegoObject* liveObj);

// <LegoRR.exe @00449880>
bool32 __cdecl LegoObject_RouteToFaceBlock(LegoObject* liveObj, uint32 bx, uint32 by, real32 distFrom);

// <LegoRR.exe @00449980>
bool32 __cdecl LegoObject_Update_Reinforcing(LegoObject* liveObj, real32 elapsed, OUT bool32* finished);

// <LegoRR.exe @00449a70>
void __cdecl LegoObject_StartEating(LegoObject* liveObj);

// <LegoRR.exe @00449ac0>
bool32 __cdecl LegoObject_TryGoEat(LegoObject* liveObj1, LegoObject* liveObj2);

// <LegoRR.exe @00449c00>
//#define LegoObject_HideAllCertainObjects ((void (__cdecl* )(void))0x00449ec0)
void __cdecl LegoObject_HideAllCertainObjects(void);

// <LegoRR.exe @00449c20>
//#define LegoObject_FlocksCallback_HideCertainObjects ((void (__cdecl* )(Flocks* flockData, FlocksItem* subdata, void* data))0x00449ee0)
void __cdecl LegoObject_FlocksCallback_HideCertainObjects(Flocks* flockData, FlocksItem* subdata, void* data);

// <LegoRR.exe @00449cd0>
void __cdecl LegoObject_Hide2(LegoObject* liveObj, bool32 hide2);

// <LegoRR.exe @00449cf0>
//#define LegoObject_Callback_HideCertainObjects ((bool32 (__cdecl* )(LegoObject* liveObj, void* unused))0x00449fb0)
bool32 __cdecl LegoObject_Callback_HideCertainObjects(LegoObject* liveObj, void* unused);

// <LegoRR.exe @00449f50>
void __cdecl LegoObject_Hide(LegoObject* liveObj, bool32 hide);

// <LegoRR.exe @00449ff0>
bool32 __cdecl LegoObject_IsHidden(LegoObject* liveObj);

// <LegoRR.exe @0044a070>
//#define LegoObject_FP_GetPositionAndHeading ((void (__cdecl* )(LegoObject* liveObj, sint32 cameraFrame, OUT Vector3F* worldPos, OPTIONAL OUT Vector3F* dir))0x0044a330)
void __cdecl LegoObject_FP_GetPositionAndHeading(LegoObject* liveObj, sint32 cameraFrame, OUT Vector3F* worldPos, OPTIONAL OUT Vector3F* dir);

// <LegoRR.exe @0044a200>
//#define LegoObject_GetActivityContainer ((Gods98::Container* (__cdecl* )(LegoObject* liveObj))0x0044a4c0)
Gods98::Container* __cdecl LegoObject_GetActivityContainer(LegoObject* liveObj);

// <LegoRR.exe @0044a2a0>
//#define LegoObject_GetDrillNullPosition ((bool32 (__cdecl* )(LegoObject* liveObj, OUT real32* xPos, OUT real32* yPos))0x0044a560)
bool32 __cdecl LegoObject_GetDrillNullPosition(LegoObject* liveObj, OUT real32* xPos, OUT real32* yPos);

// <LegoRR.exe @0044a310>
//#define LegoObject_FP_Move ((void (__cdecl* )(LegoObject* liveObj, sint32 forward, sint32 strafe, real32 rotate))0x0044a5d0)
void __cdecl LegoObject_FP_Move(LegoObject* liveObj, sint32 forward, sint32 strafe, real32 rotate);

// <LegoRR.exe @0044a390>
void __cdecl LegoObject_RegisterRechargeSeam(const Point2I* blockPos);

// <LegoRR.exe @0044a3d0>
bool32 __cdecl LegoObject_FindNearestRechargeSeam(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos);

// <LegoRR.exe @0044a4b0>
void __cdecl LegoObject_RegisterSlimySlugHole(const Point2I* blockPos);

// <LegoRR.exe @0044a4f0>
bool32 __cdecl LegoObject_FindNearestSlugHole(LegoObject* liveObj, OPTIONAL OUT Point2I* blockPos);

// <LegoRR.exe @0044a5d0>
//#define LegoObject_FindNearestWall ((bool32 (__cdecl* )(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by, bool32 min1BlockDist, bool32 allowCorner, bool32 allowReinforced))0x0044a890)
bool32 __cdecl LegoObject_FindNearestWall(LegoObject* liveObj, OUT sint32* bx, OUT sint32* by, bool32 min1BlockDist, bool32 allowCorner, bool32 allowReinforced);

// DATA: Vector3F*
// <LegoRR.exe @0044a7a0>
//#define LegoObject_QsortCompareWallDistances ((bool32 (__cdecl* )(const void* a, const void* b))0x0044aa60)
bool32 __cdecl LegoObject_QsortCompareWallDistances(const void* a, const void* b);

// <LegoRR.exe @0044a7d0>
//#define LegoObject_LoadMeshLOD ((MeshLOD* (__cdecl* )(const Gods98::Config* act, const char* gameName, const char* dirname, LOD_PolyLevel polyLOD, uint32 numCameraFrames))0x0044aa90)
MeshLOD* __cdecl LegoObject_LoadMeshLOD(const Gods98::Config* act, const char* gameName, const char* dirname, LOD_PolyLevel polyLOD, uint32 numCameraFrames);

// mouseWorldPos is only optional if execute is false.
// <LegoRR.exe @0044a910>
//#define LegoObject_UpdateBuildingPlacement ((bool32 (__cdecl* )(LegoObject_Type objType, LegoObject_ID objID, bool32 leftReleased, bool32 rightReleased, OPTIONAL const Point2F* mouseWorldPos, uint32 mouseBlockX, uint32 mouseBlockY, bool32 execute, SelectPlace* selectPlace))0x0044abd0)
bool32 __cdecl LegoObject_UpdateBuildingPlacement(LegoObject_Type objType, LegoObject_ID objID, bool32 leftReleased, bool32 rightReleased,
													OPTIONAL const Point2F* mouseWorldPos, uint32 mouseBlockX, uint32 mouseBlockY,
													bool32 execute, SelectPlace* selectPlace);

// <LegoRR.exe @0044acc0>
//#define LegoObject_LoadObjTtsSFX ((void (__cdecl* )(const Gods98::Config* config, const char* gameName))0x0044af80)
void __cdecl LegoObject_LoadObjTtsSFX(const Gods98::Config* config, const char* gameName);

// <LegoRR.exe @0044ad80>
SFX_ID __cdecl LegoObject_GetObjTtSFX(LegoObject* liveObj);

// <LegoRR.exe @0044adc0>
//#define LegoObject_SetLevelEnding ((void (__cdecl* )(bool32 ending))0x0044b080)
void __cdecl LegoObject_SetLevelEnding(bool32 ending);

// <LegoRR.exe @0044ade0>
//#define LegoObject_DropVehicleCrystalCost ((void (__cdecl* )(LegoObject* liveObj))0x0044b0a0)
void __cdecl LegoObject_DropVehicleCrystalCost(LegoObject* liveObj);

// <LegoRR.exe @0044ae50>
//#define LegoObject_SpawnDropCrystals ((void (__cdecl* )(LegoObject* liveObj, sint32 crystalCount, bool32 param_3))0x0044b110)
void __cdecl LegoObject_SpawnDropCrystals(LegoObject* liveObj, sint32 crystalCount, bool32 param_3);

// <LegoRR.exe @0044af90>
void __cdecl LegoObject_DropStolenCrystals(LegoObject* liveObj);

// <LegoRR.exe @0044afb0>
//#define LegoObject_GenerateTinyRMs ((void (__cdecl* )(LegoObject* liveObj))0x0044b270)
void __cdecl LegoObject_GenerateTinyRMs(LegoObject* liveObj);

// <LegoRR.exe @0044b140>
//#define LegoObject_GenerateSmallSpiders ((void (__cdecl* )(uint32 bx, uint32 by, uint32 randSeed))0x0044b400)
void __cdecl LegoObject_GenerateSmallSpiders(uint32 bx, uint32 by, uint32 randSeed);

// <LegoRR.exe @0044b250>
//#define LegoObject_DoThrowLegoman ((void (__cdecl* )(LegoObject* liveObj, LegoObject* thrownObj))0x0044b510)
void __cdecl LegoObject_DoThrowLegoman(LegoObject* liveObj, LegoObject* thrownObj);

// <LegoRR.exe @0044b350>
bool32 __cdecl LegoObject_Tool_IsBeamWeapon(LegoObject_ToolType toolType);

// <LegoRR.exe @0044b370>
//#define LegoObject_MiniFigure_EquipTool ((void (__cdecl* )(LegoObject* liveObj, LegoObject_ToolType toolType))0x0044b630)
void __cdecl LegoObject_MiniFigure_EquipTool(LegoObject* liveObj, LegoObject_ToolType toolType);

// <LegoRR.exe @0044b480>
//#define LegoObject_HasToolEquipped ((bool32 (__cdecl* )(LegoObject* liveObj, LegoObject_ToolType toolType))0x0044b740)
bool32 __cdecl LegoObject_HasToolEquipped(LegoObject* liveObj, LegoObject_ToolType toolType);

// <LegoRR.exe @0044b4c0>
bool32 __cdecl LegoObject_HasToolForTask(LegoObject* liveObj, AITask_Type taskType);

// <LegoRR.exe @0044b500>
//#define LegoObject_DoGetTool ((sint32 (__cdecl* )(LegoObject* liveObj, LegoObject_ToolType toolType))0x0044b7c0)
sint32 __cdecl LegoObject_DoGetTool(LegoObject* liveObj, LegoObject_ToolType toolType);

// <LegoRR.exe @0044b680>
//#define LegoObject_Flocks_Initialise ((void (__cdecl* )(LegoObject* liveObj))0x0044b940)
void __cdecl LegoObject_Flocks_Initialise(LegoObject* liveObj);

// <LegoRR.exe @0044b7a0>
//#define LegoObject_Flocks_TransformMatrix ((void (__cdecl* )(Gods98::Container* resData, IN OUT Matrix4F* matrix, real32 scalar))0x0044ba60)
void __cdecl LegoObject_Flocks_TransformMatrix(Gods98::Container* resData, IN OUT Matrix4F* matrix, real32 scalar);

// <LegoRR.exe @0044b850>
//#define LegoObject_Flocks_Callback_SubdataOrientationAnim ((void (__cdecl* )(Flocks* flocksData, FlocksItem* subdata, real32* pElapsed))0x0044bb10)
void __cdecl LegoObject_Flocks_Callback_SubdataOrientationAnim(Flocks* flocksData, FlocksItem* subdata, real32* pElapsed);

// <LegoRR.exe @0044bab0>
//#define LegoObject_Flocks_Container_ReleaseCallback ((void (__cdecl* )(Flocks* flockData, FlocksItem* subdata, void* data))0x0044bd70)
void __cdecl LegoObject_Flocks_Container_ReleaseCallback(Flocks* flockData, FlocksItem* subdata, void* data);

// <LegoRR.exe @0044bae0>
//#define LegoObject_Flocks_Free ((void (__cdecl* )(Flocks* flockData))0x0044bda0)
void __cdecl LegoObject_Flocks_Free(Flocks* flockData);

// <LegoRR.exe @0044bb30>
//#define LegoObject_Flocks_SetParameters ((void (__cdecl* )(LegoObject* liveObj, bool32 additive))0x0044bdf0)
void __cdecl LegoObject_Flocks_SetParameters(LegoObject* liveObj, bool32 additive);

// <LegoRR.exe @0044bc30>
//#define LegoObject_Flocks_UpdateObject ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x0044bef0)
void __cdecl LegoObject_Flocks_UpdateObject(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @0044be30>
//#define LegoObject_FlocksDestroy ((void (__cdecl* )(LegoObject* liveObj))0x0044c0f0)
void __cdecl LegoObject_FlocksDestroy(LegoObject* liveObj);

// <LegoRR.exe @0044bf00>
//#define LegoObject_Flocks_UpdateDestroying ((void (__cdecl* )(real32* pElapsed))0x0044c1c0)
void __cdecl LegoObject_Flocks_UpdateDestroying(real32* pElapsed);

// <LegoRR.exe @0044bfd0>
bool32 __cdecl LegoObject_FinishRockMonsterCrumble(LegoObject* liveObj);

// <LegoRR.exe @0044c030>
//#define LegoObject_Freeze ((bool32 (__cdecl* )(LegoObject* liveObj, real32 freezerTime))0x0044c2f0)
bool32 __cdecl LegoObject_Freeze(LegoObject* liveObj, real32 freezerTime);

// <LegoRR.exe: address not established>
void __cdecl LegoObject_ExpireFreeze(LegoObject* liveObj);

// <LegoRR.exe @0044c150>
bool32 __cdecl LegoObject_Push(LegoObject* liveObj, const Point2F* pushVec2D, real32 pushDist);

// <LegoRR.exe @0044c1b0>
//#define LegoObject_UpdatePushing ((void (__cdecl* )(LegoObject* liveObj, real32 elapsed))0x0044c470)
void __cdecl LegoObject_UpdatePushing(LegoObject* liveObj, real32 elapsed);

// <LegoRR.exe @0044c4a0>
void __cdecl LegoObject_TryEnterLaserTrackerMode(LegoObject* liveObj);

// <LegoRR.exe @0044c500>
bool32 __cdecl LegoObject_Callback_ExitLaserTrackerMode(LegoObject* liveObj, void* unused);

// <LegoRR.exe @0044c530>
bool32 __cdecl LegoObject_MiniFigureHasBeamEquipped2(LegoObject* liveObj);

// Called by Panel_CheckCollision for type Panel_CameraControl.
// <LegoRR.exe @0044c550>
//#define LegoObject_CameraCycleUnits ((void (__cdecl* )(void))0x0044c810)
void __cdecl LegoObject_CameraCycleUnits(void);







// REPLACED BY: LegoObject_Callback_CameraCycleFindUnitByFlags
// DATA: OPTIONAL bool32* pNoBuildings (defaults to false when NULL).
// <LegoRR.exe @0044c5f0>
//#define LegoObject_Callback_CameraCycleFindUnit ((bool32 (__cdecl* )(LegoObject* liveObj, OPTIONAL void* pNoBuildings))0x0044c8b0)
bool32 __cdecl LegoObject_Callback_CameraCycleFindUnit(LegoObject* liveObj, OPTIONAL void* pNoBuildings);




#pragma endregion

}
