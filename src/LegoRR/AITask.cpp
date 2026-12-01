// AITask.cpp : 
//

#include "../Gods98/Main.h"
#include "../Gods98/Maths.h"

#include "Lego.h"
#include "Text.h"
#include "Bubble.h"
#include "Message.h"
#include "NERPs.h"
#include "Construction.h"

#include "LegoObject.h"
#include "Stats.h"
#include "AITask.h"
#include "Dependencies.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004b31c8>
AITask_Globs aiGlobs;
}

LegoRR::AITask_ListSet LegoRR::aiListSet = LegoRR::AITask_ListSet(LegoRR::aiGlobs);

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

/// Search record the reference-removal callbacks receive (an 8-byte stack struct
/// in the 1999 code; the callbacks read `blockPos`, and `digConnection` only for
/// the dig-matching case).
struct SearchAITaskDeselect_8 {
	const Point2I* blockPos;
	bool32 digConnection;
};

// <LegoRR.exe @00401cb0>
bool32 __cdecl LegoRR::AIPriority_GetType(const char* priorityName, OUT AI_Priority* priorityType)
{
	for (uint32 i = 0; i < AI_Priority_Count; i++) {
		if (::_stricmp(priorityName, aiGlobs.priorityName[i]) == 0) {
			*priorityType = (AI_Priority)i;
			return true;
		}
	}
	return false;
}

// <LegoRR.exe @00401cf0>
void __cdecl LegoRR::AITask_Initialise(void)
{

	for (uint32 i = 0; i < AITASK_MAXLISTS; i++) {
		aiGlobs.listSet[i] = nullptr;
	}

	aiGlobs.taskName[0]    = "AITask_Type_Goto";
	aiGlobs.taskName[1]    = "AITask_Type_Follow";
	aiGlobs.taskName[2]    = "AITask_Type_FollowAttack";
	aiGlobs.taskName[3]    = "AITask_Type_Collect";
	aiGlobs.taskName[4]    = "AITask_Type_Gather";
	aiGlobs.taskName[0xc]  = "AITask_Type_Clear";
	aiGlobs.taskName[5]    = "AITask_Type_Deposit";
	aiGlobs.taskName[6]    = "AITask_Type_Dump";
	aiGlobs.taskName[7]    = "AITask_Type_Request";
	aiGlobs.taskName[10]   = "AITask_Type_Repair";
	aiGlobs.taskName[8]    = "AITask_Type_Dig";
	aiGlobs.taskName[9]    = "AITask_Type_Dynamite";
	aiGlobs.taskName[0xb]  = "AITask_Type_Reinforce";
	aiGlobs.taskName[0xd]  = "AITask_Type_Wait";
	aiGlobs.taskName[0xe]  = "AITask_Type_AnimationWait";
	aiGlobs.taskName[0xf]  = "AITask_Type_ElecFence";
	aiGlobs.taskName[0x10] = "AITask_Type_Eat";
	aiGlobs.taskName[0x11] = "AITask_Type_GotoEat";
	aiGlobs.taskName[0x12] = "AITask_Type_FindDriver";
	aiGlobs.taskName[0x13] = "AITask_Type_GetTool";
	aiGlobs.taskName[0x14] = "AITask_Type_BirdScarer";
	aiGlobs.taskName[0x15] = "AITask_Type_Upgrade";
	aiGlobs.taskName[0x16] = "AITask_Type_BuildPath";
	aiGlobs.taskName[0x17] = "AITask_Type_Train";
	aiGlobs.taskName[0x18] = "AITask_Type_Depart";
	aiGlobs.taskName[0x19] = "AITask_Type_AttackPath";
	aiGlobs.taskName[0x1a] = "AITask_Type_AttackRockMonster";
	aiGlobs.taskName[0x1b] = "AITask_Type_Recharge";
	aiGlobs.taskName[0x1c] = "AITask_Type_Dock";
	aiGlobs.taskName[0x1d] = "AITask_Type_AttackObject";
	aiGlobs.taskName[0x1e] = "AITask_Type_FindLoad";

	aiGlobs.priorityName[0]    = "AI_Priority_Crystal";
	aiGlobs.priorityName[1]    = "AI_Priority_Ore";
	aiGlobs.priorityName[2]    = "AI_Priority_DefaultCollect";
	aiGlobs.priorityName[3]    = "AI_Priority_Destruction";
	aiGlobs.priorityName[4]    = "AI_Priority_Construction";
	aiGlobs.priorityName[5]    = "AI_Priority_Request";
	aiGlobs.priorityName[6]    = "AI_Priority_Reinforce";
	aiGlobs.priorityName[7]    = "AI_Priority_Repair";
	aiGlobs.priorityName[8]    = "AI_Priority_Clearing";
	aiGlobs.priorityName[9]    = "AI_Priority_Storage";
	aiGlobs.priorityName[10]   = "AI_Priority_Refining";
	aiGlobs.priorityName[0xb]  = "AI_Priority_HealthLow";
	aiGlobs.priorityName[0xc]  = "AI_Priority_GetIn";
	aiGlobs.priorityName[0xd]  = "AI_Priority_Upgrade";
	aiGlobs.priorityName[0xe]  = "AI_Priority_BuildPath";
	aiGlobs.priorityName[0xf]  = "AI_Priority_AttackRockMonster";
	aiGlobs.priorityName[0x10] = "AI_Priority_Barrier";
	aiGlobs.priorityName[0x11] = "AI_Priority_FindLoad";
	aiGlobs.priorityName[0x12] = "AI_Priority_Recharge";
	aiGlobs.priorityName[0x13] = "AI_Priority_UpgradeBuilding";
	aiGlobs.priorityName[0x14] = "AI_Priority_Gather";
	aiGlobs.priorityName[0x15] = "AI_Priority_Steal";
	aiGlobs.priorityName[0x16] = "AI_Priority_Punch";
	aiGlobs.priorityName[0x17] = "AI_Priority_Depart";
	aiGlobs.priorityName[0x18] = "AI_Priority_AttackPath";
	aiGlobs.priorityName[0x1a] = "AI_Priority_Congregate";
	aiGlobs.priorityName[0x19] = "AI_Priority_AttackObject";

	for (uint32 i = 0; i < AI_Priority_Count; i++) {
		aiGlobs.priorityValues[i] = 49;
	}

	aiGlobs.priorityValues[4]    = 60;
	aiGlobs.priorityValues[3]    = 40;
	aiGlobs.priorityValues[0]    = 55;
	aiGlobs.priorityValues[9]    = 5;
	aiGlobs.priorityValues[8]    = 20;
	aiGlobs.priorityValues[10]   = 15;
	aiGlobs.priorityValues[5]    = 20;
	aiGlobs.priorityValues[6]    = 70;
	aiGlobs.priorityValues[0xf]  = 56;
	aiGlobs.priorityValues[0x13] = 99;
	aiGlobs.priorityValues[0x15] = 90;
	aiGlobs.priorityValues[0x16] = 49;
	aiGlobs.priorityValues[0x14] = 49;
	aiGlobs.priorityValues[0x17] = 0;
	aiGlobs.priorityValues[0x18] = 20;
	aiGlobs.priorityValues[0x1a] = 99;
	aiGlobs.priorityValues[0x19] = 30;

	aiGlobs.freeList = nullptr;
	aiGlobs.listCount = 0;
	aiGlobs.flags = AITASK_GLOB_FLAG_INITIALISED;

}

// <LegoRR.exe @00402000>
/// Anything already asking for this kind of work on the same target (or the same
/// block) gets bumped to maximum priority, so duplicate requests don't compete.
void __cdecl LegoRR::AITask_BoostDuplicateRequests(AITask_Type taskType, LegoObject* liveObj, OPTIONAL const Point2I* blockPos)
{
	for (AITask* aiTask = aiGlobs.pendingTaskList; aiTask != nullptr; aiTask = aiTask->next) {
		if (aiTask->taskType == taskType) {
			if (liveObj != nullptr && liveObj == aiTask->targetObject) {
				aiTask->flags |= AITASK_FLAG_MAXIMUMPRIORITY;
			}
			if (blockPos != nullptr &&
				blockPos->x == aiTask->blockPos.x && blockPos->y == aiTask->blockPos.y)
			{
				aiTask->flags |= AITASK_FLAG_MAXIMUMPRIORITY;
			}
		}
	}
}

// <LegoRR.exe @00402060>
/// Store the priority type and refresh the task's priority *value* from the
/// current global table. Manually-selected (or already maxed) tasks are pinned
/// to 99 so the player/NERPs always win.
void __cdecl LegoRR::AITask_SetPriorityType(AITask* aiTask, AI_Priority priorityType)
{
	if ((aiTask->flags & (AITASK_FLAG_MANUALYSELECTED | AITASK_FLAG_MAXIMUMPRIORITY)) == AITASK_FLAG_NONE) {
		aiTask->priorityValue = aiGlobs.priorityValues[priorityType];
	}
	else {
		aiTask->priorityValue = 99;
	}
	aiTask->priorityType = priorityType;
}

// <LegoRR.exe @00402090>
/// Live-tune a priority's value (levels do this). Affects every task using it on
/// its next update pass.
void __cdecl LegoRR::AITask_Game_SetPriorityValue(AI_Priority priorityType, uint32 aiTaskValue)
{
	aiGlobs.priorityValues[priorityType] = aiTaskValue;
}

// <LegoRR.exe @004020a0>
/// Switch a whole priority category off/on (level scripts, NERPs). Disabled
/// priorities are only re-checked in `AITask_CleanupAndSortList`.
void __cdecl LegoRR::AITask_Game_SetPriorityOff(AI_Priority priorityType, bool32 off)
{
	aiGlobs.disabledPriorities[priorityType] = off;
}

/// Ask whether a priority category is currently switched off.
bool32 __cdecl LegoRR::AITask_Game_IsPriorityOff(AI_Priority priorityType)
{
	return aiGlobs.disabledPriorities[priorityType];
}

// <LegoRR.exe: no separate copy>
void __cdecl LegoRR::AITask_Shutdown(void)
{

	for (uint32 loop = 0; loop < AITASK_MAXLISTS; loop++) {
		if (aiGlobs.listSet[loop]) Gods98::Mem_Free(aiGlobs.listSet[loop]);
	}
	aiGlobs.freeList = nullptr;

	aiGlobs.flags = AITASK_GLOB_FLAG_NONE;
}

/// Called twice from `Level_Free`: the first call (`end == false`) wipes every
/// task and all per-level state and raises the REMOVING flag; the second call
/// just lowers that flag again. Everything in between (object/building removal)
/// runs with tasks disabled.
void __cdecl LegoRR::AITask_CleanupLevel(bool32 end)
{
	if (end) {
		aiGlobs.flags &= ~AITASK_GLOB_FLAG_REMOVING;
		return;
	}

	AITask_RunThroughLists(AITask_Callback_Remove, nullptr);

	aiGlobs.flags |= AITASK_GLOB_FLAG_REMOVING;
	aiGlobs.pendingTaskList = nullptr;
	aiGlobs.creatureTaskList = nullptr;

	std::memset(aiGlobs.requestObjCounts, 0, sizeof(aiGlobs.requestObjCounts));
	std::memset(aiGlobs.disabledPriorities, 0, sizeof(aiGlobs.disabledPriorities));
}

/// Creature stop-gathering switch: everyone gets a Depart task (and a Recharge
/// task to go home to), so clearing the level doesn't strand creatures.
// Passing `false` also resets any pending gather count first.
void __cdecl LegoRR::AITask_Game_SetNoGather(bool32 noGather)
{
	if (!noGather) {
		AITask_DoGather_Count(0);
	}

	AITask* aiTask = AITask_Create(AITask_Type_Depart);
	AITask_SetPriorityType(aiTask, AI_Priority_Depart);
	aiTask->flags |= AITASK_FLAG_DUPLICATE;
	aiTask->next = aiGlobs.creatureTaskList;
	aiGlobs.creatureTaskList = aiTask;

	aiTask = AITask_Create(AITask_Type_Recharge);
	AITask_InitTask_1(aiTask, AI_Priority_Crystal);
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_REALLOCATE) |
		(AITASK_FLAG_CARRYTASK | AITASK_FLAG_DUPLICATE);
}

// <LegoRR.exe @004021f0>
/// RunThroughLists callback used by the level cleanup: remove this task and keep
/// going (always `false`, so the whole set is walked).
bool32 __cdecl LegoRR::AITask_Callback_Remove(AITask* aiTask, void* unused_data)
{
	AITask_Remove(aiTask, true);
	return false;
}

// <LegoRR.exe @00402210>
/// Shared free wrapper (callers pass list/route buffers).
void __cdecl LegoRR::free2(void* ptr)
{
	Gods98::Mem_Free(ptr);
}

// <LegoRR.exe @00402220>
/// One AI tick. Order matters: retune the derived Barrier priority, run every
/// task's update, retire dead/finished Repair tasks, then sort and re-flag both
/// task lists, then update every live object.

void __cdecl LegoRR::AITask_UpdateAll(real32 elapsedGame)
{
	// Barrier is kept one notch above the busiest of the always-on priorities.
	// (1999 code: a nested max() macro over Ore/Crystal/Construction, re-evaluating the inner max.)
	#define AI_MAX(a, b) (((a) > (b)) ? (a) : (b))
	aiGlobs.priorityValues[AI_Priority_Barrier] = AI_MAX(AI_MAX(aiGlobs.priorityValues[AI_Priority_Ore],
		aiGlobs.priorityValues[AI_Priority_Crystal]), aiGlobs.priorityValues[AI_Priority_Construction]) + 1;
	#undef AI_MAX

	if (aiGlobs.flags & AITASK_GLOB_FLAG_DISABLEUPDATES) {
		return;
	}

	AITask_RunThroughLists((AITask_RunThroughListsCallback)0x00404250, &elapsedGame);

	// A Repair task is pointless if the building died (health <= 0) or is already
	// fully repaired (health >= 100). Upgrade-building repairs are exempt: they
	// run until the upgrade completes, not until health is maxed.
	for (AITask* aiTask = aiGlobs.pendingTaskList; aiTask != nullptr; aiTask = aiTask->next) {
		if (aiTask->taskType == AITask_Type_Repair &&
			(aiTask->flags & AITASK_FLAG_UPGRADEBUILDING) == AITASK_FLAG_NONE &&
			(aiTask->targetObject->health <= 0.0f || aiTask->targetObject->health >= 100.0f))
		{
			aiTask->flags |= AITASK_FLAG_REMOVING;
		}
	}

	AITask_CleanupAndSortList(&aiGlobs.pendingTaskList);
	AITask_CleanupAndSortList(&aiGlobs.creatureTaskList);

	// The per-frame scratch pools are rebuilt from scratch each tick.
	aiGlobs.freeUnitCount = 0;
	aiGlobs.freeCreatureCount = 0;

	/// WIP SAFETY: the three big per-tick internals below are implemented in this
	/// file, but their behaviour is NOT yet verified in-game (a first attempt at
	/// `Callback_UpdateObject` put the game in a loop). Until each one is verified
	/// on its own, call the ORIGINAL implementations by address — their entry
	/// points are deliberately unhooked, so the vanilla code is intact there.
	/// Re-enable them ONE AT A TIME, each with its own in-level test.
	///
	///   stock 0x00404280  AITask_Callback_UpdateObject (per-object tick)
	///   stock 0x00405c10  AITask_AssignMiniFigureTasks       (mini-figure assignment)
	///   stock 0x00405950  AITask_AssignCreatureTasks       (creature assignment)
	LegoObject_RunThroughListsSkipUpgradeParts(
		(LegoObject_RunThroughListsCallback)0x00404280, &elapsedGame);
	((void (__cdecl*)(void))0x00405c10)();
	((void (__cdecl*)(void))0x00405950)();
}

// <LegoRR.exe @00402310>
/// Housekeeping pass over one task list: unlink+remove finished tasks, refresh
/// each task's enabled state and priority value, apply the Dig special cases,
/// then sort the survivors by priority (highest first).
void __cdecl LegoRR::AITask_CleanupAndSortList(IN OUT AITask** ref_aiTask)
{
	AITask* overflowTail = nullptr;
	AITask* aiTask;
	AITask* next;
	AITask* prev = nullptr;
	AITask* sortList[300];
	uint32 count, i;
	bool32 anyWall;

	for (aiTask = *ref_aiTask; aiTask != nullptr; aiTask = next) {
		next = aiTask->next;
		if (aiTask->flags & AITASK_FLAG_REMOVING) {
			if (prev != nullptr) {
				prev->next = next;
			}
			else {
				*ref_aiTask = next;
			}
			AITask_Remove(aiTask, false);
		}
		else {
			prev = aiTask;
		}
	}

	count = 0;
	for (aiTask = *ref_aiTask; aiTask != nullptr; aiTask = next) {
		next = aiTask->next;
		if (count == 300) {
			overflowTail = aiTask;
			break;
		}
		sortList[count++] = aiTask;

		if (!aiGlobs.disabledPriorities[aiTask->priorityType] ||
			(aiTask->flags & AITASK_FLAG_MAXIMUMPRIORITY))
		{
			aiTask->flags &= ~AITASK_FLAG_DISABLED;
			if (!(aiTask->flags & (AITASK_FLAG_MANUALYSELECTED | AITASK_FLAG_MAXIMUMPRIORITY))) {
				aiTask->priorityValue = aiGlobs.priorityValues[aiTask->priorityType];
			}
			else {
				aiTask->priorityValue = 99;
			}
		}
		else {
			aiTask->flags |= AITASK_FLAG_DISABLED;
		}

		if (aiTask->taskType == AITask_Type_Dig) {
			if (aiTask->flags & AITASK_FLAG_DIGCONNECTION) {
				Point2I connectionPoints[4] = {
					{ 0,  0 }, {  0, -1 }, { -1, -1 }, { -1, 0 },
				};
				anyWall = false;
				for (i = 0; i < 4; i++) {
					if (Level_Block_IsWall(aiTask->blockPos.x + connectionPoints[i].x, aiTask->blockPos.y + connectionPoints[i].y)) {
						anyWall = true;
					}
				}
				if (anyWall) {
					if (aiTask->priorityValue == 0) {
						aiTask->timeIn = 100.0f;
					}
				}
				else {
					aiTask->priorityValue = 0;
				}
			}
			else {
				if (Level_Block_IsNotWallOrGround(aiTask->blockPos.x, aiTask->blockPos.y)) {
					aiTask->priorityValue = 0;
				}
			}
		}
	}

	if (count != 0) {
		std::qsort(sortList, count, sizeof(AITask*), AITask_QSortCompare);
		for (i = 0; i < count - 1; i++) {
			sortList[i]->next = sortList[i + 1];
		}
		sortList[i]->next = overflowTail;
		*ref_aiTask = sortList[0];
	}
}

