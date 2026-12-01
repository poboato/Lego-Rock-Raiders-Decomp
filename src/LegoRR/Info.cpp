// InfoMessages.cpp : 
//

#include "Info.h"
#include "Lego.h"
#include "SFX.h"
#include "Interface.h"
#include "Pointer.h"
#include "NERPs_Functions.h"
#include "Panels.h"
#include "ScrollInfo.h"
#include "../Gods98/Images.h"
#include "../Gods98/Fonts.h"

namespace LegoRR {

struct Info_SearchObject {
	LegoObject* object;
	uint32 index;
};

struct Info_SearchBlockPos {
	const Point2I* blockPos;
	uint32 index;
};

struct Info_SearchObjectBlockPos {
	LegoObject* optObject;
	const Point2I* optBlockPos;
};

}

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @004dc658>
Info_Globs infoGlobs;
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @00419230>
void __cdecl LegoRR::Info_Initialise(Gods98::Font* font)
{
	infoGlobs.infoName[0] = "Info_CrystalFound";
	infoGlobs.font = font;
	infoGlobs.infoName[1] = "Info_OreSeamFound";
	infoGlobs.infoName[2] = "Info_RockMonster";
	infoGlobs.infoName[3] = "Info_LavaRockMonster";
	infoGlobs.infoName[4] = "Info_IceRockMonster";
	infoGlobs.infoName[5] = "Info_UnderAttack";
	infoGlobs.infoName[6] = "Info_Landslide";
	infoGlobs.infoName[7] = "Info_CaveIn";
	infoGlobs.infoName[8] = "Info_Constructed";
	infoGlobs.infoName[9] = "Info_CavernLocated";
	infoGlobs.infoName[10] = "Info_LegoManDeath";
	infoGlobs.infoName[11] = "Info_VehicleDeath";
	infoGlobs.infoName[12] = "Info_BuildingDeath";
	infoGlobs.infoName[13] = "Info_DynamitePlaced";
	infoGlobs.infoName[14] = "Info_NoPower";
	infoGlobs.infoName[15] = "Info_PowerDrain";
	infoGlobs.infoName[16] = "Info_AirDepleting";
	infoGlobs.infoName[17] = "Info_AirLow";
	infoGlobs.infoName[18] = "Info_AirOut";
	infoGlobs.infoName[19] = "Info_AirRestored";
	infoGlobs.infoName[20] = "Info_TrainDriver";
	infoGlobs.infoName[21] = "Info_TrainDynamite";
	infoGlobs.infoName[22] = "Info_TrainRepair";
	infoGlobs.infoName[23] = "Info_TrainPilot";
	infoGlobs.infoName[24] = "Info_TrainSailor";
	infoGlobs.infoName[25] = "Info_TrainScanner";
	infoGlobs.infoName[26] = "Info_OreCollected";
	infoGlobs.infoName[27] = "Info_WallDug";
	infoGlobs.infoName[28] = "Info_WallReinforced";
	infoGlobs.infoName[29] = "Info_CrystalPower";
	infoGlobs.infoName[30] = "Info_LavaErode";
	infoGlobs.infoName[31] = "Info_SlugEmerge";
	infoGlobs.infoName[32] = "Info_PathCompleted";
	infoGlobs.infoName[33] = "Info_FoundMinifigure";
	infoGlobs.infoName[34] = "Info_CanUpgradeMinifigure";
	infoGlobs.infoName[35] = "Info_CanTrainMinifigure";
	infoGlobs.infoName[36] = "Info_CrystalSeamFound";
	infoGlobs.infoName[37] = "Info_GenericSeamFound";
	infoGlobs.infoName[38] = "Info_GenericDeath";
	infoGlobs.infoName[39] = "Info_GenericMonster";
	infoGlobs.flags |= INFO_GLOB_FLAG_UNK_8 | INFO_GLOB_FLAG_AUTOGAMESPEED;
}

