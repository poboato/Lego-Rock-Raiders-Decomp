// MeshLOD.cpp : 
//

#include "../Gods98/Utils.h"

#include "MeshLOD.h"

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @004519b0>

LegoRR::MeshLOD* __cdecl LegoRR::MeshLOD_Create(OPTIONAL MeshLOD* prevMeshLOD, const char* partName, const char* dirname, const char* meshName, uint32 setID)
{
	char fname[256];
	std::sprintf(fname, "%s\\%s", dirname, meshName);

	Gods98::Container* cont = Gods98::Container_Load(nullptr, fname, CONTAINER_LWOSTRING, true);
	if (cont == nullptr) {
		cont = Gods98::Container_Load(nullptr, fname, CONTAINER_MESHSTRING, true);
	}
	if (cont != nullptr) {
		MeshLOD* newMeshLOD = static_cast<MeshLOD*>(Gods98::Mem_Alloc(sizeof(MeshLOD)));
		newMeshLOD->flags = MESHLOD_FLAG_MEMBLOCK;
		if (prevMeshLOD != nullptr) {
			prevMeshLOD->next = newMeshLOD;
		}
		newMeshLOD->contMeshOrigin = cont;
		newMeshLOD->next = nullptr;
		newMeshLOD->setID = setID;
		newMeshLOD->partName = static_cast<char*>(Gods98::Mem_Alloc(std::strlen(partName) + 1));
		std::strcpy(newMeshLOD->partName, partName);
		newMeshLOD->contMeshTarget = nullptr;
		return newMeshLOD;
	}
	return nullptr;
}

// <LegoRR.exe @00451ab0>

LegoRR::MeshLOD* __cdecl LegoRR::MeshLOD_CreateEmpty(OPTIONAL MeshLOD* prevMeshLOD, const char* partName, uint32 setID)
{
	MeshLOD* newMeshLOD = static_cast<MeshLOD*>(Gods98::Mem_Alloc(sizeof(MeshLOD)));
	newMeshLOD->flags = MESHLOD_FLAG_MEMBLOCK;
	if (prevMeshLOD != nullptr) {
		prevMeshLOD->next = newMeshLOD;
	}
	newMeshLOD->setID = setID;
	newMeshLOD->next = nullptr;
	newMeshLOD->contMeshOrigin = nullptr;
	newMeshLOD->partName = static_cast<char*>(Gods98::Mem_Alloc(std::strlen(partName) + 1));
	std::strcpy(newMeshLOD->partName, partName);
	newMeshLOD->contMeshTarget = nullptr;
	return newMeshLOD;
}

// <LegoRR.exe @00451b30>
LegoRR::MeshLOD* __cdecl LegoRR::MeshLOD_Clone(IN MeshLOD* srcMeshLOD)
{
	int count = 0;
	for (MeshLOD* srcItem = srcMeshLOD; srcItem != nullptr; srcItem = srcItem->next) {
		count++;
	}
	if (count != 0) {
		MeshLOD* clonedMeshLOD = static_cast<MeshLOD*>(Gods98::Mem_Alloc(count * sizeof(MeshLOD)));
		int i = 0;
		for (MeshLOD* srcItem = srcMeshLOD; srcItem != nullptr; srcItem = srcItem->next) {
			clonedMeshLOD[i] = *srcItem;
			clonedMeshLOD[i].contMeshTarget = nullptr;
			clonedMeshLOD[i].flags &= ~MESHLOD_FLAG_MEMBLOCK;
			clonedMeshLOD[i].flags |= MESHLOD_FLAG_CLONED;
			clonedMeshLOD[i].next = &clonedMeshLOD[i + 1];
			i++;
		}
		clonedMeshLOD->flags |= MESHLOD_FLAG_MEMBLOCK;
		clonedMeshLOD[i - 1].next = nullptr;
		return clonedMeshLOD;
	}
	return nullptr;
}

// <LegoRR.exe @00451bc0>
void __cdecl LegoRR::MeshLOD_SwapTarget(MeshLOD* meshLOD, Gods98::Container* contActTarget, bool32 restore, uint32 setID)
{
	for (MeshLOD* item = meshLOD; item != nullptr; item = item->next) {
		if (setID == item->setID) {
			// Lazy load (lookup) the target part container.
			if (item->contMeshTarget == nullptr) {
				const char* partName = Gods98::Container_FormatPartName(contActTarget, item->partName, nullptr);
				item->contMeshTarget = Gods98::Container_SearchTree(contActTarget, partName, Gods98::Container_SearchMode::FirstMatch, nullptr);
			}

			// Swap the part container from or back to.
			if (item->contMeshTarget != nullptr) {
				// Interestingly, it's valid for the origin parameter to be null.
				Gods98::Container_Mesh_Swap(item->contMeshTarget, item->contMeshOrigin, restore);
			}
		}
	}
}

// <LegoRR.exe @00451c30>
void __cdecl LegoRR::MeshLOD_RemoveTargets(MeshLOD* meshLOD)
{
	for (MeshLOD* item = meshLOD; item != nullptr; item = item->next) {

			item->contMeshTarget = nullptr;
		}

}

// <LegoRR.exe @00451c50>

void __cdecl LegoRR::MeshLOD_Free(MeshLOD* meshLOD)
{
	// The last item that was a contiguous memory block. Used to splice out non-allocations.
	MeshLOD* lastMemItem = nullptr;

	for (MeshLOD* item = meshLOD; item != nullptr; item = item->next) {
		// Clean up resources attached to and owned by this item.
		if (!(item->flags & MESHLOD_FLAG_CLONED)) {
			// Clones do not hold ownership over this data.
			if (item->partName != nullptr) {
				Gods98::Mem_Free(item->partName);
			}
			if (item->contMeshOrigin != nullptr) {
				Gods98::Container_Remove(item->contMeshOrigin);
			}
		}

		if (item->flags & MESHLOD_FLAG_MEMBLOCK) {
			lastMemItem = item;
		} else {
			// Splice out items that are not the start of a contiguous memory block.
			// We need to do this so that freeing an entire block won't remove our links to the following memory blocks.
			if (lastMemItem != nullptr) {
				lastMemItem->next = item->next;
			}
		}
	}

	// Free all memory blocks using the spliced linked list of only memory blocks.
	if (lastMemItem != nullptr) {
		for (MeshLOD* item = meshLOD; item != nullptr; ) {
			MeshLOD* nextItem = item->next;
			Gods98::Mem_Free(item);
			item = nextItem;
		}
	}
}

#pragma endregion