// <LegoRR.exe @00402510>
/// Request a dig at this block. Silently does nothing on blocks that are
/// immovable, lava, or not yet surveyed. `digConnection` marks a vertex
/// (connection) dig, which is treated differently when prioritising.
void __cdecl LegoRR::AITask_DoDig_AtBlockPos(const Point2I* blockPos, bool32 digConnection, bool32 manual)
{
	Lego_Level* level = noinline(Lego_GetLevel)();

	if (Level_Block_IsImmovable(blockPos) || Level_Block_IsLava(blockPos) ||
		!Level_Block_IsSurveyed(blockPos->x, blockPos->y))
	{
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_Dig);
	aiTask->blockPos = *blockPos;

	if (digConnection) {
		aiTask->flags |= AITASK_FLAG_DIGCONNECTION;
	}

	AITask_ApplyToSelectedUnits(aiTask, true);
	AITask_InitTask_1(aiTask, AI_Priority_Destruction);

	aiTask->flags |= AITASK_FLAG_NOTIMELIMIT;
	if (manual) {
		aiTask->flags |= AITASK_FLAG_MANUALYSELECTED;
	}

	if (!digConnection) {
		// Show the player which block is being dug on.
		Map3D_SetBlockHighlight(level->map, blockPos->x, blockPos->y, WALLHIGHLIGHT_DIG);
		level->blocks[level->width * blockPos->y + blockPos->x].flags1 |= BLOCK1_DIGREQUEST;
	}
}

// <LegoRR.exe @00402600>
/// Task routing setup: if the player has units selected right now, the task
/// applies to *them* (instead of the AI's own units) and their current
/// assignments are cancelled. `dropCarried` makes them drop what they hold.
void __cdecl LegoRR::AITask_ApplyToSelectedUnits(AITask* aiTask, bool32 dropCarried)
{
	if (!Message_AnyUnitSelected()) {
		return;
	}

	uint32* out_unitsCount = &aiTask->unitListCount;
	LegoObject*** out_unitsList = &aiTask->unitList;
	aiTask->flags = aiTask->flags | (AITASK_FLAG_IMMEDIATESELECTION | AITASK_FLAG_DUPLICATE);
	Message_CopySelectedUnits(out_unitsList, out_unitsCount);

	uint32 i = 0;
	if (*out_unitsCount > 0) {
		do {
			LegoObject_Route_End((*out_unitsList)[i], false);
			if (dropCarried) {
				LegoObject_DropCarriedObject((*out_unitsList)[i], false);
			}
			i = i + 1;
		} while (i < *out_unitsCount);
	}
}

// <LegoRR.exe @00402670>
/// Ask the units that can shoot rocks to attack this rock monster.
void __cdecl LegoRR::AITask_DoAttackRockMonster_Target(LegoObject* targetObj)
{
	Lego_Level* level = noinline(Lego_GetLevel)();

	if (targetObj == nullptr || !LegoObject_CanShootObject(targetObj)) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_AttackRockMonster);
	AITask_InitTask_1(aiTask, AI_Priority_AttackRockMonster);
	aiTask->targetObject = targetObj;
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_REALLOCATE) |
		(AITASK_FLAG_PAUSEDDUPLICATION | AITASK_FLAG_DUPLICATE);
}

// <LegoRR.exe @004026c0>
/// An idle unit standing next to something collectable asks to collect it.
/// Skipped while carrying, while in use by construction, or if a Collect for
/// this object already exists.
void __cdecl LegoRR::AITask_LiveObject_RequestCollectNearby(LegoObject* liveObj)
{
	if (liveObj->carryingThisObject != nullptr ||
		(liveObj->flags4 & LIVEOBJ4_USEDBYCONSTRUCTION) != LIVEOBJ4_NONE)
	{
		return;
	}
	if (!AITask_RunThroughLists((int (__cdecl *)(AITask *, void *))AITask_IsCollectAndSameTarget, liveObj)) {
		AITask_DoCollect(liveObj, 0.0f);
	}
}
// <LegoRR.exe @00402700>
/// RunThroughLists callback: is this an existing Collect task for this object?
bool32 __cdecl LegoRR::AITask_IsCollectAndSameTarget(AITask* aiTask, LegoObject* liveObj)
{
	return aiTask->taskType == AITask_Type_Collect && aiTask->targetObject == liveObj;
}

// <LegoRR.exe @00402720>
/// Request "go collect this object". The priority comes from what the object is
/// (crystals, ore, barriers and dynamite all behave differently), and any
/// already-pending collect for the same object is upgraded to a steal.
void __cdecl LegoRR::AITask_DoCollect(LegoObject* liveObj, real32 delay)
{
	AI_Priority priorityType = AI_Priority_DefaultCollect;

	AITask* aiTask = AITask_Create(AITask_Type_Collect);
	aiTask->targetObject = liveObj;
	aiTask->timeIn = delay;

	uint32 type = liveObj->type;

	if (type == LegoObject_PowerCrystal) {
		// A crystal that another unit is already carrying home is worth stealing.
		priorityType = (liveObj->flags3 & LIVEOBJ3_POWEROFF) ? AI_Priority_Recharge : AI_Priority_Crystal;
	} else if (type == LegoObject_Ore) {
		priorityType = AI_Priority_Ore;
	} else if (type == LegoObject_Barrier) {
		priorityType = AI_Priority_Barrier;
	} else if (type == LegoObject_Dynamite) {
		// Carrying dynamite is handled as a training request.
		aiTask->trainFlags = (LegoObject_AbilityType)type;
		priorityType = AI_Priority_Destruction;
	}

	AITask_InitTask_1(aiTask, priorityType);
	AITask_DoCollect_Target(liveObj);
}

// <LegoRR.exe @004027a0>
/// Request a path built at this block. Ignored if the block is already path, has
/// rubble on it, or the Path building isn't available yet.
void __cdecl LegoRR::AITask_DoBuildPath_AtPosition(const Point2I* blockPos)
{
	if (Level_Block_IsPath(blockPos)) {
		return;
	}

	if (Level_Block_GetRubbleLayers(blockPos) != 0) {
		return;
	}

	if (!Dependencies_Object_AreMet(LegoObject_Path, 0, 0)) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_BuildPath);
	aiTask->blockPos = *blockPos;
	AITask_InitTask_1(aiTask, AI_Priority_BuildPath);
}

// <LegoRR.exe @00402800>
/// Queue `count` gather tasks (0 means exactly one, marked as a duplicate).
void __cdecl LegoRR::AITask_DoGather_Count(sint32 count)
{
	bool32 singleTask = 0;

	if (count == 0) {
		singleTask = 1;
		count = 1;
	}

	for (uint32 i = 0; i < count; i++) {
		AITask* aiTask = AITask_Create(AITask_Type_Gather);
		AITask_SetPriorityType(aiTask, AI_Priority_Gather);
		if (singleTask) {
			aiTask->flags |= AITASK_FLAG_DUPLICATE;
		}
		AITask_Init_2_NoPriority(aiTask);
	}
}

// <LegoRR.exe @00402850>
/// Second half of a collect request: for crystals specifically, make sure a
/// high-priority "steal this crystal" task exists (creatures re-allocate to it).
void __cdecl LegoRR::AITask_DoCollect_Target(LegoObject* targetObj)
{
	if (targetObj->type != LegoObject_PowerCrystal) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_Collect);
	aiTask->targetObject = targetObj;
	AITask_SetPriorityType(aiTask, AI_Priority_Steal);
	AITask_Init_2_NoPriority(aiTask);
	aiTask->flags |= AITASK_FLAG_CREATUREREALLOCATE;
}

// <LegoRR.exe @00402890>
/// Request training at this building for a specific ability. Only buildings that
/// actually teach the ability qualify. Pilot/Driver/Sailor are "get in" jobs,
/// repair and dynamite get their own priorities, everything else upgrades.
void __cdecl LegoRR::AITask_DoTrain_Target(LegoObject* targetObj, LegoObject_AbilityFlags trainFlags, bool32 useSelection)
{
	if (!LegoObject_HasTraining(targetObj, trainFlags)) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_Train);
	aiTask->targetObject = targetObj;
	aiTask->trainFlags = (LegoObject_AbilityType)trainFlags;

	AI_Priority priorityType;
	switch (trainFlags) {
	case ABILITY_FLAG_PILOT:
		priorityType = AI_Priority_GetIn;
		break;
	case ABILITY_FLAG_SAILOR:
		priorityType = AI_Priority_GetIn;
		break;
	case ABILITY_FLAG_DRIVER:
		priorityType = AI_Priority_GetIn;
		break;
	case ABILITY_FLAG_DYNAMITE:
		priorityType = AI_Priority_Destruction;
		break;
	case ABILITY_FLAG_REPAIR:
		priorityType = AI_Priority_Repair;
		break;
	case ABILITY_FLAG_SCANNER:
		priorityType = AI_Priority_Construction;
		break;
	default:
		priorityType = AI_Priority_Upgrade;
		break;
	}

	if (useSelection) {
		AITask_ApplyToSelectedUnits(aiTask, true);
	}
	AITask_InitTask_1(aiTask, priorityType);

	aiTask->flags &= ~AITASK_FLAG_DUPLICATE;
}

// <LegoRR.exe @00402960>






void __cdecl LegoRR::AITask_DoFindDriver_Target(LegoObject* targetObj)
{
	if ((targetObj->flags2 & LIVEOBJ2_FINDINGDRIVER) != LIVEOBJ2_NONE) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_FindDriver);
	aiTask->targetObject = targetObj;
	targetObj->flags2 |= LIVEOBJ2_FINDINGDRIVER;

	if ((StatsObject_GetStatsFlags3(targetObj) & STATS3_NEEDSPILOT) != STATS3_NONE) {
		aiTask->trainFlags = LegoObject_AbilityType_Sailor;
	}
	else {
		if ((StatsObject_GetStatsFlags1(targetObj) & STATS1_CROSSLAND) != STATS1_NONE) {
			if ((StatsObject_GetStatsFlags1(targetObj) & STATS1_CROSSWATER) != STATS1_NONE) {
				aiTask->trainFlags = LegoObject_AbilityType_Sailor;
			}
			else {
				aiTask->trainFlags = LegoObject_AbilityType_Repair;
			}
		}
		else if ((StatsObject_GetStatsFlags1(targetObj) & STATS1_CROSSWATER) != STATS1_NONE) {
			aiTask->trainFlags = LegoObject_AbilityType_Driver;
		}
	}

	if ((StatsObject_GetStatsFlags3(targetObj) & STATS3_TAKECARRYINGDRIVERS) != STATS3_NONE &&
		(targetObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE)
	{
		aiTask->flags |= AITASK_FLAG_ACCEPTCARRYING;
	}

	AITask_ApplyToSelectedUnits(aiTask, (~(uint32)aiTask->flags >> 20) & 1);
	aiTask->flags &= ~AITASK_FLAG_DUPLICATE;
	AITask_InitTask_1(aiTask, AI_Priority_GetIn);
}
// <LegoRR.exe @00402a40>
/// Cancel every AttackPath task aimed at this block.
bool32 __cdecl LegoRR::AITask_RemoveAttackPathReferences(const Point2I* blockPos)
{
	SearchAITaskDeselect_8 search = { blockPos, false };
	return AITask_RunThroughLists(AITask_Callback_RemoveAttackPathReference, &search);
}