// <LegoRR.exe @004193e0>
bool32 __cdecl LegoRR::Info_GetInfoType(const char* infoName, OUT Info_Type* infoType)
{
	for (uint32 type = Info_CrystalFound; type < Info_Type_Count; type++) {
		if (::_stricmp(infoGlobs.infoName[type], infoName) == 0) {
			*infoType = (Info_Type)type;
			return TRUE;
		}
	}
	return FALSE;
}

// <LegoRR.exe @00419420>
void* __cdecl LegoRR::Info_GetTypePtr4(Info_Type infoType)
{
	return infoGlobs.infoDataTable[infoType].ptr_4;
}

// <LegoRR.exe @00419430>
void __cdecl LegoRR::Info_SetOverFlowImageFile(const char* filename)
{
	infoGlobs.OverFlowImage = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	Gods98::Image_SetPenZeroTrans(infoGlobs.OverFlowImage);
}

// <LegoRR.exe @00419450>
void __cdecl LegoRR::Info_SetAutoGameSpeed(bool32 autoOn)
{
	if (autoOn != FALSE)
		infoGlobs.flags |= INFO_GLOB_FLAG_AUTOGAMESPEED;
	else
		infoGlobs.flags &= ~INFO_GLOB_FLAG_AUTOGAMESPEED;
}

// <LegoRR.exe @00419470>
void __cdecl LegoRR::Info_SetTypeChangeGameSpeed(Info_Type infoType, bool32 changeSpeedOn)
{
	if (changeSpeedOn != FALSE)
		infoGlobs.infoDataTable[infoType].flags |= INFOTYPE_FLAG_CHANGEGAMESPEED;
	else
		infoGlobs.infoDataTable[infoType].flags &= ~INFOTYPE_FLAG_CHANGEGAMESPEED;
}

// <LegoRR.exe @004194b0>
void __cdecl LegoRR::Info_SetTypeText(Info_Type infoType, const char* text)
{
	if (infoGlobs.infoDataTable[infoType].text != NULL)
		Gods98::Mem_Free(infoGlobs.infoDataTable[infoType].text);
	Info_SetText_internal(text, &infoGlobs.infoDataTable[infoType].text);
}

// <LegoRR.exe @004194f0>
void __cdecl LegoRR::Info_SetTypeFlag_20000(Info_Type infoType, bool32 setFlag20000)
{
	if (setFlag20000 != FALSE)
		infoGlobs.infoDataTable[infoType].flags |= INFOTYPE_FLAG_UNK_20000;
	else
		infoGlobs.infoDataTable[infoType].flags &= ~INFOTYPE_FLAG_UNK_20000;
}

// <LegoRR.exe @00419530>
void __cdecl LegoRR::Info_SetText_internal(const char* text, char** pInfoText)
{
	uint32 argCount = 0;
	Info_Type infoType;
	uint8 args[8];
	char name[32];
	const char* input = text;
	char* output;
	uint32 i;

	*pInfoText = (char*)Gods98::Mem_Alloc(std::strlen(text) + 12);
	output = *pInfoText;
	while (*input != '\0') {
		char ch = *input;
		if (ch == '_') {
			*output = ' ';
		}
		else if (ch == '$') {
			const char* q = ++input;
			uint32 n = 0;
			void* image = nullptr;
			while (*q != '$') {
				name[n++] = *q;
				q++;
				input++;
			}
			name[n] = '\0';

			Pointer_Type pointerType;
			if (Pointer_GetType(name, &pointerType)) {
				image = (void*)Pointer_GetImage(pointerType).data;
			}
			else if (Info_GetInfoType(name, &infoType)) {
				image = Info_GetTypePtr4(infoType);
			}
			if (image != nullptr) {
				*output = '%';
				output++;
				args[argCount] = (uint8)(uint32)image;
				*output = 'b';
				argCount++;
			}
		}
		else if (ch == '\\' && input[1] == 'n') {
			*output = '\n';
			input++;
		}
		else {
			*output = ch;
		}
		output++;
		input++;
	}
	*output = '\0';
	output++;
	*output = (char)argCount;
	for (i = 0; i < 5; i++) {
		output++;
		if (i < argCount) {
			*output = args[i];
		}
		else {
			*output = '\0';
		}
	}
}

