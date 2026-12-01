// PTL.cpp : 
//

#include "../Gods98/Config.h"
#include "../Gods98/Errors.h"
#include "../Gods98/Memory.h"
#include "../Gods98/Utils.h"

#include "LegoObject.h"
#include "Lego.h"

#include "Message.h"
#include "PTL.h"

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace LegoRR {
// <LegoRR.exe @00555be0>
__declspec(selectany) PTL_Globs ptlGlobs = { 0 };
}

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe @0045d7e0>

bool32 __cdecl LegoRR::PTL_Initialise(const char* fname, const char* gameName)
{
    ptlGlobs.count = 0;

    Gods98::Config* ptl = Gods98::Config_Load(fname);
    if (ptl != nullptr) {
        const Gods98::Config* prop = Gods98::Config_FindArray(ptl, gameName);
        while (prop != nullptr) {
            uint32* e = (uint32*)&ptlGlobs.table[ptlGlobs.count];
            ptlGlobs.count++;

            e[0] = Message_ParsePTLName(prop->itemName);
            e[1] = Message_ParsePTLName(prop->dataString);
            prop = Gods98::Config_GetNextItem(prop);
        }

        Gods98::Config_Free(ptl);
        return true;
    }
    return false;
}

// <LegoRR.exe @0045d870>
void __cdecl LegoRR::PTL_TranslateEvent(IN OUT Message_Event* message)
{
    for (uint32 i = 0; i < ptlGlobs.count; i++) {
        uint32* e = (uint32*)&ptlGlobs.table[i];
        if (message->type == e[0]) {
            message->type = (Message_Type)e[1];
            return;
        }
    }
    // No translation, use the original event message type.
}

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace LegoRR
{
// <LegoRR.exe @00555d24>
__declspec(selectany) char unused_00555d24[28] = { 0 };
}