// <LegoRR.exe @00402a70>
/// RunThroughLists callback: flag a matching AttackPath task for removal.
bool32 __cdecl LegoRR::AITask_Callback_RemoveAttackPathReference(AITask* aiTask, void* pBlockPos)
{
	const SearchAITaskDeselect_8* search = (const SearchAITaskDeselect_8*)pBlockPos;

	if (aiTask->taskType == AITask_Type_AttackPath &&
		search->blockPos->x == aiTask->blockPos.x &&
		search->blockPos->y == aiTask->blockPos.y)
	{
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}

// <LegoRR.exe @00402aa0>
/// Cancel every AttackRockMonster task aimed at this rock monster.
void __cdecl LegoRR::AITask_RemoveAttackRockMonsterReferences(LegoObject* targetObj)
{
	AITask_RunThroughLists(AITask_Callback_RemoveAttackRockMonsterReference, targetObj);
}

// <LegoRR.exe @00402ac0>
/// RunThroughLists callback: flag a matching AttackRockMonster task for removal.
bool32 __cdecl LegoRR::AITask_Callback_RemoveAttackRockMonsterReference(AITask* aiTask, void* targetObj)
{
	if (aiTask->taskType == AITask_Type_AttackRockMonster && aiTask->targetObject == targetObj) {
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}

// <LegoRR.exe @00402ae0>
/// Cancel the dig/dynamite/reinforce requests for this block and un-highlight
/// it. A connection dig only cancels *connection* digs (and vice versa), while
/// dynamite and reinforce requests are always in scope.
void __cdecl LegoRR::AITask_RemoveWallReferences(const Point2I* blockPos, bool32 digConnection)
{
	Lego_Level* level = noinline(Lego_GetLevel)();

	SearchAITaskDeselect_8 search = { blockPos, digConnection };
	AITask_RunThroughLists(AITask_Callback_RemoveWallReference, &search);

	Map3D_ClearBlockHighlight(level->map, blockPos->x, blockPos->y);
}

// <LegoRR.exe @00402b30>
/// Cancel every Reinforce request for this block (and clear its highlight).
bool32 __cdecl LegoRR::AITask_RemoveReinforceReferences(const Point2I* blockPos)
{
	SearchAITaskDeselect_8 search = { blockPos, false };
	return AITask_RunThroughLists(AITask_Callback_RemoveReinforceReference, &search);
}

// <LegoRR.exe @00402b60>
/// Clear requests: either cancel them outright, or (delay) push the timer out
/// on each matching task so the crew gets a bit more time to finish.
bool32 __cdecl LegoRR::AITask_DelayOrRemoveClearReferences(const Point2I* blockPos, bool32 delay)
{
	SearchAITaskDeselect_8 search = { blockPos, false };

	if (delay) {
		return AITask_RunThroughLists(AITask_Callback_DelayClearReference, &search);
	}
	return AITask_RunThroughLists(AITask_Callback_RemoveClearReference, &search);
}

// <LegoRR.exe @00402bb0>
/// RunThroughLists callback: cancel a dig/dynamite/reinforce request that
/// matches the block (and the dig *kind* we were asked about), then free the
/// block's "busy" marker so something else can use it.
bool32 __cdecl LegoRR::AITask_Callback_RemoveWallReference(AITask* aiTask, void* pSearch)
{
	const SearchAITaskDeselect_8* search = (const SearchAITaskDeselect_8*)pSearch;
	bool32 affected = false;

	AITask_Type taskType = aiTask->taskType;
	if (taskType == AITask_Type_Dig) {
		if ((search->digConnection && (aiTask->flags & AITASK_FLAG_DIGCONNECTION)) ||
			(!search->digConnection && !(aiTask->flags & AITASK_FLAG_DIGCONNECTION)))
		{
			affected = true;
		}
	}
	else if (taskType == AITask_Type_Dynamite || taskType == AITask_Type_Reinforce) {
		affected = true;
	}

	if (affected &&
		search->blockPos->x == aiTask->blockPos.x &&
		search->blockPos->y == aiTask->blockPos.y)
	{
		aiTask->flags |= AITASK_FLAG_REMOVING;
		Level_Block_SetBusy(search->blockPos, false);
	}
	return false;
}

// <LegoRR.exe @00402c20>
/// RunThroughLists callback: cancel a Reinforce request for this block and
/// clear its highlight.

bool32 __cdecl LegoRR::AITask_Callback_RemoveReinforceReference(AITask* aiTask, void* pSearch)
{
	const SearchAITaskDeselect_8* search = (const SearchAITaskDeselect_8*)pSearch;
	const Point2I* taskPos = &aiTask->blockPos;

	if (aiTask->taskType == AITask_Type_Reinforce &&
		search->blockPos->x == taskPos->x &&
		search->blockPos->y == taskPos->y)
	{
		aiTask->flags |= AITASK_FLAG_REMOVING;
		Map3D_ClearBlockHighlight(noinline(Lego_GetMap)(), aiTask->blockPos.x, aiTask->blockPos.y);
	}
	return false;
}

// <LegoRR.exe @00402c70>
/// RunThroughLists callback: cancel a Clear request for this block.
bool32 __cdecl LegoRR::AITask_Callback_RemoveClearReference(AITask* aiTask, void* pBlockPos)
{
	const SearchAITaskDeselect_8* search = (const SearchAITaskDeselect_8*)pBlockPos;

	if (aiTask->taskType == AITask_Type_Clear &&
		search->blockPos->x == aiTask->blockPos.x &&
		search->blockPos->y == aiTask->blockPos.y)
	{
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}

// <LegoRR.exe @00402ca0>
/// RunThroughLists callback: instead of cancelling, push the Clear task's
/// countdown out to 500 (its timer counts *up* in this case), which the game
/// uses to stall a clear request for roughly 20 seconds of real time.
bool32 __cdecl LegoRR::AITask_Callback_DelayClearReference(AITask* aiTask, void* pBlockPos)
{
	const SearchAITaskDeselect_8* search = (const SearchAITaskDeselect_8*)pBlockPos;

	if (aiTask->taskType == AITask_Type_Clear &&
		search->blockPos->x == aiTask->blockPos.x &&
		search->blockPos->y == aiTask->blockPos.y)
	{
		aiTask->timeIn = 500.0f;
	}
	return false;
}

// <LegoRR.exe @00402cd0>
void __cdecl LegoRR::AITask_RemoveGetToolReferences(AITask* aiTask)
{
	if (aiTask->taskType == AITask_Type_GetTool) {
		if (aiTask->getToolTask != nullptr) {
			/// FIXME: This is USELESS USELESS USELESS USELESS! Passing the address of this function's
			///        parameter on the stack when it's trying to compare against field getToolTask!!!

			// Now for the real treat. THIS FUNCTION DOES NOTHING ANYWAY.
			// The callback returns true if the fields match, but outside of that.
			// ABSOLUTELY NOTHING is done with the result.
			AITask_RunThroughLists(AITask_Callback_FindGetToolReference, &aiTask);
		}
	}
	else {
		if (aiTask->getToolTask != nullptr) {

			// I'm going to assume this is a list of child tasks, that aren't managed by themselves or something(?)
			AITask* aiTaskUnk = aiGlobs.pendingTaskList; // Linked list for something.
			while (aiTaskUnk != nullptr) {

				if ((aiTaskUnk->taskType == AITask_Type_GetTool) && (aiTask->getToolTask == aiTaskUnk)) {
					aiTaskUnk->flags |= AITASK_FLAG_REMOVING; // Mark for removal.
					// No break after finding a match.... Why??
					// Having a duplicate task in the linked list can *potentially* cause infinite loops.
				}
				aiTaskUnk = aiTaskUnk->next;
			}
		}
	}
}

// <LegoRR.exe @00402d30>
/// RunThroughLists callback used by the GetTool cleanup: does this task point at
/// the same partner task? (Note the caller throws the result away — see
/// `AITask_RemoveGetToolReferences`.)
bool32 __cdecl LegoRR::AITask_Callback_FindGetToolReference(AITask* aiTask, void* otherTask)
{
	return aiTask->getToolTask == otherTask;
}

// <LegoRR.exe @00402d50>
/// Order dynamite placed on this wall. Fails on immovable terrain, non-walls, or
/// a block another job already owns (the busy flag is the lock).
bool32 __cdecl LegoRR::AITask_DoDynamite_AtBlockPos(const Point2I* blockPos, bool32 noRoutingUnk)
{
	const Lego_Block* block = &legoGlobs.currLevel->blocks[
		legoGlobs.currLevel->width * blockPos->y + blockPos->x];
	
	if (block->terrain == Lego_SurfaceType_Immovable ||
		!Level_Block_IsWall(blockPos->x, blockPos->y) ||
		Level_Block_IsBusy(blockPos))
	{
		return false;
	}

	AITask* aiTask = AITask_Create(AITask_Type_Dynamite);
	aiTask->blockPos = *blockPos;
	aiTask->objType = LegoObject_Dynamite;
	aiTask->objID = (LegoObject_ID)-1;
	aiTask->objLevel = 0;
	aiTask->flags |= AITASK_FLAG_CARRYTASK;

	if (!noRoutingUnk) {
		AITask_ApplyToSelectedUnits(aiTask, true);
	}
	AITask_InitTask_1(aiTask, AI_Priority_Destruction);

	AITask_PlaceRequestObject(blockPos, LegoObject_Dynamite, 0, 0);
	Level_Block_SetBusy(blockPos, true);
	Map3D_SetBlockHighlight(noinline(Lego_GetMap)(), blockPos->x, blockPos->y, WALLHIGHLIGHT_DYNAMITE);
	return true;
}

// <LegoRR.exe @00402e40>
/// Order a Bird Scarer ("Ooh Scary") placed on this ground block.
void __cdecl LegoRR::AITask_DoBirdScarer_AtPosition(const Point2I* blockPos)
{
	if (!Level_Block_IsGround(blockPos->x, blockPos->y)) {
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_BirdScarer);
	aiTask->blockPos = *blockPos;
	aiTask->objType = LegoObject_OohScary;
	aiTask->objID = (LegoObject_ID)-1;
	aiTask->objLevel = 0;
	aiTask->flags |= AITASK_FLAG_CARRYTASK;

	AITask_ApplyToSelectedUnits(aiTask, true);
	AITask_InitTask_1(aiTask, AI_Priority_Destruction);

	AITask_PlaceRequestObject(blockPos, LegoObject_OohScary, 0, 0);
}

// <LegoRR.exe @00402ec0>
/// A carry-capable vehicle with nothing to carry asks for a load. Sets the
/// object's "already looking" flag so it doesn't ask twice.
void __cdecl LegoRR::AITask_DoFindLoad(LegoObject* targetObj)
{
	if ((StatsObject_GetStatsFlags3(targetObj) & STATS3_CARRYVEHICLES) == STATS3_NONE ||
		(targetObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE ||
		(targetObj->flags4 & LIVEOBJ4_UNK_10000) != LIVEOBJ4_NONE)
	{
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_FindLoad);
	aiTask->targetObject = targetObj;
	targetObj->flags4 |= LIVEOBJ4_UNK_10000;

	AITask_InitTask_1(aiTask, AI_Priority_FindLoad);
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_DUPLICATE) |
		(AITASK_FLAG_ACCEPTCARRYING | AITASK_FLAG_REALLOCATE);
}

// <LegoRR.exe @00402f30>
/// Send a repair job to a building. `condition` marks a *building upgrade* repair
/// (which runs to completion rather than to full health) and is given the
/// higher Construction-band priority.
void __cdecl LegoRR::AITask_DoRepair_Target(LegoObject* targetObj, bool32 condition)
{
	AITask* aiTask = AITask_Create(AITask_Type_Repair);
	aiTask->targetObject = targetObj;
	aiTask->trainFlags = (LegoObject_AbilityType)ABILITY_FLAG_REPAIR; // a flag (0x10), as the original

	if (condition) {
		aiTask->flags |= AITASK_FLAG_UPGRADEBUILDING;
	}
	AITask_InitTask_1(aiTask, (condition ? AI_Priority_UpgradeBuilding : AI_Priority_Repair));
}

// <LegoRR.exe @00402f70>
/// Append a GotoEat job to this object's own task list (creatures keep a private
/// chain on `LegoObject::aiTask`; this is the append helper).
void __cdecl LegoRR::AITask_QueueGotoEat_Target(LegoObject* liveObj, LegoObject* targetObj)
{
	AITask* newAITask = AITask_Create(AITask_Type_GotoEat);
	newAITask->targetObject = targetObj;

	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = newAITask;
	}
	else {
		liveObj->aiTask = newAITask;
	}
}

// <LegoRR.exe @00402fb0>
/// Order an Electric Fence built on this block.
void __cdecl LegoRR::AITask_DoElecFence(const Point2I* blockPos)
{
	AITask* aiTask = AITask_Create(AITask_Type_ElecFence);
	aiTask->blockPos = *blockPos;
	aiTask->objType = LegoObject_ElectricFence;
	aiTask->objID = (LegoObject_ID)-1;
	aiTask->objLevel = 0;
	aiTask->flags |= AITASK_FLAG_CARRYTASK;

	AITask_ApplyToSelectedUnits(aiTask, true);
	AITask_InitTask_1(aiTask, AI_Priority_Construction);

	AITask_PlaceRequestObject(blockPos, LegoObject_ElectricFence, 0, 0);
	Level_Block_SetFenceRequest(blockPos->x, blockPos->y, true);
}

// <LegoRR.exe @00403030>
/// Order this wall reinforced. Only real, not-yet-reinforced walls qualify.
void __cdecl LegoRR::AITask_DoReinforce_AtBlockPos(const Point2I* blockPos)
{
	if (!Level_Block_IsWall(blockPos->x, blockPos->y) ||
		Level_Block_IsReinforced(blockPos->x, blockPos->y))
	{
		return;
	}

	AITask* aiTask = AITask_Create(AITask_Type_Reinforce);
	aiTask->blockPos = *blockPos;

	AITask_ApplyToSelectedUnits(aiTask, true);
	AITask_InitTask_1(aiTask, AI_Priority_Reinforce);

	Map3D_SetBlockHighlight(LegoRR::noinline(Lego_GetMap)(), blockPos->x, blockPos->y, WALLHIGHLIGHT_REINFORCE);
}

// <LegoRR.exe @004030b0>
/// Order rubble cleared from this block; `completeAction` is the message shown
/// (or NERP action taken) when the job finishes.
void __cdecl LegoRR::AITask_DoClear_AtPosition(const Point2I* blockPos, Message_Type completeAction)
{
	AITask* aiTask = AITask_Create(AITask_Type_Clear);
	aiTask->blockPos = *blockPos;
	aiTask->completeAction = completeAction;
	AITask_InitTask_1(aiTask, AI_Priority_Clearing);
}

// <LegoRR.exe @004030e0>
/// A task needs a tool to proceed: find which one (from the task type), then
/// create the linked GetTool task that fetches it. The two tasks point at each
/// other through `getToolTask`, and the original is parked with WAITINGFORTOOL.
void __cdecl LegoRR::AITask_DoGetTool_FromTask(AITask* aiTask)
{
	LegoObject_ToolType toolType;
	if (!Stats_FindToolFromTaskType(aiTask->taskType, &toolType)) {
		return;
	}

	aiTask->flags |= AITASK_FLAG_WAITINGFORTOOL;

	AITask* newAITask = AITask_Create(AITask_Type_GetTool);

	// The tool-fetching task inherits the original's assigned units, if any, so
	// a player-ordered job keeps the same crew through the fetch.
	if (aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) {
		newAITask->unitList = (LegoObject**)Gods98::Mem_Alloc(aiTask->unitListCount * sizeof(LegoObject*));
		memcpy(newAITask->unitList, aiTask->unitList, aiTask->unitListCount * sizeof(LegoObject*));
		newAITask->unitListCount = aiTask->unitListCount;
		newAITask->flags |= AITASK_FLAG_IMMEDIATESELECTION;
	}

	newAITask->flags |= AITASK_FLAG_REALLOCATE;
	newAITask->toolType = toolType;
	newAITask->getToolTask = aiTask;
	aiTask->getToolTask = newAITask;

	AITask_InitTask_1(newAITask, aiTask->priorityType);
}

// <LegoRR.exe @00403190>
/// Player "go get this tool" order.
bool32 __cdecl LegoRR::AITask_DoGetTool(LegoObject_ToolType toolType)
{
	AITask* aiTask = AITask_Create(AITask_Type_GetTool);
	aiTask->toolType = toolType;
	aiTask->getToolTask = nullptr;

	AITask_ApplyToSelectedUnits(aiTask, true);
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_DUPLICATE) | AITASK_FLAG_REALLOCATE;
	AITask_InitTask_1(aiTask, AI_Priority_DefaultCollect);
	return true;
}

// <LegoRR.exe @004031e0>
/// Does anyone who could take this job already carry the required tool? Checks
/// the player's selection if there is one, otherwise the idle-unit pool.
bool32 __cdecl LegoRR::AITask_AnyCandidateHasTool(LegoObject_ToolType toolType)
{
	if (Message_AnyUnitSelected()) {
		uint32 numSelected = Message_GetNumSelectedUnits();
		LegoObject** units = Message_GetSelectedUnits();
		for (uint32 i = 0; i < numSelected; i++) {
			if (LegoObject_HasToolEquipped(units[i], toolType)) {
				return true;
			}
		}
	}
	else {
		for (uint32 i = 0; i < aiGlobs.freeUnitCount; i++) {
			if (aiGlobs.freeUnitList[i] != nullptr && LegoObject_HasToolEquipped(aiGlobs.freeUnitList[i], toolType)) {
				return true;
			}
		}
	}
	return false;
}

// <LegoRR.exe @00403270>
/// Give each unit in the group a plain Goto order for this block. Units that
/// can't be commanded (no CANYESSIR), are already driven, or are carrying
/// something are skipped. `reevalTasks` drops their current plans first.
void __cdecl LegoRR::AITask_QueueGotoBlock_Group(LegoObject** unitList, uint32 unitCount, const Point2I* blockPos, bool32 reevalTasks)
{
	if (unitCount == 0) return;
	if (unitCount <= 0) return;

	for (; unitCount != 0; unitCount--, unitList++) {
		AITask* newAITask = AITask_Create(AITask_Type_Goto);
		newAITask->blockPos = *blockPos;
		newAITask->flags = AITASK_FLAG_VOLATILE;

		LegoObject* liveObj = *unitList;

		const StatsFlags1 flags1 = StatsObject_GetStatsFlags1(liveObj);
		if ((flags1 & STATS1_CANBEDRIVEN) != STATS1_NONE && liveObj->driveObject == nullptr) {
			continue;
		}
		if (liveObj->carryingThisObject != nullptr) {
			continue;
		}
		if ((liveObj->flags3 & LIVEOBJ3_CANYESSIR) == LIVEOBJ3_NONE) {
			continue;
		}

		if (reevalTasks) {
			AITask_ReevaluateObjectTasks(liveObj);
		}
		AITask* tail = AITask_GetObjectTaskListTail(liveObj);
		if (tail != nullptr) {
			tail->next = newAITask;
		}
		else {
			liveObj->aiTask = newAITask;
		}
	}
}

// <LegoRR.exe @00403320>
/// Queue an upgrade for this unit's building (mini-figures: the building they
/// stand on; vehicles: whatever they're docked with).
void __cdecl LegoRR::AITask_DoUpgrade(LegoObject* liveObj, sint32 newObjLevel)
{
	LegoObject* foundObj = nullptr;

	if (liveObj->type == LegoObject_MiniFigure &&
		(liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE)
	{
		Point2F pos;
		LegoObject_GetPosition(liveObj, &pos.x, &pos.y);
		foundObj = Level_GetBuildingAtPosition(&pos);
	}
	else if (liveObj->type == LegoObject_Vehicle) {
		foundObj = (LegoObject*)LegoObject_FindNearestTeleporterOrBuilding(liveObj);
	}

	if (foundObj == nullptr) {
		return;
	}

	AITask* newAITask = AITask_Create(AITask_Type_Upgrade);
	newAITask->targetObject = foundObj;
	newAITask->objLevel = newObjLevel;

	AITask_ReevaluateObjectTasks(liveObj);
	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = newAITask;
	}
	else {
		liveObj->aiTask = newAITask;
	}
}

// <LegoRR.exe @004033c0>
/// Append a Dock job (vehicle returns to its dock) to this object's list.
void __cdecl LegoRR::AITask_DoDock(LegoObject* liveObj)
{
	AITask* aiTask = AITask_Create(AITask_Type_Dock);
	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = aiTask;
	}
	else {
		liveObj->aiTask = aiTask;
	}
}

// <LegoRR.exe @004033f0>
/// "Everyone gather here" - a duplicate Goto on the creature task list at
/// Congregate priority.
void __cdecl LegoRR::AITask_DoGoto_Congregate(const Point2I* blockPos)
{
	AITask* aiTask = AITask_Create(AITask_Type_Goto);
	aiTask->blockPos = *blockPos;
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_REALLOCATE) | AITASK_FLAG_DUPLICATE;
	AITask_SetPriorityType(aiTask, AI_Priority_Congregate);
	AITask_Init_2_NoPriority(aiTask);
}

// <LegoRR.exe @00403430>
/// Cancel the gather order for this block: find and unlink the matching Goto on
/// the creature task list (only the first match is removed).
void __cdecl LegoRR::AITask_StopGoto_Congregate(const Point2I* blockPos)
{
	AITask *prev = nullptr;
	AITask *current = aiGlobs.creatureTaskList;
	
	if (current == nullptr) {
		return;
	}
	
	while (true) {
		AITask *next = current->next;
		
		if (current->taskType == AITask_Type_Goto &&
			current->blockPos.x == blockPos->x &&
			current->blockPos.y == blockPos->y) {
			
			if (prev != nullptr) {
				prev->next = next;
			} else {
				aiGlobs.creatureTaskList = next;
			}
			AITask_Remove(current, false);
			return;
		}
		
		prev = current;
		current = next;
		
		if (current == nullptr) {
			return;
		}
	}
}