// <LegoRR.exe @00419650>
void __cdecl LegoRR::Info_SetTypeImageFile(Info_Type infoType, const char* filename)
{
	Gods98::Image* image = Gods98::Image_LoadBMPScaled(filename, 0, 0);
	infoGlobs.infoDataTable[infoType].ptr_4 = image;
	Gods98::Image_SetPenZeroTrans(image);
}

// <LegoRR.exe @00419680>
void __cdecl LegoRR::Info_SetTypeSFX(Info_Type infoType, SFX_ID sfxID)
{
	infoGlobs.infoDataTable[infoType].sfxType = sfxID;
}

// <LegoRR.exe @004196a0>
bool32 __cdecl LegoRR::Info_EnumerateMessageInstances(sint32 handle, InfoEnumerateCallback callback, void* data)
{
	InfoMessageInstance* instance = infoGlobs.infoMessageTable[handle].instance;
	while (instance != NULL) {
		if (callback(instance, data) != FALSE)
			return TRUE;
		instance = instance->next;
	}
	return FALSE;
}

// <LegoRR.exe @004196f0>
void __cdecl LegoRR::Info_AddMessageInstance(sint32 handle, InfoMessageInstance* instance)
{

	InfoMessageInstance* last;
	sint32 depth;

	if (infoGlobs.infoMessageTable[handle].instance != NULL) {
		last = infoGlobs.infoMessageTable[handle].instance;
		depth = 1;
		while (last->next != NULL) {
			if (++depth == 9) Info_RemoveMessageInstance(handle, 0);
			last = last->next;
		}
		last->next = instance;
		instance->next = NULL;
	}
	else {
		infoGlobs.infoMessageTable[handle].instance = instance;
		instance->next = NULL;
	}
	// One increment after the if/else (VC5 copies it into both arms itself). With the
	// increment written in each arm the handle and its scaled index swap registers.
	infoGlobs.infoMessageTable[handle].instanceCount++;

}

// <LegoRR.exe @00419780>
LegoRR::InfoMessageInstance* __cdecl LegoRR::Info_GetMessageInstance(sint32 handle, sint32 instanceIndex)
{
	sint32 idx = instanceIndex;
	sint32 h = handle;
	
	// Compute address: (handle + handle*4) * 4 + base
	// This matches: lea ecx,[eax+eax*4]; shl ecx,0x2
	InfoMessageInstance* instance = infoGlobs.infoMessageTable[h].instance;
	
	// Test instanceIndex first
	if (idx < 0 || idx >= (sint32)infoGlobs.infoMessageTable[h].instanceCount) {
		instance = NULL;
	}
	else if (idx > 0) {
		// Loop: mov eax,[eax+0x10]; dec edx; jne loop
		do {
			instance = instance->next;
			idx = idx - 1;
		} while (idx != 0);
	}
	return instance;
}

// <LegoRR.exe @004197b0>
LegoRR::InfoMessageInstance* __cdecl LegoRR::Info_RemoveMessageInstance(sint32 handle, sint32 instanceIndex)
{
	InfoMessageInstance* instance = Info_GetMessageInstance(handle, instanceIndex);
	if (instance == NULL)
		return NULL;
	InfoMessageInstance* prevInstance = Info_GetMessageInstance(handle, instanceIndex - 1);
	if (instanceIndex == 0) {
		infoGlobs.infoMessageTable[handle].instance = instance->next;
	}
	else {
		prevInstance->next = instance->next;
	}
	infoGlobs.infoMessageTable[handle].instanceCount =
		infoGlobs.infoMessageTable[handle].instanceCount - 1;
	return instance;
}

