// ObjectRecall.cpp : 
//

#include "ObjectRecall.h"
#include "Objective.h"
#include "LegoObject.h"
#include "Stats.h"
#include "../Gods98/Files.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004ffe50>
ObjectRecall_Globs objectRecallGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00459190>
void __cdecl LegoRR::ObjectRecall_StoreMiniFigure(const LegoObject* liveObj)
{
	ObjectRecallEntry *entry;
	char *nameBuf;

	if ((liveObj->type == LegoObject_MiniFigure) &&
	    (((liveObj->abilityFlags != ABILITY_FLAG_NONE || (liveObj->objLevel != 0)) ||
	      (liveObj->customName != nullptr)))) {
		if (objectRecallGlobs.recallUsed == objectRecallGlobs.recallCapacity) {
			/* More space is needed, allocate 10 extra slots */
			objectRecallGlobs.recallCapacity = objectRecallGlobs.recallCapacity + 10;
			objectRecallGlobs.recallList =
				(ObjectRecallEntry*) Gods98::Mem_ReAlloc(objectRecallGlobs.recallList,
					objectRecallGlobs.recallCapacity * 0x14);
		}
		entry = objectRecallGlobs.recallList + objectRecallGlobs.recallUsed;
		objectRecallGlobs.recallUsed = objectRecallGlobs.recallUsed + 1;
		entry->abilityFlags = liveObj->abilityFlags;
		entry->level = liveObj->objLevel;
		nameBuf = entry->customName;
		std::memset(nameBuf, 0, 0xc);
		if (liveObj->customName != nullptr) {
			std::strncpy(nameBuf, liveObj->customName, 0xb);
		}
	}
	return;
}

// <LegoRR.exe @00459240>
bool32 __cdecl LegoRR::ObjectRecall_RecallMiniFigure(LegoObject* liveObj)
{
	ObjectRecallEntry* entries;
	uint32 lastIndex;
	
	entries = objectRecallGlobs.recallList;
	if ((liveObj->type == LegoObject_MiniFigure) && (objectRecallGlobs.recallUsed != 0)) {
		lastIndex = objectRecallGlobs.recallUsed - 1;
		objectRecallGlobs.recallUsed = lastIndex;
		/* Trained ability flags */
		liveObj->abilityFlags = objectRecallGlobs.recallList[lastIndex].abilityFlags;
		StatsObject_SetObjectLevel(liveObj, entries[lastIndex].level);
		LegoObject_SetCustomName(liveObj, entries[lastIndex].customName);
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @004592a0>
void __cdecl LegoRR::ObjectRecall_Save_FreeObjectRecall(void)
{
	//Clear recalled objects and free memory
	objectRecallGlobs.recallUsed = 0;
	objectRecallGlobs.recallCapacity = 0;
	if (objectRecallGlobs.recallList != nullptr) {
		Gods98::Mem_Free(objectRecallGlobs.recallList);
	}
	//Wipe list
	objectRecallGlobs.recallList = nullptr;
}

// <LegoRR.exe @004592e0>
void __cdecl LegoRR::ObjectRecall_Save_CopyToNewObjectRecallData(void)
{
	//If recalling and we have info in our list
	if ((objectRecallGlobs.recallUsed != 0) && (objectRecallGlobs.recallList != nullptr)) {
		//Free list if it was alloced from a previous call
		if (objectRecallGlobs.recallNewList != nullptr) {
			Gods98::Mem_Free(objectRecallGlobs.recallNewList);
		}
		//Alloc memory to new list
		objectRecallGlobs.recallNewList = (ObjectRecallEntry*)Gods98::Mem_Alloc(objectRecallGlobs.recallUsed * sizeof(ObjectRecallEntry));
		//Copy that data to the new list
		std::memcpy(objectRecallGlobs.recallNewList, objectRecallGlobs.recallList, objectRecallGlobs.recallUsed * sizeof(ObjectRecallEntry));
		//Update current recall count to latest used object, then set loaded flag
		objectRecallGlobs.recallNewCount = objectRecallGlobs.recallUsed;
		objectRecallGlobs.loaded = TRUE;
	}
}

// <LegoRR.exe @00459360>
bool32 __cdecl LegoRR::ObjectRecall_Save_CreateNewObjectRecall(void)
{
	//Save current objects
	ObjectRecall_Save_FreeObjectRecall();
	//If new recall list exists and we have things to recall
	if (objectRecallGlobs.recallNewList != nullptr && objectRecallGlobs.recallNewCount != 0) {
		//Setup memory for new list and assign
		objectRecallGlobs.recallList = (ObjectRecallEntry*)Gods98::Mem_Alloc(objectRecallGlobs.recallNewCount * sizeof(ObjectRecallEntry));
		std::memcpy(objectRecallGlobs.recallList, objectRecallGlobs.recallNewList, objectRecallGlobs.recallNewCount * sizeof(ObjectRecallEntry));
		objectRecallGlobs.recallUsed = objectRecallGlobs.recallNewCount;
		objectRecallGlobs.recallCapacity = objectRecallGlobs.recallNewCount;
		return TRUE;
	}
	else {
		return FALSE;
	}
}
// <LegoRR.exe @004593d0>
bool32 __cdecl LegoRR::ObjectRecall_IsLoaded(void)
{
	return objectRecallGlobs.loaded;
}

// <LegoRR.exe @004593e0>

bool32 __cdecl LegoRR::ObjectRecall_SaveRROSFile(const char* filename)
{
	Gods98::File* f;

	f = Gods98::File_Open(filename, "wb");
	if (f != nullptr) {
		RROSFileHeader hdr;
		*(uint32*)hdr.signature = 0x534f5252;
		hdr.count = objectRecallGlobs.recallUsed;
		Gods98::File_Write(&hdr, 4, 2, f);
		Gods98::File_Write(objectRecallGlobs.recallList, 0x14, objectRecallGlobs.recallUsed, f);
		Gods98::File_Close(f);
		ObjectRecall_Save_CopyToNewObjectRecallData();
		objectRecallGlobs.loaded = FALSE;
		return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @00459470>

bool32 __cdecl LegoRR::ObjectRecall_LoadRROSFile(const char* filename)
{
	Gods98::File* f;
	uint32 fileSize;
	bool32 result;
	RROSFileHeader hdr;

	result = FALSE;
	ObjectRecall_Save_FreeObjectRecall();
	f = Gods98::File_Open(filename, "rb");
	if (f != nullptr) {
		fileSize = Gods98::File_Length(f);
		fileSize -= 8;
		Gods98::File_Read(&hdr, 4, 2, f);
		if (*(uint32*)hdr.signature == 0x534f5252) {
			if (fileSize == hdr.count * 0x14) {
				objectRecallGlobs.recallUsed = hdr.count;
				objectRecallGlobs.recallCapacity = hdr.count;
				objectRecallGlobs.recallList = (ObjectRecallEntry*)Gods98::Mem_Alloc(hdr.count * 0x14);
				Gods98::File_Read(objectRecallGlobs.recallList, 0x14, objectRecallGlobs.recallUsed, f);
				ObjectRecall_Save_CopyToNewObjectRecallData();
				objectRecallGlobs.loaded = FALSE;
			}
		}
		Gods98::File_Close(f);
		result = TRUE;
	}
	return result;
}

#pragma endregion