// <LegoRR.exe @004034a0>
/// Creature attacks an object (creature-list task at AttackObject priority).
void __cdecl LegoRR::AITask_DoAttackObject(LegoObject* liveObj)
{
	AITask* aiTask = AITask_Create(AITask_Type_AttackObject);
	aiTask->targetObject = liveObj;
	AITask_SetPriorityType(aiTask, AI_Priority_AttackObject);
	AITask_Init_2_NoPriority(aiTask);
	aiTask->flags |= AITASK_FLAG_DUPLICATE;
}
// <LegoRR.exe @004034e0>
/// Attack a path/wall block (used by rock monsters breaking through).
void __cdecl LegoRR::AITask_DoAttackPath(Point2I* blockPos)
{
	AITask* aiTask = AITask_Create(AITask_Type_AttackPath);
	aiTask->blockPos = *blockPos;
	AITask_SetPriorityType(aiTask, AI_Priority_AttackPath);
	AITask_Init_2_NoPriority(aiTask);
}
// <LegoRR.exe @00403520>
/// Creature repairs an object (creature-list task at Punch priority).
void __cdecl LegoRR::AITask_DoRepair(LegoObject* liveObj)
{
	AITask* aiTask = AITask_Create(AITask_Type_Repair);
	aiTask->targetObject = liveObj;
	AITask_SetPriorityType(aiTask, AI_Priority_Punch);
	AITask_Init_2_NoPriority(aiTask);
	aiTask->flags |= AITASK_FLAG_DUPLICATE;
}
// <LegoRR.exe @00403560>
/// Cancel every creature repair task aimed at this object.
void __cdecl LegoRR::AITask_StopRepairForObject(LegoObject* liveObj)
{
	AITask* prev = nullptr;
	for (AITask* aiTask = aiGlobs.creatureTaskList; aiTask != nullptr; ) {
		AITask* next = aiTask->next;
		if (aiTask->taskType == AITask_Type_Repair && liveObj == aiTask->targetObject) {
			if (!(prev == nullptr)) {
				prev->next = next;
			} else {
				aiGlobs.creatureTaskList = next;
			}
			AITask_Remove(aiTask, false);
			aiTask = next;
			continue;
		}
		prev = aiTask;
		aiTask = next;
	}
}
// <LegoRR.exe @004035c0>
/// PTL helper: send a unit to a block, remembering which task asked for it.
/// Shows the unit's speech bubble only when this starts a fresh chain.
void __cdecl LegoRR::AITask_Game_PTL_GotoOrRMGoto(LegoObject* liveObj, const Point2I* blockPos, OPTIONAL AITask* referrerTask)
{
	AITask* newAITask = AITask_Create(AITask_Type_Goto);
	newAITask->blockPos = *blockPos;
	newAITask->referrerTask = referrerTask;

	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = newAITask;
	}
	else {
		liveObj->aiTask = newAITask;
		Bubble_ShowBubble(liveObj);
	}
}
// <LegoRR.exe @00403610>
/// Append a Deposit job for the object this unit is carrying.
void __cdecl LegoRR::AITask_QueueDepositInObject(LegoObject* liveObj, LegoObject* targetObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE) {
		return;
	}

	AITask* newAITask = AITask_Create(AITask_Type_Deposit);
	newAITask->targetObject = targetObj;

	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = newAITask;
	}
	else {
		liveObj->aiTask = newAITask;
	}
}
// <LegoRR.exe @00403650>
/// Give every unit in the group a Follow order for this object.
void __cdecl LegoRR::AITask_PushFollowObject_Group(LegoObject** unitList, uint32 unitCount, LegoObject* targetObj)
{
	if (unitCount == 0) return;
	if (unitCount <= 0) return;
	
	for (; unitCount != 0; unitCount--, unitList++) {
		AITask* newAITask = AITask_Create(AITask_Type_Follow);
		newAITask->targetObject = targetObj;
		newAITask->time = 0.0f;

		LegoObject* liveObj = *unitList;
		AITask_ReevaluateObjectTasks(liveObj);
		AITask* tail = AITask_GetObjectTaskListTail(liveObj);
		if (tail != nullptr) {
			tail->next = newAITask;
		}
		else {
			liveObj->aiTask = newAITask;
		}
	}
}
// <LegoRR.exe @004036c0>
/// PTL helper: follow a target and attack it when in range.
void __cdecl LegoRR::AITask_Game_PTL_FollowAttack(LegoObject* liveObj, LegoObject* targetObj)
{
	AITask* aiTask = AITask_Create(AITask_Type_FollowAttack);
	aiTask->targetObject = targetObj;
	aiTask->time = 0.0f;

	AITask* tail = AITask_GetObjectTaskListTail(liveObj);
	if (tail != nullptr) {
		tail->next = aiTask;
	}
	else {
		liveObj->aiTask = aiTask;
	}
}
// <LegoRR.exe @00403700>
/// A construction zone no longer needs the objects it requested: cancel every
/// Request task carrying this handle (optionally only for a specific object).
void __cdecl LegoRR::AITask_Construction_CancelRequests(uint32 constructHandle, bool32 checkObjType, LegoObject_Type objType, LegoObject_ID objID)
{
	for (AITask* aiTask = aiGlobs.pendingTaskList; aiTask != nullptr; aiTask = aiTask->next) {
		if (aiTask->taskType == AITask_Type_Request &&
			aiTask->constructHandle == constructHandle &&
			(!checkObjType || (objType == aiTask->objType && objID == aiTask->objID)))
		{
			aiTask->flags |= AITASK_FLAG_REMOVING;
		}
	}
}
// <LegoRR.exe @00403750>
/// A construction zone asks for an object to be delivered to a block. Without an
/// explicit offset the object is placed near the middle of the block.
void __cdecl LegoRR::AITask_DoRequest_ObjectType(LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel, const Point2I* blockPos, uint32 constructHandle, const Point2F* blockOffset, bool32 faceOutFlag)
{
	AITask* aiTask = AITask_Create(AITask_Type_Request);
	aiTask->objType = objType;
	aiTask->objID = objID;
	aiTask->objLevel = (uint32)objLevel;
	aiTask->blockPos = *blockPos;
	aiTask->constructHandle = constructHandle;

	if (blockOffset != nullptr) {
		aiTask->blockOffset = *blockOffset;
	} else {
		aiTask->blockOffset.x = Gods98::Maths_RandRange(0.4f, 0.6f);
		aiTask->blockOffset.y = Gods98::Maths_RandRange(0.4f, 0.6f);
	}

	if (faceOutFlag) {
		aiTask->flags |= AITASK_FLAG_FACEOUT;
	}

	aiTask->targetObject = nullptr;
	aiTask->time = 0.0f;

	AITask_InitTask_1(aiTask, AI_Priority_Request);
	aiTask->flags |= AITASK_FLAG_CARRYTASK;

	AITask_PlaceRequestObject(blockPos, objType, objID, objLevel);
}
// <LegoRR.exe @00403810>
/// Try to satisfy a Request immediately by placing the object in the world.
/// Ore has a generic id-0 form that spawns a full load into the nearest
/// processing building. If nothing can be placed, the level remembers the debt
/// in `requestObjCounts`.
void __cdecl LegoRR::AITask_PlaceRequestObject(const Point2I* blockPos, LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel)
{
	LegoObject* found = LegoObject_FindStoreForObject(blockPos, objType, objID, objLevel);

	if (found != nullptr) {
		if (LegoObject_SpawnCarryableObject(found, objType, objID, objLevel) != nullptr) {
			return;
		}
	} else {
		if (objID != (LegoObject_ID)0 && objType == LegoObject_Ore) {
			found = LegoObject_FindStoreForObject(blockPos, LegoObject_Ore, (LegoObject_ID)0, objLevel);
			if (found != nullptr) {
				LegoObject* building = LegoObject_FindResourceProcessingBuilding(
					nullptr, blockPos, LegoObject_Ore, 0);
				const uint32 maxCarry = StatsObject_GetMaxCarry(building);
				for (uint32 i = 0; i < maxCarry; i++) {
					LegoObject_SpawnCarryableObject(found, LegoObject_Ore, (LegoObject_ID)0, objLevel);
				}
				return;
			}
		}
	}

	aiGlobs.requestObjCounts[objType][objID][objLevel]++;
}
// <LegoRR.exe @004038c0>
/// Deliver a specific object type/id/level into this object (a refinery/store).
LegoRR::AITask* __cdecl LegoRR::AITask_DoDeposit_ObjectType(LegoObject* liveObj, LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel)
{
	AITask* aiTask = AITask_Create(AITask_Type_Deposit);
	aiTask->targetObject = liveObj;
	aiTask->time = 0.0f;
	aiTask->objType = objType;
	aiTask->objID = objID;
	aiTask->objLevel = (uint32)objLevel;

	AITask_InitTask_1(aiTask, AI_Priority_Refining);
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_REALLOCATE) |
		(AITASK_FLAG_CARRYTASK | AITASK_FLAG_NOTIMELIMIT | AITASK_FLAG_DUPLICATE);
	return aiTask;
}
// <LegoRR.exe @00403910>
/// Retry every outstanding object request (`requestObjCounts`), spawning what can
/// now be placed and decrementing the debt for what succeeded.
void __cdecl LegoRR::AITask_DoRequestObjectCallbacks(LegoObject* liveObj)
{
	uint32 objType = 0;
	uint32* p = &aiGlobs.requestObjCounts[0][0][0];
	do {
		uint32 objID = 0;
		do {
			uint32 objLevel = 0;
			do {
				sint32 spawned = 0;
				for (uint32 i = 0; i < *p; i++) {
					if (!AITask_IsObjectWanted((LegoObject_Type)objType, (LegoObject_ID)objID, (sint32)objLevel) ||
						LegoObject_SpawnCarryableObject(liveObj, (LegoObject_Type)objType,
							(LegoObject_ID)objID, (sint32)objLevel) != nullptr)
					{
						spawned++;
					}
				}
				objLevel++;
				*p -= spawned;
				p++;
			} while (objLevel < OBJECT_MAXLEVELS);
			objID++;
		} while (objID < LegoObject_ID_Count);
		objType++;
	} while (p < &aiGlobs.requestObjCounts[LegoObject_Type_Count][0][0]);
}
// <LegoRR.exe @004039a0>
/// A store/refinery finishes with an object: queue a low-priority Storage
/// deposit and retry any outstanding requests this unit can satisfy.
void __cdecl LegoRR::AITask_LiveObject_QueueStorageAndRetryRequests(LegoObject* liveObj)
{
	AITask* aiTask = AITask_DoDeposit_ObjectType(liveObj, LegoObject_None, (LegoObject_ID)-1, 0);
	AITask_SetPriorityType(aiTask, AI_Priority_Storage);
	AITask_DoRequestObjectCallbacks(liveObj);
}
// <LegoRR.exe @004039d0>
/// Send a creature to eat (high priority, no time limit).
void __cdecl LegoRR::AITask_DoGotoEat(LegoObject* liveObj)
{
	AITask* aiTask = AITask_Create(AITask_Type_GotoEat);
	aiTask->targetObject = liveObj;
	aiTask->time = 0.0f;

	AITask_InitTask_1(aiTask, AI_Priority_Crystal);
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_REALLOCATE) |
		(AITASK_FLAG_NOTIMELIMIT | AITASK_FLAG_DUPLICATE);
}
// <LegoRR.exe @00403a10>
/// Cancel any Deposit task aimed at this object (the store it was heading for
/// is gone).
bool32 __cdecl LegoRR::AITask_LiveObject_CancelDepositsTo(LegoObject* liveObj)
{
	return AITask_RunThroughLists((int (__cdecl *)(AITask*, void*))AITask_Callback_RemoveDepositToObject, liveObj);
}
// <LegoRR.exe @00403a30>
bool32 __cdecl LegoRR::AITask_Callback_RemoveDepositToObject(AITask* aiTask, LegoObject* liveObj)
{
	if (aiTask->taskType == AITask_Type_Deposit && liveObj == aiTask->targetObject) {
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}
// <LegoRR.exe @00403a50>
/// Forget a destroyed object. Walks the object's own task chain: REALLOCATE /
/// CREATUREREALLOCATE tasks are re-initialised (the work survives without the
/// target), everything else is dropped; then matching tasks on the global lists
/// are flagged for removal.
void __cdecl LegoRR::AITask_RemoveTargetObjectReferences(LegoObject* targetObj)
{
	if ((aiGlobs.flags & AITASK_GLOB_FLAG_REMOVING) != AITASK_GLOB_FLAG_NONE) {
		return;
	}

	AITask* aiTask = targetObj->aiTask;
	while (aiTask != nullptr) {
		const AITaskFlags aflags = aiTask->flags;
		AITask* taskNext = aiTask->next;

		if ((aflags & AITASK_FLAG_REALLOCATE) == AITASK_FLAG_NONE ||
			(aflags & AITASK_FLAG_REMOVING) != AITASK_FLAG_NONE)
		{
			if ((aflags & AITASK_FLAG_CREATUREREALLOCATE) == AITASK_FLAG_NONE ||
				(aflags & AITASK_FLAG_REMOVING) != AITASK_FLAG_NONE)
			{
				AITask_Remove(aiTask, false);
			}
			else {
				AITask_Init_2_NoPriority(aiTask);
			}
		}
		else {
			AITask_InitTask_1(aiTask, aiTask->priorityType);
		}
		aiTask = taskNext;
	}
	targetObj->aiTask = nullptr;

	AITask_RunThroughLists(AITask_Callback_RemoveTargetObjectReference, targetObj);
}
// <LegoRR.exe @00403ad0>
bool32 __cdecl LegoRR::AITask_Callback_RemoveTargetObjectReference(AITask* aiTask, void* targetObj)
{
	if (targetObj == aiTask->targetObject) {
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}
// <LegoRR.exe @00403af0>
/// A route finished (or was cancelled). On a completed Goto: advance the task
/// and, for rock monsters, post the GotoComplete event (their AI keys off it).

void __cdecl LegoRR::AITask_Route_End(LegoObject* liveObj, bool32 completed)
{
	AITask* objTask = liveObj->aiTask;
	if (objTask == nullptr) {
		return;
	}

	if (completed) {
		if (objTask->taskType == AITask_Type_Goto) {
			AITask_LiveObject_AdvanceTask(liveObj);
			if (liveObj->type == LegoObject_RockMonster) {
				((void (__cdecl*)(Message_Type, LegoObject*, uint32, const Point2I*))Message_PostEvent)(Message_RockMonsterGotoComplete, liveObj, 0, nullptr);
			}
		}
		return;
	}

	objTask->flags &= ~AITASK_FLAG_PERFORMING;
}

// <LegoRR.exe: no separate copy>
/// Cancel the "performing" state on this object's current task.
void __cdecl LegoRR::AITask_LiveObject_ClearPerforming(LegoObject* liveObj)
{
	if (liveObj->aiTask != nullptr) {
		liveObj->aiTask->flags &= ~AITASK_FLAG_PERFORMING;
	}
}
// <LegoRR.exe @00403b60>
/// A unit carrying objects has lost/changed them: drop the matching delivery
/// tasks for every object it holds.
void __cdecl LegoRR::AITask_LiveObject_DropCarriedDeliveryTasks(LegoObject* liveObj)
{
	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) == LIVEOBJ1_NONE ||
		(liveObj->flags1 & LIVEOBJ1_STORING) != LIVEOBJ1_NONE)
	{
		return;
	}

	for (uint32 i = 0; i < liveObj->numCarriedObjects; i++) {
		LegoObject* carriedObj = liveObj->carriedObjects[i];
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Deposit, carriedObj);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Dump, carriedObj);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Dynamite, carriedObj);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_ElecFence, carriedObj);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Request, carriedObj);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Gather, nullptr);
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_BirdScarer, carriedObj);
	}
}
// <LegoRR.exe @00403c00>
/// A unit is no longer carrying the object a task was delivering. Find the first
/// task of this type on the unit and, for the "carrying" task types, cancel the
/// delivery plan: re-queue the request (so the level still owes the object),
/// free the dynamite block, and issue a fresh collect for whatever it holds.
/// Other task types (e.g. Goto) are simply removed.

void __cdecl LegoRR::AITask_LiveObject_CancelDelivery(LegoObject* holderObj, AITask_Type taskType, LegoObject* carriedObj)
{
	if ((aiGlobs.flags & AITASK_GLOB_FLAG_REMOVING) != AITASK_GLOB_FLAG_NONE) {
		return;
	}

	AITask* prev = nullptr;
	for (AITask* aiTask = holderObj->aiTask; aiTask != nullptr; aiTask = aiTask->next) {
		if (taskType == aiTask->taskType) {
			if (aiTask->taskType == AITask_Type_Deposit || aiTask->taskType == AITask_Type_Request ||
				aiTask->taskType == AITask_Type_Dump || aiTask->taskType == AITask_Type_Collect ||
				aiTask->taskType == AITask_Type_Dynamite || aiTask->taskType == AITask_Type_ElecFence ||
				aiTask->taskType == AITask_Type_BirdScarer)
			{
				if (aiTask->taskType == AITask_Type_Request) {
					AITask_DoRequest_ObjectType(aiTask->objType, aiTask->objID, (sint32)aiTask->objLevel,
						&aiTask->blockPos, aiTask->constructHandle, &aiTask->blockOffset,
						aiTask->flags & AITASK_FLAG_FACEOUT);
				}
				if (aiTask->taskType == AITask_Type_Dynamite) {
					Level_Block_SetBusy(&aiTask->blockPos, false);
					Map3D_ClearBlockHighlight(noinline(Lego_GetMap)(), aiTask->blockPos.x, aiTask->blockPos.y);
				}
				AITask_DoCollect(carriedObj, 150.0f);
				AITask_DoCollect_Target(carriedObj);
			}

			if (prev != nullptr) {
				prev->next = aiTask->next;
			} else {
				holderObj->aiTask = aiTask->next;
			}
			AITask_Remove(aiTask, false);
			return;
		}
		prev = aiTask;
	}
}

// <LegoRR.exe @00403d10>
/// A task of this type has been completed by this unit. Applies the completion
/// effects and (when `removeTask`) takes the task off the unit:
///  - Request: place the requested resource into the construction zone, unless
///    the zone no longer wants it;
///  - Clear:  clear the rubble (a vehicle clears it instantly), post the
///    completion message, and free the block's busy/dozer flags;
///  - Train:  train the mini-figure and show the "man trained" message.
/// A completed Collect also cancels remaining collect references to the object.