// <LegoRR.exe @00419810>
bool32 __cdecl LegoRR::Info_Callback_FindObjectReference(InfoMessageInstance* instance, void* searchData)
{
	Info_SearchObject* search = (Info_SearchObject*)searchData;
	if (instance->object == search->object)
		return TRUE;
	search->index++;
	return FALSE;
}

// <LegoRR.exe @00419830>
void __cdecl LegoRR::Info_RemoveObjectReferences(LegoObject* liveObj)
{
	Info_SearchObject search;
	uint32 handle;
	uint32* pMessageInstanceCount;

	search.object = liveObj;
	handle = 0;
	if (handle < infoGlobs.infoMessageCount) {
		pMessageInstanceCount = &infoGlobs.infoMessageTable[0].instanceCount;
		do {
			search.index = 0;
			while (Info_EnumerateMessageInstances(handle, Info_Callback_FindObjectReference, &search)) {
				Info_RemoveMessageInstance(handle, search.index);
				search.index = 0;
			}

			if (*pMessageInstanceCount <= 0) {
				uint32 h = handle--;
				pMessageInstanceCount -= 5;
				Info_RemoveMessage(h);
			}
			handle++;
			pMessageInstanceCount += 5;
		} while (handle < infoGlobs.infoMessageCount);
	}
}

// <LegoRR.exe @004198c0>
bool32 __cdecl LegoRR::Info_Callback_FindBlockPos(InfoMessageInstance* infoInstance, void* searchData)
{
	Info_SearchBlockPos* search = (Info_SearchBlockPos*)searchData;
	if (infoInstance->blockPos.x == search->blockPos->x && infoInstance->blockPos.y == search->blockPos->y)
		return TRUE;
	search->index++;
	return FALSE;
}

// <LegoRR.exe @004198f0>
void __cdecl LegoRR::Info_RemoveAllAtBlockPos(const Point2I* blockPos)
{
	uint32 handle;
	uint32* pCount;
	Info_Type* pInfoType;
	Info_SearchBlockPos search;
	
	search.blockPos = blockPos;
	handle = 0;
	
	if (handle < infoGlobs.infoMessageCount) {
		pCount = &infoGlobs.infoMessageTable[0].instanceCount;
		pInfoType = &infoGlobs.infoMessageTable[0].infoType;
		
		do {
			if (*pInfoType == Info_Landslide || *pInfoType == Info_CaveIn) {
				search.index = 0;
				while (Info_EnumerateMessageInstances(handle, Info_Callback_FindBlockPos, &search)) {
					Info_RemoveMessageInstance(handle, search.index);
					search.index = 0;
				}
				
				if (*pCount <= 0) {
					uint32 temp = handle;
					handle--;
					pInfoType -= 5;
					pCount -= 5;
					Info_RemoveMessage(temp);
				}
			}
			
			handle++;
			pInfoType += 5;
			pCount += 5;
		} while (handle < infoGlobs.infoMessageCount);
	}
}

// <LegoRR.exe @004199a0>
bool32 __cdecl LegoRR::Info_Callback_FindObjectAndBlockPos(InfoMessageInstance* instance, void* searchData)
{
	Info_SearchObjectBlockPos* search = (Info_SearchObjectBlockPos*)searchData;
	if ((search->optObject == NULL && search->optBlockPos == NULL) ||
		(search->optObject != NULL && instance->object == search->optObject) ||
		(search->optBlockPos != NULL && instance->blockPos.x == search->optBlockPos->x &&
		 instance->blockPos.y == search->optBlockPos->y))
		return TRUE;
	return FALSE;
}

