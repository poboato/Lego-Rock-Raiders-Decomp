// Compress.h : Rob Northern Compression (RNC) module header. This is supported
//              by Wad files as an optional storage method.
//
/// APIS: -
/// DEPENDENCIES: -
/// DEPENDENTS: Wad

// It's assumed that this module was written in assembly, as most of the register
//  usage behavior is optimized to make a lot of assumptions for usage of DWORD/WORD
//  sizes. Also some registers are reserved in ways that one wouldn't expect from a
//  C compiler.

#pragma once

#include "../common.h"

namespace Gods98
{; // !<---

/**********************************************************************************
 ******** Typedefs
 **********************************************************************************/

#pragma region Typedefs

// Informative typedefs for integers stored in Big Endian byte order.
typedef uint16 be_uint16;
typedef uint32 be_uint32;

#pragma endregion

/**********************************************************************************
 ******** Constants
 **********************************************************************************/

#pragma region Constants

// Constant only used during Compress (not Uncompress)
#define COMPRESSION_UNPACK_BUFFER_EXTEND 20000

#pragma endregion

/**********************************************************************************
 ******** Enumerations
 **********************************************************************************/

#pragma region Enums

enum class RNCError : sint16
{
	INVALIDCOMPRESSION = -2,
	INVALIDFILE        = -1,
	OK                 = 0,
};
assert_sizeof_at(RNCError, 0x2, 56);

enum class RNCCompression : uint8
{
	RNC_COMPRESS_STORE = 0,
	RNC_COMPRESS_BEST  = 1,
	RNC_COMPRESS_FAST  = 2,
};
assert_sizeof_at(RNCCompression, 0x1, 65);

#pragma endregion

/**********************************************************************************
 ******** Structures
 **********************************************************************************/

#pragma region Structs

#pragma pack(push, 1)

// <https://segaretro.org/Rob_Northen_compression>
// BIG ENDIAN byte order!!!!
struct RNC_Header
{
	/*00,3*/ char signature[3]; // "RNC"
	/*03,1*/ RNCCompression compression; // 1 or 2
	/*04,4*/ be_uint32 beOrigSize;
	/*08,4*/ be_uint32 bePackedSize;
	/*0c,2*/ be_uint16 beOrigCRC;
	/*0e,2*/ be_uint16 bePackedCRC; // Checksum of the RNC data
	/*10,1*/ uint8 leeway; // Difference between compressed and uncompressed data in largest pack chunk (if larger than decompressed data)
	/*11,1*/ uint8 packChunks; // Amount of pack chunks
	/*12*/
	/*....*/ uint8 data[1]; // (dummy)
	/*13*/
};
assert_sizeof_at(RNC_Header, 0x12 + 0x1, 93); // + 0x1 for dummy data[] access

#pragma pack(pop)

struct HuffmanLeaf
{
	/*00,4*/ uint32 value_1;
	/*04,2*/ uint16 count_1;
	/*06,2*/ //<uint16 padding1;>
	/*08,4*/ uint32 value_2;
	/*0c,2*/ uint16 count_2; // bit_depth
	/*0e,2*/ //<uint16 padding2;>
	/*10*/
};
assert_sizeof_at(HuffmanLeaf, 0x10, 108);

struct RNC_Globs
{
	// (the bit count, never greater than 16, is a byte global of its own right before rncGlobs: rncBitCount in
	//  Compress.cpp; offsets below count from it)
	/*004,14*/ uint32 reserved1[5]; // Probably used for missing compression functions
	/*018,100*/ HuffmanLeaf HuffmanTable_Raw[16];
	/*118,100*/ HuffmanLeaf HuffmanTable_Dst[16];
	/*218,100*/ HuffmanLeaf HuffmanTable_Len[16];
	/*318,4*/ const uint8* Input; // Input ptr at current read position
	/*31c,4*/ uint8* Output;
	/*320,1*/ uint8 ByteBuffer; // M2 bit buffer "fast" (1-byte)
	/*323,3*/ //<uint8 padding2[3];>
	/*324,4*/ uint32 BitBuffer; // M1 bit buffer "best" (4-byte int, but should only ever be 2-bytes)
	/*328,4*/ const uint8* OutputEnd;
	/*32c*/
};
assert_sizeof_at(RNC_Globs, 0x328, 127);

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

// <LegoRR.exe @00557d68>
extern RNC_Globs rncGlobs;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// bufferOut is allocated by this function, and must be freed using the same memory management method.
// <LegoRR.exe @0049c7c0>
uint32 __cdecl RNC_Uncompress(IN const void* bufferIn, OUT void** bufferOut);

// Expects an allocated bufferOut of the required size
// <LegoRR.exe @0049c840>
RNCError __cdecl _RNC_Uncompress(IN const void* bufferIn, OUT void* bufferOut);

// From here on, "M1" and "M2" prefixes denote functions exclusive to an unpacking
//  method 1 or 2 ("best" or "fast").

// <LegoRR.exe @0049c8e0>
RNCError __cdecl RNC_M1_Uncompress(IN const void* bufferIn, OUT void* bufferOut);

// <LegoRR.exe @0049ca60>
RNCError __cdecl RNC_M2_Uncompress(IN const void* bufferIn, OUT void* bufferOut);

// <LegoRR.exe @0049cc70>
void __cdecl RNC_BitStreamInit(const void* bufferIn, void* bufferOut);

// <LegoRR.exe @0049ccc0>
uint32 __cdecl RNC_M1_BitStreamAdvance(uint8 bits);

// <LegoRR.exe @0049cd30>
uint32 __cdecl RNC_M2_BitStreamAdvance(uint8 bits);

// <LegoRR.exe @0049cd90>
void __cdecl RNC_M1_ReadHuffmanTable(HuffmanLeaf* table, uint8 bits);

// <LegoRR.exe @0049ce00>
uint16 __cdecl RNC_M1_ReadHuffman(HuffmanLeaf* table);

// <LegoRR.exe @0049ce70>
uint16 __cdecl RNC_M2_ReadLengthCode(void);

// <LegoRR.exe @0049ceb0>
uint16 __cdecl RNC_M2_ReadOffsetCode(void);

// <LegoRR.exe @0049cf50>
void __cdecl RNC_M1_HuffmanReset(HuffmanLeaf* table, uint8 bits);

// <LegoRR.exe @0049cf90>
void __cdecl RNC_M1_HuffmanAssignValues(HuffmanLeaf* table, uint8 bits);

// <LegoRR.exe @0049d000>
uint32 __cdecl RNC_M1_MirrorBits(uint32 value, uint8 bits);

#pragma endregion

}