void __cdecl LegoRR::AITask_LiveObject_CompleteTask(LegoObject* liveObj, AITask_Type taskType, LegoObject* liveObj2, bool32 removeTask)
{
	typedef void (__cdecl* PostEventRawFn)(Message_Type, LegoObject*, void*, const Point2I*);

	if ((aiGlobs.flags & AITASK_GLOB_FLAG_REMOVING) == AITASK_GLOB_FLAG_NONE) {
		AITask* prev = nullptr;
		AITask* aiTask;

		if (taskType == AITask_Type_Collect) {
			LegoObject* building = LegoObject_FindResourceProcessingBuilding(liveObj, nullptr,
				liveObj2->type, liveObj2->objLevel);
			if (building != nullptr) {
				((PostEventRawFn)Message_PostEvent)(Message_CollectCrystalComplete, liveObj, building, nullptr);
			}
		}

		for (aiTask = liveObj->aiTask; aiTask != nullptr; aiTask = aiTask->next) {
			if (taskType == aiTask->taskType) {
				LegoObject* resourceTarget = nullptr;
				bool32 shouldPlaceResource = false;
				uint32 handle;

				if (removeTask) {
					if (prev != nullptr) {
						prev->next = aiTask->next;
					}
					else {
						liveObj->aiTask = aiTask->next;
					}
				}

				if (aiTask->taskType == AITask_Type_Request) {
					handle = aiTask->constructHandle;
					shouldPlaceResource = true;
					resourceTarget = liveObj2;
					if (!Construction_Zone_NeedsMoreOfResource(handle, liveObj2->type, liveObj2->id)) {
						AITask_Construction_CancelRequests(handle, true, liveObj2->type, liveObj2->id);
						shouldPlaceResource = false;
					}
				}
				else {
					if (aiTask->taskType == AITask_Type_Clear) {
						if (liveObj->type == LegoObject_Vehicle) {
							uint32 rubble = (legoGlobs.currLevel->blocks[
								aiTask->blockPos.y * legoGlobs.currLevel->width + aiTask->blockPos.x].flags1 & BLOCK1_RUBBLE_FULL);
							for (; rubble > 0; rubble--) {
								Level_Block_ClearRubbleLayer(&aiTask->blockPos);
								((PostEventRawFn)Message_PostEvent)(aiTask->completeAction, nullptr, nullptr, &aiTask->blockPos);
							}
						}
						Level_Block_ClearRubbleLayer(&aiTask->blockPos);
						((PostEventRawFn)Message_PostEvent)(aiTask->completeAction, nullptr, nullptr, &aiTask->blockPos);
						Level_Block_SetBusyFloor(&aiTask->blockPos, false);
						Level_Block_SetDozerClearing(&aiTask->blockPos, false);
					}
					else if (taskType == AITask_Type_Train) {
						LegoObject_TrainMiniFigureInstant(liveObj, (LegoObject_AbilityFlags)aiTask->trainFlags);
						Text_DisplayMessage(Text_ManTrained, true, false);
					}
					handle = (uint32)taskType;
				}

				if (removeTask) {
					AITask_Remove(aiTask, false);
				}
				if (shouldPlaceResource) {
					Construction_Zone_PlaceResource(handle, resourceTarget);
				}
				break;
			}
			prev = aiTask;
		}

		if (taskType == AITask_Type_Collect) {
			AITask_RemoveCollectReferences(liveObj2);
		}
	}
}