// <LegoRR.exe @004199f0>
bool32 __cdecl LegoRR::Info_HasTypeAtObjectOrBlockPos(Info_Type infoType, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos)
{
	if (infoType == Info_LegoManDeath || infoType == Info_BuildingDeath ||
		infoType == Info_VehicleDeath || infoType == Info_GenericDeath)
		return FALSE;
	Info_SearchObjectBlockPos search;
	search.optBlockPos = blockPos;
	search.optObject = liveObj;
	for (uint32 handle = 0; handle < infoGlobs.infoMessageCount; handle++) {
		if (infoType == infoGlobs.infoMessageTable[handle].infoType &&
			Info_EnumerateMessageInstances((sint32)handle, Info_Callback_FindObjectAndBlockPos, &search))
			return TRUE;
	}
	return FALSE;
}

// <LegoRR.exe @00419a80>
LegoRR::InfoMessageInstance* __cdecl LegoRR::Info_CreateInstance(OPTIONAL const Point2I* blockPos, OPTIONAL LegoObject* liveObj, OPTIONAL const char* text)
{
	InfoMessageInstance* instance = (InfoMessageInstance*)Gods98::Mem_Alloc(sizeof(InfoMessageInstance));
	if (instance == NULL)
		return NULL;
	if (blockPos != NULL) {
		instance->blockPos = *blockPos;
	} else {
		instance->blockPos.y = -1;
		instance->blockPos.x = -1;
	}
	instance->object = liveObj;
	if (text != NULL)
		Info_SetText_internal(text, &instance->text);
	else
		instance->text = NULL;
	return instance;
}

// <LegoRR.exe @00419ae0>
void __cdecl LegoRR::Info_SetFlag4(bool32 state)
{
	if (state != FALSE)
		infoGlobs.flags |= INFO_GLOB_FLAG_UNK_4;
	else
		infoGlobs.flags &= ~INFO_GLOB_FLAG_UNK_4;
}

// <LegoRR.exe @00419b00>
bool32 __cdecl LegoRR::Info_HasTypeText(Info_Type infoType)
{
	return (infoGlobs.infoDataTable[infoType].text != NULL);
}

// <LegoRR.exe @00419b20>
sint32 __cdecl LegoRR::Info_FindExistingMessageType(Info_Type infoType)
{
	sint32 i;
	for (i = 0; i < (sint32)infoGlobs.infoMessageCount; i++) {
		if (infoGlobs.infoMessageTable[i].infoType == infoType)
			return i;
	}
	return -1;
}

// <LegoRR.exe @00419b50>
real32 __cdecl LegoRR::Info_GetMessageStackTopY(void)
{
	real32 y = 333.0f;
	for (uint32 i = 0; i < infoGlobs.infoMessageCount; i++) {
		const Info_Type infoType = infoGlobs.infoMessageTable[i].infoType;
		y -= (real32)*(sint32*)((uint8*)infoGlobs.infoDataTable[infoType].ptr_4 + 8);
	}
	return y;
}

// <LegoRR.exe @00419b80>

