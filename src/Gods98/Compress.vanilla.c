#include "vanilla_c.h"
#include <stdlib.h>



/* vcmatch-c @0049ca80 */
// <LegoRR.exe @0049c7c0>
uint32 __cdecl RNC_Uncompress(const void* bufferIn, void** bufferOut)
{
	/* Stock byte-swaps the big-endian size with shifts and adds, and frees on the failure branch first. */
	struct RNCU_Header { char signature[3]; unsigned char compression; uint32 beOrigSize; };
	extern short __cdecl _RNC_Uncompress(const void* bufferIn, void* bufferOut);
	const struct RNCU_Header* hdr = (const struct RNCU_Header*)bufferIn;
	uint32 size = hdr->beOrigSize;
	uint32 origSize = (size << 24) + ((size & 0xff00) << 8) + ((size >> 8) & 0xff00) + (size >> 24);
	void* newBufferOut;

	if (bufferOut == NULL) return origSize;
	if ((newBufferOut = malloc(origSize)) != NULL) {
		if (_RNC_Uncompress(bufferIn, newBufferOut) != 0) {
			free(newBufferOut);
			return 0;
		}
		*bufferOut = newBufferOut;
		return origSize;
	}
	return 0;
}
/* end @0049ca80 */

/* the RNC bit count (Compress.cpp reads it as a byte) */
// <LegoRR.exe @00557d68>
uint8 rncBitCount = 0;

/* vcmatch-c @0049cf30 */
// <LegoRR.exe @0049cc70>
void __cdecl RNC_BitStreamInit(const void* bufferIn, void* bufferOut)
{
	/* Input is stored before Output, and the big-endian size is swapped after BitCount is
	   cleared; VC5 then spills the size into bufferIn's dead stack slot to read its third byte. */
	struct RNC_Header { char signature[3]; unsigned char compression; uint32 beOrigSize; uint8 reserved[10]; uint8 data[1]; };
	struct RNC_Globs { uint8 pad1[0x314]; const uint8* Input; uint8* Output; uint8 pad2[8]; const uint8* OutputEnd; };
	extern struct RNC_Globs rncGlobs;
	extern uint8 rncBitCount;
	const struct RNC_Header* hdr = (const struct RNC_Header*)bufferIn;
	uint32 size;

	rncGlobs.Input = hdr->data;
	rncGlobs.Output = (uint8*)bufferOut;
	size = hdr->beOrigSize;
	rncBitCount = 0;
	rncGlobs.OutputEnd = (uint8*)bufferOut + (((((size << 8) + ((size >> 8) & 0xff)) << 8) + ((size >> 16) & 0xff)) << 8) + (size >> 24);
}
/* end @0049cf30 */