// <LegoRR.exe @00403ef0>
/// Cancel every Collect task aimed at this object.
bool32 __cdecl LegoRR::AITask_RemoveCollectReferences(LegoObject* targetObj)
{
	return AITask_RunThroughLists(AITask_Callback_RemoveCollectReference, targetObj);
}
// <LegoRR.exe @00403f10>
bool32 __cdecl LegoRR::AITask_Callback_RemoveCollectReference(AITask* aiTask, void* targetObj)
{
	if (aiTask->taskType == AITask_Type_Collect && aiTask->targetObject == targetObj) {
		aiTask->flags |= AITASK_FLAG_REMOVING;
	}
	return false;
}
// <LegoRR.exe @00403f30>
/// Make this object wait for its current animation. Idempotent: only adds the
/// task when the head of the chain isn't already an AnimationWait.
void __cdecl LegoRR::AITask_DoAnimationWait(LegoObject* liveObj)
{
	if (liveObj->aiTask == nullptr || liveObj->aiTask->taskType != AITask_Type_AnimationWait) {
		AITask* newAITask = AITask_Create(AITask_Type_AnimationWait);
		newAITask->next = liveObj->aiTask;
		liveObj->aiTask = newAITask;
	}
}
// <LegoRR.exe @00403f60>
/// If the current task is an AnimationWait, treat it as finished and advance.
void __cdecl LegoRR::AITask_LiveObject_FinishAnimationWait(LegoObject* liveObj)
{
	if (liveObj->aiTask != nullptr && liveObj->aiTask->taskType == AITask_Type_AnimationWait) {
		AITask_LiveObject_AdvanceTask(liveObj);
	}
}
// <LegoRR.exe @00403f80>
/// Sort order for the task queue (highest priority first):
///   1. player-commanded tasks (IMMEDIATESELECTION) before everything else, and
///      among those the *oldest* first (FIFO for player orders);
///   2. otherwise by priorityValue, highest first.
/// The 0..99 clamp is applied to the tasks themselves (vanilla side effect).
sint32 __cdecl LegoRR::AITask_QSortCompare(const void* task_a, const void* task_b)
{
	AITask* a = *(AITask**)task_a;
	AITask* b = *(AITask**)task_b;

	AITaskFlags aImm = a->flags & AITASK_FLAG_IMMEDIATESELECTION;
	if (aImm != AITASK_FLAG_NONE && (b->flags & AITASK_FLAG_IMMEDIATESELECTION) == AITASK_FLAG_NONE) {
		return -1;
	}
	AITaskFlags bImm = b->flags & AITASK_FLAG_IMMEDIATESELECTION;
	if (bImm != AITASK_FLAG_NONE) {
    if (aImm == AITASK_FLAG_NONE) {
		return 1;
	}
  }
  else {
    if (aImm == AITASK_FLAG_NONE) goto skip;
  }
	if (bImm != AITASK_FLAG_NONE) {
		if (a->creationTime > b->creationTime) return -1;
		if (a->creationTime < b->creationTime) return 1;
	}
skip:
	if (a->priorityValue < 0) a->priorityValue = 0;
	if (b->priorityValue < 0) b->priorityValue = 0;
	if (a->priorityValue > 99) a->priorityValue = 99;
	if (b->priorityValue > 99) b->priorityValue = 99;

	if (a->priorityValue > b->priorityValue) return -1;
	return (b->priorityValue > a->priorityValue) ? 1 : 0;
}
// <LegoRR.exe @00404030>
/// The main task initialiser: prepend to the global pending list (work any unit
/// can be assigned), give it the standard 1500-second lifetime, and mark it
/// REALLOCATE so it can be handed to another unit later.
LegoRR::AITask* __cdecl LegoRR::AITask_InitTask_1(AITask* aiTask, AI_Priority priorityType)
{
	aiTask->next = aiGlobs.pendingTaskList;
	aiGlobs.pendingTaskList = aiTask;

	aiTask->time = 1500.0f;
	aiTask->flags = (aiTask->flags & ~AITASK_FLAG_PERFORMING) | AITASK_FLAG_REALLOCATE;
	aiTask->priorityValue = aiGlobs.priorityValues[priorityType];
	aiTask->priorityType = priorityType;
	return aiTask;
}
// <LegoRR.exe @00404070>
/// Creature variant: prepend to the creature list instead, and do NOT set
/// REALLOCATE (a creature's own plans stay with that creature).
void __cdecl LegoRR::AITask_Init_2_NoPriority(AITask* aiTask)
{
	aiTask->next = aiGlobs.creatureTaskList;
	aiGlobs.creatureTaskList = aiTask;

	aiTask->time = 1500.0f;
	aiTask->flags &= ~(AITASK_FLAG_REALLOCATE | AITASK_FLAG_PERFORMING);
}
// <LegoRR.exe @004040a0>
/// A unit holding dynamite is disturbed (picked up / reassigned): abandon the
/// current Goto and the dynamite delivery, then re-plan.
void __cdecl LegoRR::AITask_LiveObject_AbandonDynamite(LegoObject* liveObj)
{
	if ((aiGlobs.flags & (AITASK_GLOB_FLAG_UPDATINGOBJECT | AITASK_GLOB_FLAG_REMOVING)) != AITASK_GLOB_FLAG_NONE) {
		return;
	}

	AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Goto, nullptr);

	if ((liveObj->flags1 & LIVEOBJ1_CARRYING) != LIVEOBJ1_NONE &&
		liveObj->carriedObjects[0]->type == LegoObject_Dynamite)
	{
		AITask_LiveObject_CancelDelivery(liveObj, AITask_Type_Dynamite, liveObj->carriedObjects[0]);
	}

	AITask_ReevaluateObjectTasks(liveObj);
	AITask_RemoveAssignedToObjectReferences(liveObj);
}
// <LegoRR.exe @00404100>
/// Re-plan an object's task chain: VOLATILE tasks are dropped, REALLOCATE tasks
/// go back to the global pending list, CREATUREREALLOCATE ones to the creature
/// list, and the rest stay on the object.
/// NOTE (vanilla quirk): the kept tasks are relinked as a *two*-element chain —
/// foundTask->next is overwritten on every pass, so with three or more kept
/// tasks the middle ones are orphaned (still allocated, no longer reachable).
void __cdecl LegoRR::AITask_ReevaluateObjectTasks(LegoObject* liveObj)
{
	AITask* objTaskNext;
	AITask* objTask;
	AITask* foundTask = nullptr;
	objTaskNext = liveObj->aiTask;

	while (objTask = objTaskNext, objTask != nullptr) {
		AITaskFlags aflags = objTask->flags;
		objTaskNext = objTask->next;

		if ((aflags & AITASK_FLAG_VOLATILE) == AITASK_FLAG_NONE) {
			if ((aflags & AITASK_FLAG_REALLOCATE) == AITASK_FLAG_NONE ||
				(aflags & AITASK_FLAG_REMOVING) != AITASK_FLAG_NONE)
			{
				if ((aflags & AITASK_FLAG_CREATUREREALLOCATE) == AITASK_FLAG_NONE ||
					(aflags & AITASK_FLAG_REMOVING) != AITASK_FLAG_NONE)
				{
					if (foundTask != nullptr) {
						foundTask->next = objTask;
					} else {
						foundTask = objTask;
					}
					objTask->next = nullptr;
				}
				else {
					objTask->next = aiGlobs.creatureTaskList;
					aiGlobs.creatureTaskList = objTask;
				}
			}
			else {
				objTask->next = aiGlobs.pendingTaskList;
				aiGlobs.pendingTaskList = objTask;
			}
		}
		else {
			AITask_Remove(objTask, false);
		}
	}
	liveObj->aiTask = foundTask;
}
// <LegoRR.exe @00404190>
/// Last task in this object's private chain (nullptr when it has none).
LegoRR::AITask* __cdecl LegoRR::AITask_GetObjectTaskListTail(LegoObject* liveObj)
{
	AITask* task = liveObj->aiTask;
	if (task != nullptr) {
		while (task->next != nullptr) {
			task = task->next;
		}
	}
	return task;
}
// <LegoRR.exe @004041b0>
/// Is this object (still) doing this kind of task? Walks its whole chain.
bool32 __cdecl LegoRR::AITask_LiveObject_IsCurrentTaskType(LegoObject* liveObj, AITask_Type taskType)
{
	for (AITask* aiTask = liveObj->aiTask; aiTask != nullptr; aiTask = aiTask->next) {
		if (taskType == aiTask->taskType) {
			return true;
		}
	}
	return false;
}
// <LegoRR.exe @004041e0>
/// Finish this object's current task and advance to the next one. A REALLOCATE
/// task goes back to the global pending list (another unit can take it over),
/// CREATUREREALLOCATE goes back to the creature list, anything else is freed.
LegoRR::AITask* __cdecl LegoRR::AITask_LiveObject_AdvanceTask(LegoObject* liveObj)
{
	AITask* aiTask = liveObj->aiTask;
	if (aiTask != nullptr) {
		liveObj->aiTask = aiTask->next;

		if ((aiTask->flags & AITASK_FLAG_REALLOCATE) != AITASK_FLAG_NONE &&
			(aiTask->flags & AITASK_FLAG_REMOVING) == AITASK_FLAG_NONE)
		{
			// Prepend to linked list.
			aiTask->next = aiGlobs.pendingTaskList;
			aiGlobs.pendingTaskList = aiTask;
			return liveObj->aiTask;
		}
		if ((aiTask->flags & AITASK_FLAG_CREATUREREALLOCATE) != AITASK_FLAG_NONE &&
			(aiTask->flags & AITASK_FLAG_REMOVING) == AITASK_FLAG_NONE)
		{
			// Prepend to linked list.
			aiTask->next = aiGlobs.creatureTaskList;
			aiGlobs.creatureTaskList = aiTask;
			return liveObj->aiTask;
		}
		AITask_Remove(aiTask, false);
	}
	return liveObj->aiTask;
}
// <LegoRR.exe @00404250>
/// RunThroughLists callback: tick both countdown timers. `time` is the task's
/// overall lifetime (skipped when NOTIMELIMIT); `timeIn` always runs.
bool32 __cdecl LegoRR::AITask_Callback_UpdateTask(AITask* aiTask, void* pElapsedGame)
{
	real32* pElapsed = (real32*)pElapsedGame;
	if ((aiTask->flags & AITASK_FLAG_NOTIMELIMIT) == AITASK_FLAG_NONE) {
		aiTask->time = aiTask->time - *pElapsed;
	}
	aiTask->timeIn = aiTask->timeIn - *pElapsed;
	return false;
}
// <LegoRR.exe: address not established>
/// Per-live-object AI update — the heart of the tick, run for every object by
/// `LegoObject_RunThroughListsSkipUpgradeParts` from `AITask_UpdateAll`.
///
/// DEcompiler note: this function's decompilation types several task pointers as
/// `LegoObject*` because the 1999 compiler reuses one stack slot for both an
/// `AITask*` and a `LegoObject*`. The structs share field offsets, so the
/// accesses map one-to-one; the mapping used below (verified arithmetically:
/// `BezierCurve` starts at 0x30, `points[5].x` = 0x30+4+40 = 0x5c = AITask::flags):
///
///   decompiler shows        actually                 offset
///   aiTask->type            taskType                 0x00
///   aiTask->customName      blockPos                 0x08
///   aiTask->vehicle         blockPos.y               0x0c
///   aiTask->miniFigure      targetObject             0x10
///   aiTask->rockMonster     time                     0x14
///   aiTask->building        timeIn                   0x18
///   aiTask->other           priorityValue            0x1c
///   aiTask->upgradePart     objType                  0x20
///   aiTask->routeBlocks     objID                    0x24
///   aiTask->routeBlocksTotal    objLevel             0x28
///   aiTask->routeBlocksCurrent  constructHandle      0x2c
///   routeCurve.points[0].x  toolType                 0x34
///   routeCurve.points[1].x  trainFlags               0x3c
///   routeCurve.points[1].y  unitList                 0x40
///   routeCurve.points[2].x  unitListCount            0x44
///   routeCurve.points[5].x  flags                    0x5c
///   routeCurve.points[5].y  next                     0x60
///
/// Structure:
///  1. Bail out early for objects that cannot act: no AI marker flag, zero/negative
///     health, "FP" objects, driven mini-figures, carrying-another-object, frozen
///     or pushed, or running away.
///  2. Objects with NO task: bump their idle timer, then try to pick a task off
///     the global pending list (checking task flags, unit binding and carrying
///     constraints via the scorer). If one matches, hand it over and run the
///     task's first step. Once the idle timer expires, the object is added to the
///     free-unit / free-creature pools that the assignment passes draw from, and
///     mini-figures may show a "waiting" bubble.
///  3. Objects WITH a task: clear the idle timer. REMOVING tasks are advanced and
///     their route ended. Follow/FollowAttack have bespoke distance handling
///     (FollowAttack fires the pusher beam within range). Everything else, while
///     not PERFORMING and not player-selected, runs the per-task-type "try"
///     action; on success the task is marked PERFORMING, on failure the object is
///     routed to the task's block/object for next tick.
///  4. If the unit had to route (or the task failed), a Dig-connection task gets a
///     `timeIn` nudge, a REALLOCATE task that has run out of time is refreshed to
///     1500, and the object advances to its next task.
/// Stock 0x00404280, rebuilt from the original instructions (the disc exe's AITask_UpdateAll passes
/// it as the per-object callback). An idle unit scans the pending list only while its idle timer is
/// at most 250; the scorer's block output is a raw int pair; a carry-task pass routes vehicles that
/// carry the task's object; the Goto route end is inset 6 units inside the block.
// Stock compares the Goto block through an inlined pointer helper: the inlined parameter keeps
// &aiTask->blockPos in a register, and the helper's && result is what lays the route path first.
static inline bool32 AITask_UnitSelectable(LegoRR::AITask* aiTask, LegoRR::LegoObject* unit)
{
	using namespace LegoRR;
	if (!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && Message_IsUnitSelected(unit, nullptr)) return false;
	if ((aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && !Message_FindIndexOfObject(aiTask->unitList, aiTask->unitListCount, unit, nullptr)) return false;
	return true;
}
static inline bool32 AITask_BlockPosEqual(const Point2I* a, const Point2I* b)
{
	return a->x == b->x && a->y == b->y;
}

bool32 __cdecl LegoRR::AITask_Callback_UpdateObject(LegoObject* liveObj, void* pElapsedGame)
{
	// Local scoping is part of the stock match: VC5 orders frame slots by use count and scope, so
	// these three are function-scope (taskBlock also stops the scorer copy being rescheduled) and the
	// per-case block locals stay where they are.
	AITask* aiTask;
	bool32 routeNeeded;
	Point2I blockPos, taskBlock, curBlock;

	aiGlobs.flags |= AITASK_GLOB_FLAG_UPDATINGOBJECT;

	if (!(liveObj->flags3 & LIVEOBJ3_AITASK_UNK_400000) || liveObj->health <= 0.0f || Lego_IsFPObject(liveObj) ||
		(liveObj->driveObject != nullptr && liveObj->type == LegoObject_MiniFigure) ||
		liveObj->carryingThisObject != nullptr ||
		(liveObj->flags2 & (LIVEOBJ2_FROZEN | LIVEOBJ2_PUSHED)) || (liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY))
	{
		goto end;
	}

	aiTask = liveObj->aiTask;
	routeNeeded = false;
	if (aiTask != nullptr) {
		liveObj->aiTimer_338 = 0.0f;
		AITaskFlags aflags;
		aflags = aiTask->flags;
		if (aflags & AITASK_FLAG_REMOVING) {
			AITask_LiveObject_AdvanceTask(liveObj);
			LegoObject_Route_End(liveObj, false);
			goto end;
		}

		if (aiTask->taskType != AITask_Type_Wait || aiTask->time > 0.0f) {
			AITask_Type taskType;
			taskType = aiTask->taskType;
			if (taskType == AITask_Type_Follow) {
				if (aiTask->time <= 0.0f) {
					Point2I unitBlock, targetBlock;
					LegoObject_GetBlockPos(liveObj, &unitBlock.x, &unitBlock.y);
					LegoObject_GetBlockPos(aiTask->targetObject, &targetBlock.x, &targetBlock.y);
					if (unitBlock.x != targetBlock.x || unitBlock.y != targetBlock.y)
						AITask_LiveObject_RouteToBlock(liveObj, &targetBlock, nullptr);
					aiTask->time = 50.0f;
				}
			}
			else if (taskType == AITask_Type_FollowAttack) {
				if (aiTask->time <= 0.0f) {
					LegoObject* target = aiTask->targetObject;
					if (target->health > target->stats->PainThreshold) {
						Point2F position;
						Point2F* targetPosition = (Point2F*)&taskBlock; // stock reuses the scan's block local here
						LegoObject_GetPosition(liveObj, &position.x, &position.y);
						LegoObject_GetPosition(aiTask->targetObject, &targetPosition->x, &targetPosition->y);
						if (Gods98::Maths_Vector2DDistance(&position, (Point2F*)&taskBlock) > 130.0f) {
							Point2I targetBlock;
							LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
							LegoObject_GetBlockPos(aiTask->targetObject, &targetBlock.x, &targetBlock.y);
							if (blockPos.x != targetBlock.x || blockPos.y != targetBlock.y)
								AITask_LiveObject_RouteToBlock(liveObj, &targetBlock, nullptr);
							aiTask->time = 50.0f;
						}
						else if (LegoObject_FireBeamWeaponAtObject(liveObj, aiTask->targetObject, Weapon_KnownType_Pusher)) {
							aiTask->time = 50.0f;
						}
						else {
							aiTask->time = 25.0f;
						}
					}
					else {
						aiTask->flags = aflags | AITASK_FLAG_REMOVING;
					}
				}
			}
			else if (!(aflags & AITASK_FLAG_PERFORMING) && !(liveObj->flags3 & LIVEOBJ3_SELECTED)) {
				bool32 actionOk = true;
				switch (taskType) {
				case AITask_Type_Collect:
					actionOk = LegoObject_TryCollectObject(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_Deposit:
					actionOk = LegoObject_TryDepositCarried(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_Request:
					actionOk = LegoObject_TryRequestOrDumpCarried(liveObj, &aiTask->blockPos, &aiTask->blockOffset, true, aflags & AITASK_FLAG_FACEOUT);
					break;
				case AITask_Type_Dump:
					actionOk = LegoObject_TryRequestOrDumpCarried(liveObj, &aiTask->blockPos, &aiTask->blockOffset, true, aflags & AITASK_FLAG_FACEOUT);
					break;
				case AITask_Type_Dynamite:
					actionOk = LegoObject_TryDynamite(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_Repair:
					actionOk = LegoObject_TryRepairDrainObject(liveObj, aiTask->targetObject, true, aflags & AITASK_FLAG_UPGRADEBUILDING);
					break;
				case AITask_Type_Gather:
					actionOk = LegoObject_PTL_GatherRock(liveObj);
					break;
				case AITask_Type_ElecFence:
					actionOk = LegoObject_TryElecFence(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_Reinforce:
					actionOk = LegoObject_TryReinforceBlock(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_Clear:
					actionOk = LegoObject_TryClear(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_Eat:
					actionOk = LegoObject_TryGoEat(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_GotoEat:
					actionOk = LegoObject_TryGoEat(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_FindDriver:
					actionOk = LegoObject_TryFindDriver(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_BirdScarer:
					actionOk = LegoObject_PlaceCarriedBirdScarerAt(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_Upgrade:
					actionOk = LegoObject_TryUpgrade(liveObj, aiTask->targetObject, aiTask->objLevel);
					break;
				case AITask_Type_BuildPath:
					actionOk = LegoObject_TryBuildPath(liveObj);
					break;
				case AITask_Type_Train:
					actionOk = LegoObject_TryTrain(liveObj, aiTask->targetObject, false);
					break;
				case AITask_Type_Depart:
					actionOk = LegoObject_TryDepart(liveObj);
					break;
				case AITask_Type_Recharge:
					actionOk = LegoObject_TryRechargeCarried(liveObj);
					break;
				case AITask_Type_AttackPath:
					actionOk = LegoObject_TryAttackPath(liveObj, &aiTask->blockPos);
					break;
				case AITask_Type_AttackObject:
					actionOk = LegoObject_TryAttackObject(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_FindLoad:
					actionOk = LegoObject_TryFindLoad(liveObj, aiTask->targetObject);
					break;
				case AITask_Type_Dock:
					actionOk = LegoObject_TryDock(liveObj);
					break;
				case AITask_Type_AttackRockMonster: {
					sint32 __cdecl NERPFunc__GetTutorialFlags(sint32* stack); // NERPsFunctions.h; stock calls it here
					LegoObject* target = aiTask->targetObject;
					if (target != nullptr && target->freezeObject != nullptr) {
						if (target->flags2 & LIVEOBJ2_FROZEN) {
							actionOk = false;
							break;
						}
						if (NERPFunc__GetTutorialFlags(nullptr) && aiTask->targetObject->health < aiTask->targetObject->stats->PainThreshold) {
							actionOk = false;
							break;
						}
					}
					actionOk = LegoObject_TryAttackRockMonster(liveObj, aiTask->targetObject);
					break;
				}
				case AITask_Type_GetTool:
					actionOk = LegoObject_DoGetTool(liveObj, aiTask->toolType);
					Bubble_ResetObjectBubbleImage(liveObj);
					break;
				case AITask_Type_Dig:
					if (((aflags & AITASK_FLAG_DIGCONNECTION) && (StatsObject_GetStatsFlags1(liveObj) & STATS1_SINGLEWIDTHDIG)) ||
						!(aiTask->flags & AITASK_FLAG_DIGCONNECTION))
					{
						actionOk = LegoObject_RouteToDig(liveObj, aiTask->blockPos.x, aiTask->blockPos.y,
							aiTask->flags & AITASK_FLAG_DIGCONNECTION);
					}
					break;
				case AITask_Type_Goto: {
					Point2I unitBlock;
					LegoObject_GetBlockPos(liveObj, &unitBlock.x, &unitBlock.y);
					if (!AITask_BlockPosEqual(&unitBlock, &aiTask->blockPos)) {
						Vector3F vertPoses[4];
						Point2F routeEnd;
						Map3D_GetBlockVertexPositions(noinline(Lego_GetMap)(), aiTask->blockPos.x, aiTask->blockPos.y, vertPoses);
						routeEnd.x = Gods98::Maths_RandRange(vertPoses[0].x - -6.0f, vertPoses[2].x - 6.0f);
						routeEnd.y = Gods98::Maths_RandRange(vertPoses[2].y - -6.0f, vertPoses[0].y - 6.0f);
						actionOk = AITask_LiveObject_RouteToBlock(liveObj, &aiTask->blockPos,
							(StatsObject_GetStatsFlags1(liveObj) & STATS1_ROUTEAVOIDANCE) ? &routeEnd.x : nullptr);
					}
					else {
						actionOk = true;
						AITask_LiveObject_AdvanceTask(liveObj);
					}
					break;
				}
				}
				if (actionOk)
					aiTask->flags |= AITASK_FLAG_PERFORMING;
				else
					routeNeeded = true;
			}
		}
		else {
			AITask_LiveObject_AdvanceTask(liveObj);
		}
	}
	else {
		blockPos.x = 0;
		blockPos.y = 0;
		liveObj->aiTimer_338 += *(real32*)pElapsedGame;
		LegoObject_GetBlockPos(liveObj, &curBlock.x, &curBlock.y);
		if (liveObj->aiTimer_338 == *(real32*)pElapsedGame || (liveObj->flags4 & (LIVEOBJ4_ENTRANCEOCCUPIED | LIVEOBJ4_DOCKOCCUPIED)) ||
			!LegoObject_FindNearestValidBlock(liveObj, &curBlock, &blockPos, false))
		{
			if (liveObj->aiTimer_338 > 250.0f) {
				if (liveObj->type == LegoObject_MiniFigure && !Lego_IsFPObject(liveObj))
					LegoObject_TryWaiting(liveObj);
				liveObj->aiTimer_338 = 0.0f;
			}
			else {
				AITask* prevTask = nullptr;
				aiTask = aiGlobs.pendingTaskList;
				if (aiTask == nullptr) {
				assignTask:
					if (aiTask != nullptr) {
						AITask_GiveTaskToObject(aiTask, prevTask, liveObj);
						goto end;
					}
				}
				else {
					do {
						if (!(aiTask->flags & AITASK_FLAG_DISABLED) &&
							((aiTask->flags & AITASK_FLAG_ACCEPTCARRYING) ||
								(!LegoObject_IsVehicleDoneLoading(liveObj) && !(aiTask->flags & AITASK_FLAG_CARRYTASK))) &&
							((aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) || !Message_IsUnitSelected(liveObj, nullptr)) &&
							(!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) ||
								Message_FindIndexOfObject(aiTask->unitList, aiTask->unitListCount, liveObj, nullptr)))
						{
							// The scorer writes ints for some task types and floats for others; stock
							// compares the raw ints, so the float-written types never match here.
							undefined4 immediate;
							taskBlock.x = aiTask->blockPos.x;
							taskBlock.y = aiTask->blockPos.y;
							if (AITask_CanUnitTakeTask(aiTask, liveObj, nullptr, (real32*)&taskBlock, &immediate, true, true) && !immediate) {
								if (aiTask->flags & AITASK_FLAG_ACCEPTCARRYING)
									goto assignTask;
								Point2I unitBlock;
								LegoObject_GetBlockPos(liveObj, &unitBlock.x, &unitBlock.y);
								AITask_Type type = aiTask->taskType;
								if (type == AITask_Type_Repair || type == AITask_Type_Reinforce || type == AITask_Type_Train ||
									type == AITask_Type_Upgrade || (type == AITask_Type_Dig && !(aiTask->flags & AITASK_FLAG_DIGCONNECTION)))
								{
									if ((taskBlock.x == unitBlock.x && std::abs(taskBlock.y - unitBlock.y) == 1) ||
										(taskBlock.y == unitBlock.y && std::abs(taskBlock.x - unitBlock.x) == 1))
									{
										goto assignTask;
									}
								}
								else if (taskBlock.x == unitBlock.x && taskBlock.y == unitBlock.y) {
									goto assignTask;
								}
							}
						}

						// Carry tasks: a vehicle already carrying the task's object.
						if ((aiTask->flags & AITASK_FLAG_CARRYTASK) && LegoObject_IsVehicleDoneLoading(liveObj) &&
							!(liveObj->flags3 & LIVEOBJ3_SELECTED) && liveObj->type != LegoObject_RockMonster)
						{
							LegoObject* carried = liveObj->carriedObjects[0];
							if (carried->flags3 & LIVEOBJ3_POWEROFF) {
								if (aiTask->taskType == AITask_Type_Recharge)
									goto assignTask;
							}
							else {
								if (aiTask->objType == LegoObject_None ||
									(carried->objLevel == aiTask->objLevel && (aiTask->objID == (LegoObject_ID)-1 || carried->id == aiTask->objID) &&
										carried->type == aiTask->objType))
								{
									AITask_Type type = aiTask->taskType;
									bool32 routeOk = false;
									bool32 failed = false;
									if (type == AITask_Type_Request || type == AITask_Type_Dynamite || type == AITask_Type_ElecFence ||
										type == AITask_Type_BirdScarer)
									{
										routeOk = true;
									}
									else if (type == AITask_Type_Deposit) {
										if (aiTask->targetObject == nullptr) {
											routeOk = true;
										}
										else if (LegoObject_IsActive(aiTask->targetObject, false)) {
											if (LegoObject_TryDepositCarried(liveObj, aiTask->targetObject))
												goto assignTask;
											failed = true;
										}
									}
									if (routeOk) {
										Point2I destBlock;
										if (aiTask->taskType == AITask_Type_Dynamite) {
											if (!LiveObject_FindAdjacentCrossableBlock(liveObj, &aiTask->blockPos, &destBlock, true))
												failed = true;
										}
										else {
											destBlock.x = aiTask->blockPos.x;
											destBlock.y = aiTask->blockPos.y;
										}
										if (!failed) {
											Point2I unitBlock;
											sint32* bxList;
											sint32* byList;
											uint32 count;
											LegoObject_GetBlockPos(liveObj, &unitBlock.x, &unitBlock.y);
											if (LegoObject_Route_BuildListToTarget(liveObj, unitBlock.x, unitBlock.y, destBlock.x, destBlock.y,
												&bxList, &byList, &count))
											{
												Gods98::Mem_Free(bxList);
												Gods98::Mem_Free(byList);
												goto assignTask;
											}
											failed = true;
										}
									}
									if (failed)
										aiTask->timeIn = 75.0f;
								}
							}
						}

						if ((aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) &&
							Message_FindIndexOfObject(aiTask->unitList, aiTask->unitListCount, liveObj, nullptr))
						{
							aiTask = nullptr;
							goto assignTask;
						}
						prevTask = aiTask;
						aiTask = aiTask->next;
					} while (aiTask != nullptr);
				}

				if (!LegoObject_IsVehicleDoneLoading(liveObj)) {
					if (aiGlobs.freeUnitCount < 50) {
						aiGlobs.freeUnitList[aiGlobs.freeUnitCount] = liveObj;
						aiGlobs.freeUnitCount++;
					}
					if (aiGlobs.freeCreatureCount < 50 && liveObj->type == LegoObject_RockMonster && !(liveObj->flags3 & LIVEOBJ3_POWEROFF)) {
						aiGlobs.freeCreatureList[aiGlobs.freeCreatureCount] = liveObj;
						aiGlobs.freeCreatureCount++;
					}
				}
			}
		}
		else if (blockPos.x != 0 && blockPos.y != 0) {
			AITask* gotoTask = AITask_Create(AITask_Type_Goto);
			liveObj->aiTask = gotoTask;
			gotoTask->blockPos.x = blockPos.x;
			gotoTask->blockPos.y = blockPos.y;
		}
		goto end;
	}

afterExecution:
	if (routeNeeded) {
		if (aiTask->taskType == AITask_Type_Dig && (aiTask->flags & AITASK_FLAG_DIGCONNECTION))
			aiTask->timeIn = 100.0f;
		if ((aiTask->flags & AITASK_FLAG_REALLOCATE) && aiTask->time < 0.0f)
			aiTask->time = 1500.0f;
		AITask_LiveObject_AdvanceTask(liveObj);
	}

end:
	aiGlobs.flags &= ~AITASK_GLOB_FLAG_UPDATINGOBJECT;
	return false;
}
// <LegoRR.exe @00404e00>
/// Route this object to a block (used when a task targets a position). Falls
/// back to a one-block "route" when it is already there.
bool32 __cdecl LegoRR::AITask_LiveObject_RouteToBlock(LegoObject* liveObj, const Point2I* blockPos2, real32* opt_targetPos)
{
	Point2I blockPos;
	sint32* routeX;
	sint32* routeY;
	uint32 count;

	LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);
	if (blockPos.x == blockPos2->x && blockPos.y == blockPos2->y) {
		count = 1;
		routeX = &blockPos.x;
		routeY = &blockPos.y;
	}
	else {
		if (!LegoObject_Route_BuildListToTarget(liveObj, blockPos.x, blockPos.y,
			blockPos2->x, blockPos2->y, &routeX, &routeY, &count))
		{
			return false;
		}
	}

	LegoObject_Route_Begin(liveObj, count, routeX, routeY, (Point2F*)opt_targetPos);

	if (routeX != &blockPos.x) {
		Gods98::Mem_Free(routeX);
		Gods98::Mem_Free(routeY);
	}
	return true;
}
// <LegoRR.exe @00404ed0>
/// Is there anything this object still wants? A powered-off crystal wants a
/// recharge seam; anything else defers to the outstanding-request search.
bool32 __cdecl LegoRR::AITask_LiveObject_IsWanted(LegoObject* liveObj)
{
	if (liveObj->type == LegoObject_PowerCrystal &&
		(liveObj->flags3 & LIVEOBJ3_POWEROFF) != LIVEOBJ3_NONE)
	{
		return LegoObject_FindNearestRechargeSeam(liveObj, nullptr);
	}
	return AITask_IsObjectWanted(liveObj->type, liveObj->id, (sint32)liveObj->objLevel);
}
// <LegoRR.exe @00404f10>
/// Is there a pending task that wants this object type/id/level?
bool32 __cdecl LegoRR::AITask_IsObjectWanted(LegoObject_Type objType, LegoObject_ID objID, sint32 objLevel)
{
	sint32 search[3] = { (sint32)objType, (sint32)objID, objLevel };
	return AITask_RunThroughLists((int (__cdecl *)(LegoRR::AITask *, void *))AITask_Callback_TaskWantsObject, search);
}
// <LegoRR.exe @00404f50>
/// RunThroughLists callback for the outstanding-request search: does this task
/// still want that object (and is its target still alive)?
bool32 __cdecl LegoRR::AITask_Callback_TaskWantsObject(AITask* aiTask, sint32* searchKey)
{
	const AITask_Type taskType = aiTask->taskType;

	if ((taskType == AITask_Type_Deposit || taskType == AITask_Type_Request ||
		 taskType == AITask_Type_Dynamite || taskType == AITask_Type_ElecFence) &&
		(taskType == AITask_Type_Deposit || aiTask->targetObject == nullptr ||
		 LegoObject_IsActive(aiTask->targetObject, false)) &&
		(aiTask->objType == LegoObject_None ||
		 (searchKey[0] == (sint32)aiTask->objType &&
		  (aiTask->objID == (LegoObject_ID)-1 || searchKey[1] == (sint32)aiTask->objID) &&
		  searchKey[2] == (sint32)aiTask->objLevel)))
	{
		return true;
	}
	return false;
}
// <LegoRR.exe @00404fc0>
/// "Can this unit take this task?" — the shared eligibility gate used by BOTH
/// assignment passes (`FUN_00405b40` for mini-figures, `FUN_00405880` for
/// creatures) and by the tool/training fallbacks.
///
/// Parameters (names from the 1999 code's usage, not its signature):
///   out_worldPos    - optional; filled with the world position to travel to
///   out_blockPos    - optional; filled with the target block position
///   out_immediate   - optional; set to 1 when the task should be taken at once
///                     (task types with no preconditions or position info)
///   requireTool     - also require the unit to have the task's tool equipped
///   requireAbility  - also require the unit's abilities to cover the task
///
/// Returns true when the unit is eligible. Every task type is checked against the
/// unit's stats/flags, and the gates that apply to everything are:
///   - the task's retry timer must have run out (`timeIn <= 0`) — except a
///     Collect of live dynamite, which is always urgent;
///   - a drivable unit with no driver, a unit running away, or one carrying the
///     unnamed 0x400 flag is rejected;
///   - during a call-to-arms, a unit already holding a beam only takes
///     AttackRockMonster work.

bool32 __cdecl LegoRR::AITask_CanUnitTakeTask(AITask* aiTask, LegoObject* liveObj, real32* out_worldPos, real32* out_blockPos, uint32* out_immediate, sint32 requireTool, sint32 requireAbility)
{
	bool32 result = true;
	Vector3F pos;
	Vector3F pos2;
	AITask_Type taskType;

	if (out_immediate != nullptr) *out_immediate = 0;

	if ((aiTask->taskType != AITask_Type_Collect || aiTask->targetObject->type != LegoObject_Dynamite) && aiTask->timeIn > 0.0f)
		return false;
	if ((StatsObject_GetStatsFlags1(liveObj) & STATS1_CANBEDRIVEN) && liveObj->driveObject == nullptr)
		return false;
	if (liveObj->flags1 & LIVEOBJ1_RUNNINGAWAY)
		return false;
	if (liveObj->flags4 & (LiveFlags4)0x400)
		return false;
	if ((legoGlobs.flags2 & GAME2_CALLTOARMS) && LegoObject_MiniFigureHasBeamEquipped2(liveObj) &&
		aiTask->taskType != AITask_Type_AttackRockMonster)
		return false;

	taskType = aiTask->taskType;
	if (taskType == AITask_Type_AttackRockMonster) {
		if (!LegoObject_MiniFigureHasBeamEquipped(liveObj) ||
			!Weapon_LegoObject_WithinAwarenessRange(liveObj, aiTask->targetObject) ||
			Weapon_LegoObject_IsWallBetween(liveObj, aiTask->targetObject) ||
			!LegoObject_IsActive(aiTask->targetObject, true) ||
			!(legoGlobs.flags2 & GAME2_CALLTOARMS))
		{
			result = false;
		}
		else {
			if (out_worldPos != nullptr) LegoObject_GetPosition(aiTask->targetObject, out_worldPos, out_worldPos + 1);
			if (out_blockPos != nullptr) LegoObject_GetBlockPos(aiTask->targetObject, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
		}
	}
	else if (taskType == AITask_Type_FindLoad) {
		Gods98::Container* deposit = LegoObject_GetDepositNull(aiTask->targetObject);
		if (deposit == nullptr || !(StatsObject_GetStatsFlags3(liveObj) & STATS3_VEHICLECANBECARRIED))
			return false;
		Gods98::Container_GetPosition(deposit, nullptr, &pos);
		if (out_worldPos != nullptr) {
			out_worldPos[0] = pos.x;
			out_worldPos[1] = pos.y;
		}
		if (out_blockPos != nullptr) {
			Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), pos.x, pos.y, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
		}
	}
	else if (taskType == AITask_Type_Collect) {
		if (!(liveObj->flags3 & LIVEOBJ3_CANPICKUP) ||
			!LegoObject_CanCarryObject(liveObj, aiTask->targetObject, true) ||
			(liveObj->type == LegoObject_Vehicle && StatsObject_GetMaxCarry(liveObj) == 0))
		{
			result = false;
		}
		else {
			LegoObject* targetObj = aiTask->targetObject;
			LegoObject_Type targetType = targetObj->type;
			if (targetType == LegoObject_Dynamite && !(liveObj->abilityFlags & ABILITY_FLAG_DYNAMITE) && requireAbility) {
				result = false;
			}
			else if (liveObj->type == LegoObject_RockMonster && targetType != LegoObject_PowerCrystal) {
				result = false;
			}
			else if (liveObj->type == LegoObject_Vehicle && targetType == LegoObject_Barrier) {
				result = false;
			}
			else if (liveObj->type == LegoObject_Vehicle && targetType == LegoObject_PowerCrystal && (targetObj->flags3 & LIVEOBJ3_POWEROFF)) {
				result = false;
			}
			else {
				if (liveObj->type == LegoObject_Vehicle && (liveObj->flags1 & LIVEOBJ1_CARRYING) &&
					liveObj->carriedObjects[0]->type == LegoObject_ElectricFence)
				{
					return false;
				}
				if (!AITask_LiveObject_IsWanted(targetObj)) {
					result = false;
				}
				else if (!LegoObject_CanVehicleDeliver(liveObj, aiTask->targetObject)) {
					result = false;
				}
				else {
					if (out_worldPos != nullptr) LegoObject_GetPosition(aiTask->targetObject, out_worldPos, out_worldPos + 1);
					if (out_blockPos != nullptr) LegoObject_GetBlockPos(aiTask->targetObject, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
				}
			}
		}
	}
	else if (taskType == AITask_Type_Dig || taskType == AITask_Type_Goto ||
			 taskType == AITask_Type_Reinforce || taskType == AITask_Type_Clear)
	{
		bool32 blockOk = true;
		if (taskType == AITask_Type_Dig) {
			blockOk = LiveObject_CanDrillBlock(liveObj, aiTask->blockPos.x, aiTask->blockPos.y,
														 aiTask->flags & AITASK_FLAG_DIGCONNECTION, true);
		}
		if (requireTool && (taskType = aiTask->taskType) != AITask_Type_Goto && taskType != AITask_Type_Dynamite &&
			!LegoObject_HasToolForTask(liveObj, taskType))
		{
			result = false;
		}
		else if (aiTask->taskType == AITask_Type_Reinforce && liveObj->type != LegoObject_MiniFigure) {
			result = false;
		}
		else if (aiTask->taskType == AITask_Type_Clear && !(StatsObject_GetStatsFlags1(liveObj) & STATS1_CANCLEARRUBBLE)) {
			result = false;
		}
		else if (aiTask->taskType == AITask_Type_Dig &&
				 (!(liveObj->flags3 & LIVEOBJ3_CANDIG) || !blockOk ||
				  ((aiTask->flags & AITASK_FLAG_DIGCONNECTION) && !(StatsObject_GetStatsFlags1(liveObj) & STATS1_SINGLEWIDTHDIG))))
		{
			result = false;
		}
		else {
			if (out_worldPos != nullptr) {
				Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), aiTask->blockPos.x, aiTask->blockPos.y, out_worldPos, out_worldPos + 1);
			}
			if (out_blockPos != nullptr) {
				((sint32*)out_blockPos)[0] = aiTask->blockPos.x;
				((sint32*)out_blockPos)[1] = aiTask->blockPos.y;
			}
		}
	}
	else if (taskType == AITask_Type_Repair) {
		if (requireTool && !LegoObject_HasToolForTask(liveObj, AITask_Type_Repair)) {
			result = false;
		}
		else if (requireAbility && !(liveObj->abilityFlags & ABILITY_FLAG_REPAIR) && !(aiTask->flags & AITASK_FLAG_UPGRADEBUILDING)) {
			result = false;
		}
		else if (liveObj->type == LegoObject_MiniFigure) {
			if (out_worldPos != nullptr) LegoObject_GetPosition(aiTask->targetObject, out_worldPos, out_worldPos + 1);
			if (out_blockPos != nullptr) LegoObject_GetBlockPos(aiTask->targetObject, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
		}
		else {
			result = false;
		}
	}
	else if (taskType == AITask_Type_GotoEat) {
		if (!LegoObject_IsActive(aiTask->targetObject, false)) {
			result = false;
		}
		else if (liveObj->type == LegoObject_MiniFigure && !(liveObj->flags2 & LIVEOBJ2_UNK_800) &&
				 liveObj->energy <= legoGlobs.MinEnergyForEat * (liveObj->health * 0.01f))
		{
			if (liveObj->flags1 & LIVEOBJ1_CARRYING) result = false;
		}
		else {
			result = false;
		}
	}
	else if (taskType == AITask_Type_FindDriver) {
		if (liveObj->type != LegoObject_MiniFigure || liveObj->aiTask != nullptr || liveObj->driveObject != nullptr ||
			(!(aiTask->trainFlags & liveObj->abilityFlags) && requireAbility))
		{
			result = false;
		}
		else if (!(StatsObject_GetStatsFlags1(aiTask->targetObject) & STATS1_CROSSLAND)) {
			LegoObject* routeObj;
			Gods98::Container* entrance;
			if ((aiTask->targetObject->flags4 & LIVEOBJ4_DOCKOCCUPIED) &&
				(routeObj = aiTask->targetObject->routeToObject) != nullptr &&
				routeObj->type == LegoObject_Building &&
				(entrance = Building_GetEntranceNull(routeObj->building)) != nullptr)
			{
				Gods98::Container_GetPosition(entrance, nullptr, &pos2);
				if (out_worldPos != nullptr) {
					out_worldPos[0] = pos2.x;
					out_worldPos[1] = pos2.y;
				}
				if (out_blockPos != nullptr) {
					Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), pos2.x, pos2.y, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
				}
			}
			else {
				if (LegoObject_FindGetInAtLandBlock(aiTask->targetObject, (Point2I*)&pos)) {
					if (out_worldPos != nullptr) {
						Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), ((Point2I*)&pos)->x, ((Point2I*)&pos)->y, out_worldPos, out_worldPos + 1);
					}
					if (out_blockPos != nullptr) {
						((sint32*)out_blockPos)[0] = ((Point2I*)&pos)->x;
						((sint32*)out_blockPos)[1] = ((Point2I*)&pos)->y;
					}
				}
				else {
					result = false;
				}
			}
		}
		else {
			if (out_worldPos != nullptr) LegoObject_GetPosition(aiTask->targetObject, out_worldPos, out_worldPos + 1);
			if (out_blockPos != nullptr) LegoObject_GetBlockPos(aiTask->targetObject, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
		}
	}
	else if (taskType == AITask_Type_Upgrade) {
		if (liveObj->type == LegoObject_Vehicle && liveObj->driveObject != nullptr) {
			Gods98::Container* deposit = LegoObject_GetDepositNull(aiTask->targetObject);
			Gods98::Container_GetPosition(deposit, nullptr, &pos2);
			if (out_worldPos != nullptr) {
				out_worldPos[0] = pos2.x;
				out_worldPos[1] = pos2.y;
			}
			if (out_blockPos != nullptr) {
				Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), pos2.x, pos2.y, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
			}
		}
		else {
			result = false;
		}
	}
	else if (taskType == AITask_Type_Train) {
		if (liveObj->type == LegoObject_MiniFigure &&
			!((liveObj->abilityFlags & ABILITY_FLAG_PILOT) && aiTask->trainFlags == 1) &&
			!((liveObj->abilityFlags & ABILITY_FLAG_SAILOR) && aiTask->trainFlags == 2) &&
			!((liveObj->abilityFlags & ABILITY_FLAG_DRIVER) && aiTask->trainFlags == 4) &&
			!((liveObj->abilityFlags & ABILITY_FLAG_DYNAMITE) && aiTask->trainFlags == 8) &&
			!((liveObj->abilityFlags & ABILITY_FLAG_REPAIR) && aiTask->trainFlags == 0x10) &&
			!((liveObj->abilityFlags & ABILITY_FLAG_SCANNER) && aiTask->trainFlags == 0x20))
		{
			if (liveObj->elapsedTime1 < noinline(Lego_GetTrainTime)()) {
				result = false;
			}
			else {
				if (out_worldPos != nullptr) LegoObject_GetPosition(aiTask->targetObject, out_worldPos, out_worldPos + 1);
				if (out_blockPos != nullptr) LegoObject_GetBlockPos(aiTask->targetObject, (sint32*)out_blockPos, (sint32*)(out_blockPos + 1));
			}
		}
		else {
			result = false;
		}
	}
	else if (taskType == AITask_Type_BuildPath) {
		Point2I* blockPos;
		if (liveObj->type != LegoObject_MiniFigure) {
			result = false;
		}
		else {
			blockPos = &aiTask->blockPos;
			if (!Level_CanBuildPath(blockPos)) {
				result = false;
			}
			else {
				if (out_worldPos != nullptr) {
					Map3D_BlockToWorldPos(noinline(Lego_GetMap)(), blockPos->x, aiTask->blockPos.y, out_worldPos, out_worldPos + 1);
				}
				if (out_blockPos != nullptr) {
					((sint32*)out_blockPos)[0] = blockPos->x;
					((sint32*)out_blockPos)[1] = blockPos->y;
				}
			}
		}
	}
	else if (taskType == AITask_Type_GetTool) {
		LegoObject* building;
		if (liveObj->type == LegoObject_MiniFigure && StatsObject_GetNumOfToolsCanCarry(liveObj) > 0 &&
			!LegoObject_HasToolEquipped(liveObj, aiTask->toolType))
		{
			LegoObject_GetPosition(liveObj, &pos.x, &pos.y);
			building = Level_GetBuildingAtPosition((Point2F*)&pos);
			if (building != nullptr) {
				if (out_worldPos != nullptr) LegoObject_GetPosition(building, out_worldPos, out_worldPos + 1);
			}
			else {
				result = false;
			}
		}
		else {
			result = false;
		}
	}
	else {
		if (out_immediate != nullptr) *out_immediate = 1;
	}
	return result;
}

// <LegoRR.exe @00405950>
/// Creature task assignment pass (runs at the end of `AITask_UpdateAll`).
///
/// For every creature task whose retry timer (`timeIn`) has expired, look for an
/// eligible idle creature in `aiGlobs.freeCreatureList` and hand the task over:
///   - the creature must be healthy enough (`health > pain threshold`) for the
///     job types below; `Depart` is exempt, so a hurt creature can still leave;
///   - Gather        - creature can gather AND the player owns a building;
///   - Repair        - target alive/self-powered and within the creature's
///                     attack radius; a non-drain-power creature re-arms the
///                     task for 30 s;
///   - Collect       - creature passes `LegoObject_CheckCanSteal`, re-arms 10 s;
///   - AttackPath    - creature has the attack-paths stat;
///   - Goto          - creature can gather and isn't already on that block;
///   - AttackObject  - creature can gather, re-arms 10 s;
///   - Depart        - creature can gather, or uses holes.
///
/// Handing over removes the creature from the idle pool (swap-remove with the
/// last entry). A NON-DUPLICATE task is unlinked from the creature list and given
/// to the creature, which ends this pass (the walk's `next` is now null); a
/// DUPLICATE task is cloned for the creature instead, so the pass continues and
/// several creatures can take the same template.
///
/// NOTE: this is the creature half of task assignment; the mini-figure half is
/// `AITask_AssignMiniFigureTasks`.
void __cdecl LegoRR::AITask_AssignCreatureTasks(void)
{
	AITask* prev = nullptr;
	for (AITask* aiTask = aiGlobs.creatureTaskList; aiTask != nullptr; ) {
		if (aiTask->timeIn <= 0.0f) {
			bool32 assigned = false;
			uint32 index;

			{
				for (index = 0; index < aiGlobs.freeCreatureCount; index++) {
					LegoObject* liveObj = aiGlobs.freeCreatureList[index];

					Point2I blockPos;
					Point2F pos;
					LegoObject_GetPosition(liveObj, &pos.x, &pos.y);
					LegoObject_GetBlockPos(liveObj, &blockPos.x, &blockPos.y);

					if (StatsObject_GetPainThreshold(liveObj) < liveObj->health) {
						AITask_Type type = aiTask->taskType;
						if (type == AITask_Type_Gather) {
							if (LegoObject_IsRockMonsterCanGather(liveObj) &&
								LegoObject_GetObjectsBuilt(LegoObject_Building, false) != 0)
							{
								assigned = true;
							}
						}
						else if (type == AITask_Type_Repair) {
							if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_DRAINPOWER) == STATS2_NONE ||
								(LegoObject_IsActive(aiTask->targetObject, false) &&
									(StatsObject_GetStatsFlags2(aiTask->targetObject) & STATS2_SELFPOWERED) == STATS2_NONE))
							{
								Point2F targetPos;
								LegoObject_GetPosition(aiTask->targetObject, &targetPos.x, &targetPos.y);
								if (Gods98::Maths_Vector2DDistance(&pos, &targetPos) < StatsObject_GetAttackRadius(liveObj)) {
									assigned = true;
									if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_DRAINPOWER) == STATS2_NONE) {
										aiTask->timeIn = 750.0f;
									}
								}
							}
						}
						else if (type == AITask_Type_Collect) {
							if (LegoObject_CheckCanSteal(liveObj)) {
								assigned = true;
								aiTask->timeIn = 250.0f;
							}
						}
						else if (type == AITask_Type_AttackPath) {
							if ((StatsObject_GetStatsFlags2(liveObj) & STATS2_ATTACKPATHS) != STATS2_NONE) {
								assigned = true;
							}
						}
						else if (type == AITask_Type_Goto) {
							if (LegoObject_IsRockMonsterCanGather(liveObj) &&
								(aiTask->blockPos.x != blockPos.x || aiTask->blockPos.y != blockPos.y))
							{
								assigned = true;
							}
						}
						else if (type == AITask_Type_AttackObject) {
							if (LegoObject_IsRockMonsterCanGather(liveObj)) {
								assigned = true;
								aiTask->timeIn = 250.0f;
							}
						}
					}

					if (aiTask->taskType == AITask_Type_Depart &&
						(LegoObject_IsRockMonsterCanGather(liveObj) ||
							(StatsObject_GetStatsFlags2(liveObj) & STATS2_USEHOLES) != STATS2_NONE))
					{
						assigned = true;
					}

					if (assigned) {
						aiGlobs.freeCreatureCount--;
						aiGlobs.freeCreatureList[index] = aiGlobs.freeCreatureList[aiGlobs.freeCreatureCount];

						if ((aiTask->flags & AITASK_FLAG_DUPLICATE) != AITASK_FLAG_NONE) {
							liveObj->aiTask = AITask_Clone(aiTask);
						}
						else {
							if (prev != nullptr) {
								prev->next = aiTask->next;
							}
							else {
								aiGlobs.creatureTaskList = aiTask->next;
							}
							aiTask->next = nullptr;
							liveObj->aiTask = aiTask;
						}
						break;
					}
				}
			}
		}

		prev = aiTask;
		aiTask = aiTask->next;
	}
}
// <LegoRR.exe @00405c10>
/// Mini-figure task assignment pass (runs at the end of `AITask_UpdateAll`,
/// after the creature pass `FUN_00405880` and the scorer `FUN_00404ef0`).
///
/// Iterates the global `pendingTaskList`. For each task whose retry timer has
/// expired and which is not DISABLED/CARRYTASK, finds the nearest eligible
/// idle unit from `freeUnitList` (or from the task's `unitList` if it has
/// IMMEDIATESELECTION) using the shared scorer `FUN_00404ef0`.
///
/// Assignment logic:
///   - If the unit is not already on the target block for Clear/Collect/
///     Upgrade/BuildPath, post the appropriate message event (Clear/Collect/
///     Upgrade/BuildPath) and, for non-player-ordered tasks, record the
///     `assignedToObject` so the task knows who was told to go there.
///     For Clear, also delay/remove clear references on the block and reset
///     `timeIn` to 0 so the task retries immediately.
///   - For Dig/Repair/Reinforce/Train/GetTool: if the unit is on an
///     orthogonally adjacent block (Manhattan distance 1), post the
///     appropriate message event (Dig/Repair/Reinforce/Train/GetTool) and
///     record `assignedToObject` (unless the task has IMMEDIATESELECTION).
///     If `LiveObject_FindAdjacentCrossableBlock` fails (can't route to the block), just
///     decrement the task's priority and don't assign.
///   - After a successful match, hand the task to the unit via
///     `FUN_00406290` (which unlinks or clones the task, adds it to the
///     unit's chain, and shows the unit's speech bubble). The pass ends
///     immediately on the first successful assignment, so at most one
///     mini-figure task is assigned per tick.
///
/// The pass walks the global `pendingTaskList` sequentially (oldest first)
/// and assigns at most one task per tick — the first task that finds an
/// eligible unit wins, then the pass ends.
/// Mini-figure task assignment pass (runs at the end of `AITask_UpdateAll`,
/// after the creature pass `FUN_00405880` and the scorer `FUN_00404ef0`).
///
/// Iterates the global `pendingTaskList`. For each task whose retry timer has
/// expired and which is not DISABLED/CARRYTASK, finds the nearest eligible
/// idle unit from `freeUnitList` (or from the task's `unitList` if it has
/// IMMEDIATESELECTION) using the shared scorer `FUN_00404ef0`.
///
/// Assignment logic:
///   - If the unit is not already on the target block for Clear/Collect/
///     Upgrade/BuildPath, post the appropriate message event (Clear/Collect/
///     Upgrade/BuildPath) and, for non-player-ordered tasks, record the
///     `assignedToObject` so the task knows who was told to go there.
///     For Clear, also delay/remove clear references on the block and reset
///     `timeIn` to 0 so the task retries immediately.
///   - For Dig/Repair/Reinforce/Train/GetTool: if the unit is on an
///     orthogonally adjacent block (Manhattan distance 1), post the
///     appropriate message event (Dig/Repair/Reinforce/Train/GetTool) and
///     record `assignedToObject` (unless the task has IMMEDIATESELECTION).
///     If `LiveObject_FindAdjacentCrossableBlock` fails (can't route to the block), just
///     decrement the task's priority and don't assign.
///   - After a successful match, hand the task to the unit via
///     `FUN_00406290` (which unlinks or clones the task, adds it to the
///     unit's chain, and shows the unit's speech bubble). The pass ends
///     immediately on the first successful assignment, so at most one
///     mini-figure task is assigned per tick.
///
/// The pass walks the global `pendingTaskList` sequentially (oldest first)
/// and assigns at most one mini-figure task per tick — the first task that
/// finds an eligible unit wins, then the pass ends.

/// Stock 0x00405c10 rebuilt from the original instructions. Three passes over the free units:
/// nearest routable unit (bestDist is set once per call, not per task; the adjacency fallback
/// passes the current chosenUnit, not the unit under test); else a GetTool pass; else a Train
/// pass. The chosen unit always leaves the free list, even when no event is posted.
void __cdecl LegoRR::AITask_AssignMiniFigureTasks(void)
{
	typedef void (__cdecl* PostEventRawFn)(Message_Type, LegoObject*, void*, const Point2I*);
	AITask* taskLast = nullptr;
	real32 bestDist = 99999.0f; // stock: set once, not per task
	for (AITask* aiTask = aiGlobs.pendingTaskList; aiTask != nullptr; aiTask = aiTask->next) {
		if (aiTask->timeIn <= 0.0f && !(aiTask->flags & (AITASK_FLAG_DISABLED | AITASK_FLAG_CARRYTASK))) {
			LegoObject* chosenUnit = nullptr;
			uint32 chosenIndex;
			Point2F chosenPos;
			for (uint32 i = 0; i < aiGlobs.freeUnitCount; i++) {
				LegoObject* unit = aiGlobs.freeUnitList[i];
				if (unit == nullptr) continue;
				if (!AITask_UnitSelectable(aiTask, unit)) continue;

				Point2F unitPos, targetPos;
				undefined4 immediate;
				LegoObject_GetPosition(unit, &unitPos.x, &unitPos.y);
				bool32 found = AITask_CanUnitTakeTask(aiTask, unit, &targetPos.x, nullptr, &immediate, 1, 1);
				if (found) {
					Point2I tb, ub;
					if (Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), targetPos.x, targetPos.y, &tb.x, &tb.y) &&
						Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), unitPos.x, unitPos.y, &ub.x, &ub.y))
					{
						bool32 ok = true;
						AITask_Type type = aiTask->taskType;
						if ((type == AITask_Type_Dig && !(aiTask->flags & AITASK_FLAG_DIGCONNECTION)) || type == AITask_Type_Repair ||
							type == AITask_Type_Reinforce || type == AITask_Type_Train || type == AITask_Type_GetTool)
						{
							if (!((ub.x == tb.x && std::abs(ub.y - tb.y) == 1) || (ub.y == tb.y && std::abs(ub.x - tb.x) == 1))) {
								Point2I blockPos = tb;
								if (!LiveObject_FindAdjacentCrossableBlock(chosenUnit, &blockPos, &tb, true))
									ok = false;
							}
						}
						if (ok) {
							sint32* bxList;
							sint32* byList;
							uint32 count;
							found = LegoObject_Route_BuildListToTarget(unit, ub.x, ub.y, tb.x, tb.y, &bxList, &byList, &count);
							if (found) {
								Gods98::Mem_Free(bxList);
								Gods98::Mem_Free(byList);
							}
							else {
								aiTask->timeIn = 75.0f;
							}
						}
					}
				}
				if (immediate) {
					chosenUnit = unit;
					chosenIndex = i;
					chosenPos = targetPos;
					break;
				}
				if (found) {
					Point2F diff;
					diff.x = targetPos.x - unitPos.x;
					diff.y = targetPos.y - unitPos.y;
					real32 dist = Gods98::Maths_Vector2DModulus(&diff);
					Point2F faceDir;
					LegoObject_GetFaceDirection(unit, &faceDir);
					if (chosenUnit == nullptr || dist < bestDist) {
						chosenIndex = i;
						chosenUnit = unit;
						bestDist = dist;
						chosenPos = targetPos;
					}
				}
			}

			if (chosenUnit != nullptr) {
				bool32 assigned = true;
				Point2I unitBlock, targetBlock;
				LegoObject_GetBlockPos(chosenUnit, &unitBlock.x, &unitBlock.y);
				Map3D_WorldToBlockPos_NoZ(noinline(Lego_GetMap)(), chosenPos.x, chosenPos.y, &targetBlock.x, &targetBlock.y);
				AITask_Type type = aiTask->taskType;
				if ((type == AITask_Type_Clear || type == AITask_Type_Collect || type == AITask_Type_BuildPath || type == AITask_Type_Upgrade) &&
					!AITask_BlockPosEqual(&unitBlock, &targetBlock))
				{
					if (aiTask->assignedToObject == nullptr) {
						Message_Type clearMsg;
						switch (type) {
						case AITask_Type_Collect:   clearMsg = Message_CollectCrystal; break;
						case AITask_Type_Upgrade:   clearMsg = Message_Upgrade; break;
						case AITask_Type_Clear:     clearMsg = Message_Clear; break;
						case AITask_Type_BuildPath: clearMsg = Message_BuildPath; break;
						}
						((PostEventRawFn)Message_PostEvent)(clearMsg, chosenUnit, aiTask, &targetBlock);
						if (!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION))
							aiTask->assignedToObject = chosenUnit;
						if (aiTask->taskType == AITask_Type_Clear && chosenUnit->type == LegoObject_Vehicle) {
							AITask_DelayOrRemoveClearReferences(&aiTask->blockPos, true);
							aiTask->timeIn = 0.0f;
						}
					}
					assigned = false;
				}
				else if ((type == AITask_Type_Dig && !(aiTask->flags & AITASK_FLAG_DIGCONNECTION)) || type == AITask_Type_Repair ||
					type == AITask_Type_Reinforce || type == AITask_Type_Train || type == AITask_Type_GetTool)
				{
					if (!((unitBlock.x == targetBlock.x && std::abs(unitBlock.y - targetBlock.y) == 1) ||
						(unitBlock.y == targetBlock.y && std::abs(unitBlock.x - targetBlock.x) == 1)))
					{
						if (aiTask->assignedToObject == nullptr) {
							Message_Type msg;
							switch (type) {
							case AITask_Type_Dig:       msg = Message_Dig; break;
							case AITask_Type_Repair:    msg = Message_Repair; break;
							case AITask_Type_Reinforce: msg = Message_Reinforce; break;
							case AITask_Type_GetTool:   msg = Message_CollectTool; break;
							case AITask_Type_Train:     msg = Message_Train; break;
							}
							Point2I offPos;
							if (LiveObject_FindAdjacentCrossableBlock(chosenUnit, &targetBlock, &offPos, true)) {
								((PostEventRawFn)Message_PostEvent)(msg, chosenUnit, aiTask, &offPos);
								if (!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION))
									aiTask->assignedToObject = chosenUnit;
							}
							else {
								aiTask->priorityValue--;
							}
						}
						assigned = false;
					}
				}
				if (assigned)
					AITask_GiveTaskToObject(aiTask, taskLast, chosenUnit);
				aiGlobs.freeUnitCount--;
				aiGlobs.freeUnitList[chosenIndex] = aiGlobs.freeUnitList[aiGlobs.freeUnitCount];
			}
			else {
				if (!(aiTask->flags & AITASK_FLAG_WAITINGFORTOOL)) {
					for (uint32 i = 0; i < aiGlobs.freeUnitCount; i++) {
						LegoObject* unit = aiGlobs.freeUnitList[i];
						if (unit == nullptr) continue;
						if (!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && Message_IsUnitSelected(unit, nullptr)) continue;
						if ((aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && !Message_FindIndexOfObject(aiTask->unitList, aiTask->unitListCount, unit, nullptr)) continue;
						if (AITask_CanUnitTakeTask(aiTask, unit, nullptr, nullptr, nullptr, 0, 1)) {
							AITask_DoGetTool_FromTask(aiTask);
							break;
						}
					}
				}
				if (aiTask->taskType != AITask_Type_Train && aiTask->trainFlags != 0 && !(aiTask->flags & AITASK_FLAG_WAITINGFORTRAIN)) {
					LegoObject* foundUnit = nullptr;
					bool32 canTrain = false;
					Point2F pos;
					for (uint32 i = 0; i < aiGlobs.freeUnitCount; i++) {
						LegoObject* unit = aiGlobs.freeUnitList[i];
						if (unit == nullptr) continue;
						if (!(aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && Message_IsUnitSelected(unit, nullptr)) continue;
						if ((aiTask->flags & AITASK_FLAG_IMMEDIATESELECTION) && !Message_FindIndexOfObject(aiTask->unitList, aiTask->unitListCount, unit, nullptr)) continue;
						if (AITask_CanUnitTakeTask(aiTask, unit, &pos.x, nullptr, nullptr, 0, 0)) {
							foundUnit = unit;
							if (AITask_CanUnitTakeTask(aiTask, unit, &pos.x, nullptr, nullptr, 0, 1)) {
								canTrain = true;
								break;
							}
						}
					}
					if (foundUnit != nullptr && !canTrain) {
						LegoObject* trainObj = (LegoObject*)LegoObject_FindTrainingBuilding(nullptr, &pos, (LegoObject_AbilityFlags)aiTask->trainFlags);
						if (trainObj != nullptr) {
							AITask_DoTrain_Target(trainObj, (LegoObject_AbilityFlags)aiTask->trainFlags, aiTask->trainFlags != ABILITY_FLAG_REPAIR);
							aiTask->flags |= AITASK_FLAG_WAITINGFORTRAIN;
						}
					}
				}
			}
		}
		taskLast = aiTask;
	}
}