#ifndef noinline
#define noinline(name) name##_noinline
#endif
void __cdecl LegoRR::Info_Send(Info_Type infoType, OPTIONAL const char* opt_text, OPTIONAL LegoObject* liveObj, OPTIONAL const Point2I* blockPos)
{
	if (((unsigned char)infoGlobs.flags & INFO_GLOB_FLAG_UNK_4) == 0)
		return;
	TutorialFlags tutorialFlags = (TutorialFlags)NERPFunc__GetTutorialFlags(NULL);
	if ((tutorialFlags & TUTORIAL_FLAG_NOINFO) != TUTORIAL_FLAG_NONE)
		return;

	unsigned char bl = INFO_GLOB_FLAG_UNK_8;
	float edi_float = 25.0f;
	Info_Type type = infoType;

	if ((bl & (unsigned char)infoGlobs.flags) != 0 &&
		(infoGlobs.infoDataTable[type].flags & 0x20000) != 0) {
		if (infoGlobs.infoDataTable[type].float_c <= 0.0f) {
			infoGlobs.infoDataTable[type].float_c = edi_float;
			if (type == Info_LegoManDeath || type == Info_VehicleDeath || type == Info_BuildingDeath) {
				infoGlobs.infoDataTable[10].float_c = edi_float;
				infoGlobs.infoDataTable[0xb].float_c = edi_float;
				infoGlobs.infoDataTable[0xc].float_c = edi_float;
				infoGlobs.infoDataTable[0x26].float_c = edi_float;
			}
			SFX_Random_SetAndPlayGlobalSample(infoGlobs.infoDataTable[type].sfxType, NULL);
		}
	}

	if (Info_HasTypeAtObjectOrBlockPos(type, liveObj, blockPos) || !Info_HasTypeText(type))
		return;

	void* ptr = infoGlobs.infoDataTable[type].ptr_4;
	if ((bl & (unsigned char)infoGlobs.flags) != 0 &&
		(infoGlobs.infoDataTable[type].flags & 0x20000) == 0) {
		if (infoGlobs.infoDataTable[type].float_c <= 0.0f) {
			infoGlobs.infoDataTable[type].float_c = edi_float;
			if (type == Info_LegoManDeath || type == Info_VehicleDeath ||
				type == Info_BuildingDeath || type == Info_GenericDeath) {
				infoGlobs.infoDataTable[10].float_c = edi_float;
				infoGlobs.infoDataTable[0xb].float_c = edi_float;
				infoGlobs.infoDataTable[0xc].float_c = edi_float;
				infoGlobs.infoDataTable[0x26].float_c = edi_float;
			}
			SFX_Random_SetAndPlayGlobalSample(infoGlobs.infoDataTable[type].sfxType, NULL);
		}
	}

	if (infoGlobs.infoMessageCount == 0x28)
		return;

	sint32 handle = Info_FindExistingMessageType(type);
	if (handle == 0xffffffff) {
		handle = infoGlobs.infoMessageCount++;
		infoGlobs.infoMessageTable[handle].float_c = -(real32)*(sint32*)((uint8*)ptr + 4);
		infoGlobs.infoMessageTable[handle].float_10 = Info_GetMessageStackTopY();
	}
	infoGlobs.infoMessageTable[handle].infoType = type;
	Info_AddMessageInstance(handle, Info_CreateInstance(blockPos, liveObj, opt_text));

	if (Gods98::noinline(Main_ProgrammerMode)() <= 4 &&
		(infoGlobs.flags & INFO_GLOB_FLAG_AUTOGAMESPEED) != 0 &&
		(infoGlobs.infoDataTable[type].flags & INFOTYPE_FLAG_CHANGEGAMESPEED) != 0) {
		if (noinline(Lego_GetGameSpeed)() > 1.0f) {
			Lego_SetGameSpeed(1.0f);
		}
	}
}

// <LegoRR.exe @00419da0>
void __cdecl LegoRR::Info_GotoFirst(void)
{
	if (infoGlobs.infoMessageCount <= 0 || infoGlobs.infoMessageTable[0].instanceCount == 0)
		return;
	InfoMessageInstance* instance = infoGlobs.infoMessageTable[0].instance;
	if (instance->object != NULL || (instance->blockPos.x > 0 && instance->blockPos.y > 0))
		Lego_Goto(instance->object, &instance->blockPos, FALSE);
}