// <LegoRR.exe @00406360>
void __cdecl LegoRR::AITask_GiveTaskToObject(AITask* aiTask1, AITask* aiTask2, LegoObject* liveObj)
{
	if (aiTask1->flags & AITASK_FLAG_DUPLICATE) {
		liveObj->aiTask = AITask_Clone(aiTask1);
		if (aiTask1->flags & AITASK_FLAG_PAUSEDDUPLICATION) {
			aiTask1->timeIn = 25.0f; // 1 second at the game's 25-units-per-second clock
		}
	}
	else {
		if (aiTask2 != nullptr) {
			aiTask2->next = aiTask1->next;
		}
		else {
			aiGlobs.pendingTaskList = aiTask1->next;
		}
		aiTask1->next = nullptr;
		liveObj->aiTask = aiTask1;
	}

	AITask_RemoveAssignedToObjectReferences(liveObj);
	Bubble_ShowBubble(liveObj);
}
// <LegoRR.exe @004063e0>
/// Clear this object from every pending task's `assignedToObject` field.
/// (Only the global pending list is checked, not the creature list.)
void __cdecl LegoRR::AITask_RemoveAssignedToObjectReferences(LegoObject* assignedToObj)
{
	for (AITask* aiTask = aiGlobs.pendingTaskList; aiTask != nullptr; aiTask = aiTask->next) {
		if (aiTask->assignedToObject == assignedToObj) {
			aiTask->assignedToObject = nullptr;
		}
	}
}
// <LegoRR.exe @00406400>
LegoRR::AITask* __cdecl LegoRR::AITask_Clone(AITask* aiTask)
{
	AITask* newAITask = AITask_Create(aiTask->taskType);

	ListSet::MemCopy(newAITask, aiTask);

	newAITask->flags |= AITASK_FLAG_CLONED;
	newAITask->next = nullptr;

	return newAITask;
}

// <LegoRR.exe @00406440>

LegoRR::AITask* __cdecl LegoRR::AITask_Create(AITask_Type taskType)
{
	if (aiGlobs.freeList == nullptr)
		AITask_AddList();

	AITask* newAITask = aiGlobs.freeList;
	aiGlobs.freeList = newAITask->nextFree;
	std::memset(newAITask, 0, sizeof(AITask));
	newAITask->nextFree = newAITask;

	newAITask->creationTime = Gods98::Main_GetTime();
	newAITask->taskType = taskType;

	return newAITask;
}

// <LegoRR.exe @00406480>
void __cdecl LegoRR::AITask_Remove(AITask* deadTask, bool32 levelCleanup)
{
	if (!levelCleanup) {
		// Extra removal behaviour that should NOT be called during level cleanup.
		AITask_RemoveGetToolReferences(deadTask);
	}

	// Free all dynamically allocated memory housed in this structure (as long as we're not a clone).
	if (deadTask->unitList != nullptr && !(deadTask->flags & AITASK_FLAG_CLONED)) {
		Gods98::Mem_Free(deadTask->unitList);
	}

	deadTask->nextFree = aiGlobs.freeList;
	aiGlobs.freeList = deadTask;

}

// <LegoRR.exe @004064c0>

void __cdecl LegoRR::AITask_AddList(void)
{
	AITask* list;
	uint32 loop, count;

	count = 0x00000001 << aiGlobs.listCount;

	if ((list = aiGlobs.listSet[aiGlobs.listCount] = (AITask*)Gods98::Mem_Alloc(sizeof(AITask) * count)) != nullptr) {

		aiGlobs.listCount++;

		for (loop = 1; loop < count; loop++) {

			list[loop - 1].nextFree = &list[loop];
		}
		list[count - 1].nextFree = aiGlobs.freeList;
		aiGlobs.freeList = list;
	}
}

// <LegoRR.exe @00406540>

bool32 __cdecl LegoRR::AITask_RunThroughLists(AITask_RunThroughListsCallback callback, void* data)
{
	uint32 list, count, loop;
	AITask* item;

	for (list = 0; list < aiGlobs.listCount; list++) {
		if (aiGlobs.listSet[list]) {
			count = 0x00000001 << list;
			for (loop = 0; loop < count; loop++) {
				if (item = &aiGlobs.listSet[list][loop]) {
					if (item->nextFree == item) {
						if (callback(item, data)) return true;
					}
				}
			}
		}
	}
	return false;
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004b8064>
__declspec(selectany) char unused_004b8064[2480] = { 0 };
}