// <LegoRR.exe @00419de0>
void __cdecl LegoRR::Info_UpdateMessage(uint32 handle)
{
	if (handle >= infoGlobs.infoMessageCount)
		return;
	
	if (handle > 0) {
		real32 savedC = infoGlobs.infoMessageTable[0].float_c;
		real32 saved10 = infoGlobs.infoMessageTable[0].float_10;
		
		InfoMessage message = infoGlobs.infoMessageTable[handle];
		
		for (uint32 i = handle; i > 0; i--) {
			infoGlobs.infoMessageTable[i] = infoGlobs.infoMessageTable[i - 1];
		}
		
		infoGlobs.infoMessageTable[0] = message;
		
		infoGlobs.infoMessageTable[0].float_c = savedC;
		infoGlobs.infoMessageTable[0].float_10 = saved10;
	}
	
	infoGlobs.flags |= INFO_GLOB_FLAG_UNK_1 | INFO_GLOB_FLAG_UNK_2;
}

// <LegoRR.exe @00419e60>
void __cdecl LegoRR::Info_PopFirstMessage(void)
{
	if (infoGlobs.infoMessageCount > 0)
		Info_RemoveMessage(0);
}

// <LegoRR.exe @00419e80>
void __cdecl LegoRR::Info_RemoveMessage(uint32 handle)
{
	if (handle >= infoGlobs.infoMessageCount)
		return;
	InfoMessageInstance* instance = Info_RemoveMessageInstance((sint32)handle, 0);
	if (instance != NULL && instance->text != NULL)
		Gods98::Mem_Free(instance->text);
	if (infoGlobs.infoMessageTable[handle].instanceCount == 0) {
		for (uint32 i = handle; i < infoGlobs.infoMessageCount; i++)
			infoGlobs.infoMessageTable[i] = infoGlobs.infoMessageTable[i + 1];
		infoGlobs.infoMessageCount--;
	}
	if (handle == 0)
		infoGlobs.flags &= ~INFO_GLOB_FLAG_UNK_1;
}

// <LegoRR.exe @00419f10>
void __cdecl LegoRR::Info_ClearAllMessages(void)
{
	while (infoGlobs.infoMessageCount != 0)
		Info_RemoveMessage(0);
}

// <LegoRR.exe @00419f30>
void __cdecl LegoRR::Info_Draw(real32 elapsedAbs)
{
	Point2F position = { 0.0f, 333.0f };
	uint32 i;
	InfoMessage* message;
	Gods98::Image* image;

	for (i = 0; i < infoGlobs.infoMessageCount; i++) {
		message = &infoGlobs.infoMessageTable[i];
		image = (Gods98::Image*)infoGlobs.infoDataTable[message->infoType].ptr_4;
		if (position.y > message->float_10)
			message->float_10 -= elapsedAbs * -8.0f;
		if (position.y < message->float_10)
			message->float_10 = position.y;
		if (message->float_c < 0.0f)
			message->float_c -= elapsedAbs * -3.0f;
		if (message->float_c > 0.0f)
			message->float_c = 0.0f;

		position.y = message->float_10;
		position.x = message->float_c;
		Gods98::Image_DisplayScaled(image, NULL, &position, NULL);
		if (position.y < 0.0f) {
			position.y = 0.0f;
			Gods98::Image_DisplayScaled(infoGlobs.OverFlowImage, NULL, &position, NULL);
			return;
		}
		Gods98::Font_PrintF(Interface_GetFont(), (sint32)position.x + 2, (sint32)position.y + 10,
			"%i", ((sint32*)message)[1]);
		position.y -= (real32)(sint32)image->height;
	}
}

// <LegoRR.exe @0041a080>
void __cdecl LegoRR::Info_DrawPanel(real32 elapsedAbs)
{
	if ((infoGlobs.flags & INFO_GLOB_FLAG_UNK_1) == 0 || infoGlobs.infoMessageCount <= 0) {
		if ((panelGlobs.panelTable[Panel_Information].flags & PANEL_FLAG_CLOSED) == 0)
			Panel_ToggleOpenClosed(Panel_Information);
	}
	else {
		if ((panelGlobs.panelTable[Panel_Information].flags & PANEL_FLAG_OPEN) == 0)
			Panel_ToggleOpenClosed(Panel_Information);
		if ((infoGlobs.flags & INFO_GLOB_FLAG_UNK_2) != 0) {
			Panel_TextWindow_Clear(panelGlobs.infoTextWnd);
			uint32 len;
			char* msg = infoGlobs.infoMessageTable[0].instance->text;
			if (msg == NULL)
				msg = (char*)infoGlobs.infoDataTable[infoGlobs.infoMessageTable[0].infoType].text;
			len = strlen(msg);
			if ((uint8)msg[len + 1] > 0) {
				Panel_TextWindow_PrintF(panelGlobs.infoTextWnd, msg, (uint32)(uint8)msg[len + 2],
					(uint32)(uint8)msg[len + 3], (uint32)(uint8)msg[len + 4],
					(uint32)(uint8)msg[len + 5], (uint32)(uint8)msg[len + 6]);
			}
			else {
				Panel_TextWindow_PrintF(panelGlobs.infoTextWnd, msg);
			}
			Panel_TextWindow_Update(panelGlobs.infoTextWnd, infoGlobs.int_6ec, elapsedAbs);
			Info_UpdateTextScrollRange();
			infoGlobs.flags &= ~INFO_GLOB_FLAG_UNK_2;
		}
	}
	Panel_TextWindow_Update(panelGlobs.infoTextWnd, infoGlobs.int_6ec, elapsedAbs);
}

// <LegoRR.exe @0041a1a0>
bool32 __cdecl LegoRR::Info_HandleMouse(sint32 mouseX, sint32 mouseY, bool32 leftReleased)
{
	for (uint32 i = 0; i < infoGlobs.infoMessageCount; i++) {
		void* image = infoGlobs.infoDataTable[infoGlobs.infoMessageTable[i].infoType].ptr_4;
		sint32 width = *(sint32*)((uint8*)image + 4);
		sint32 height = *(sint32*)((uint8*)image + 8);

		if (mouseX >= 0 && mouseX <= width) {
			if (mouseY >= (sint32)infoGlobs.infoMessageTable[i].float_10 &&
				mouseY <= height + (sint32)infoGlobs.infoMessageTable[i].float_10)
			{
				if (leftReleased != FALSE) {
					if ((infoGlobs.flags & INFO_GLOB_FLAG_UNK_1) != 0 && i == 0) {
						Panel_ToggleOpenClosed(Panel_Information);
						infoGlobs.flags &= ~INFO_GLOB_FLAG_UNK_1;
						return TRUE;
					}
					Info_UpdateMessage(i);
				}
				return TRUE;
			}
		}
	}
	return FALSE;
}

// <LegoRR.exe @0041a250>
void __cdecl LegoRR::Info_UpdateTextScrollRange(void)
{
	uint32 linesCount, linesCapacity;
	Panel_TextWindow_GetInfo(panelGlobs.infoTextWnd, &linesCount, &linesCapacity);
	sint32 available = (sint32)linesCount - (sint32)linesCapacity;
	if (available < 0)
		available = 0;
	ScrollInfo_SetSubStruct28_Fields1C_20(FALSE, available, 0);
	Info_UpdateInt6EC_FromScrollInfo();
}

// <LegoRR.exe @0041a290>
void __cdecl LegoRR::Info_UpdateInt6EC_FromScrollInfo(void)
{
	sint32 first, second;
	ScrollInfo_GetSubStruct28_Fields1C_20(FALSE, &first, &second);
	infoGlobs.int_6ec = first - second;
}

// <LegoRR.exe @0041a2c0>
void __cdecl LegoRR::Info_UpdateTimers(real32 elapsed)
{
	real32* p = &infoGlobs.infoDataTable[0].float_c;
	do {
		if (*p > 0.0f)
			*p = *p - elapsed;
		p += 5;
	} while (p < &infoGlobs.infoMessageTable[0].float_c);
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @004dcd4c>
__declspec(selectany) char unused_004dcd4c[4] = { 0 };
}
