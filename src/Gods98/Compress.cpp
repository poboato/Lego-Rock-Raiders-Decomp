// Compress.cpp : 
//

#include "Errors.h"

#include "Compress.h"

/**********************************************************************************
 ******** Macro Functions
 **********************************************************************************/

#pragma region Macros

// <https://docs.microsoft.com/en-us/cpp/c-runtime-library/reference/byteswap-uint64-byteswap-ulong-byteswap-ushort?view=msvc-160>
#define BE_uint16(val) ((uint16)_byteswap_ushort((val)))
#define BE_uint32(val) ((uint32)_byteswap_ulong((val)))

// shorthand for an N-bit mask applied to a value
#define RNC_Mask(bits, value) (((1 << ((bits) & 0x1f)) - 1U) & (value))

// Extra safety bounds checking (only half-implemented for Method1)
#define RNC_BOUNDS_CHECKING

// Call the original uncompress functions when defined
//#define RNC_NATIVE_UNCOMPRESS

#pragma endregion

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// <LegoRR.exe @00557d6c>
__declspec(selectany) RNC_Globs rncGlobs = { 0 };
}

// The bit count is a byte global of its own, right before rncGlobs, defined with RNC_BitStreamInit in
// Compress.vanilla.c: RNC_M1_Uncompress reads it as a byte (xor ecx,ecx; mov cl,[...]), which VC5 only emits
// for a global defined in another file (a global defined here is read as a dword and masked).
extern "C" uint8 rncBitCount;

#pragma endregion

/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

//#pragma optimize("", off)

// Expects an allocated bufferOut of the required size
// <LegoRR.exe @0049c840>

Gods98::RNCError __cdecl Gods98::_RNC_Uncompress(IN const void* bufferIn, OUT void* bufferOut)
{
	const RNC_Header* hdr = (const RNC_Header*)bufferIn;
	uint16 result;

	// check compression signature
	if (std::strncmp(hdr->signature, "RNC", 3) != 0)
		return RNCError::INVALIDFILE /*-1*/;

	switch (hdr->compression) {
	case RNCCompression::RNC_COMPRESS_STORE /*0*/:
	{
		uint32 beOrigSize = (uint32)hdr->beOrigSize;
		uint32 origSize = (((((beOrigSize >> 8) & 0xff) + beOrigSize * 0x100) * 0x100 +
			((beOrigSize >> 0x10) & 0xff)) * 0x100) + (beOrigSize >> 0x18);
		std::memcpy(bufferOut, (const uint8*)hdr->data, origSize);
		result = (uint16)RNCError::OK /*0*/;
		break;
	}

	case RNCCompression::RNC_COMPRESS_BEST /*1*/:
		result = (uint16)RNC_M1_Uncompress(bufferIn, bufferOut);
		break;

	case RNCCompression::RNC_COMPRESS_FAST /*2*/:
		result = (uint16)RNC_M2_Uncompress(bufferIn, bufferOut);
		break;

	default:
		result = (uint16)RNCError::INVALIDCOMPRESSION /*-2*/;
		break;
	}
	return (RNCError)result;
}

//#pragma optimize("", on)

// <LegoRR.exe @0049c8e0>
Gods98::RNCError __cdecl Gods98::RNC_M1_Uncompress(IN const void* bufferIn, OUT void* bufferOut)
{

	// Stock 0x0049c8e0: no data/copy flag. Each pass of the inner loop does a data run, refills the
	// bit buffer, counts the run down, then does a copy run. Lengths are 16-bit `while (len--)` loops.
	uint16 runCount, len;
	const uint8* prev;

	RNC_BitStreamInit(bufferIn, bufferOut);
	RNC_M1_BitStreamAdvance(2); // skip the first 2 bits

	while (rncGlobs.Output < rncGlobs.OutputEnd) {
		RNC_M1_ReadHuffmanTable(rncGlobs.HuffmanTable_Raw, 16);
		RNC_M1_ReadHuffmanTable(rncGlobs.HuffmanTable_Dst, 16);
		RNC_M1_ReadHuffmanTable(rncGlobs.HuffmanTable_Len, 16);
		runCount = (uint16)RNC_M1_BitStreamAdvance(16);
		for (;;) {
			////// DATA RUN //////
			len = RNC_M1_ReadHuffman(rncGlobs.HuffmanTable_Raw);
			while (len--) {
				*rncGlobs.Output++ = *rncGlobs.Input++;
			}
			// Refill: next 24 input bits above the bits still held (stock adds, it does not or).
			rncGlobs.BitBuffer = ((((((uint32)rncGlobs.Input[2] << 8) + rncGlobs.Input[1]) << 8) + rncGlobs.Input[0]) << rncBitCount) + (((1 << rncBitCount) - 1) & rncGlobs.BitBuffer);
			if (--runCount == 0) break;

			////// COPY RUN //////
			prev = rncGlobs.Output - RNC_M1_ReadHuffman(rncGlobs.HuffmanTable_Dst) - 1; // minimum of -1 offset
			len = (uint16)(RNC_M1_ReadHuffman(rncGlobs.HuffmanTable_Len) + 2); // copy a minimum of 2 bytes
			while (len--) {
				*rncGlobs.Output++ = *prev++; // overlapped copy
			}
		}
	}
	return RNCError::OK;

}

// <LegoRR.exe @0049ca60>
Gods98::RNCError __cdecl Gods98::RNC_M2_Uncompress(IN const void* bufferIn, OUT void* bufferOut)
{

	// Stock 0x0049ca60: literal bytes while the next bit is 0, then one copy/data run per pass.
	// A long-form length byte of 0 ends the chunk (one more bit is skipped).
	uint16 len, offset;
	const uint8* prev;

	RNC_BitStreamInit(bufferIn, bufferOut);
	RNC_M2_BitStreamAdvance(2); // skip the first 2 bits

	while (rncGlobs.Output < rncGlobs.OutputEnd) {
		for (;;) {
			while (!(uint16)RNC_M2_BitStreamAdvance(1)) { // single byte data run //
				*rncGlobs.Output++ = *rncGlobs.Input++;
			}
			if ((uint16)RNC_M2_BitStreamAdvance(1)) { // other copy runs -or- no copy run //
				if (!(uint16)RNC_M2_BitStreamAdvance(1)) {
					len = 2;
					offset = *rncGlobs.Input++ + 1;
				}
				else {
					if (!(uint16)RNC_M2_BitStreamAdvance(1)) {
						len = 3;
					}
					else {
						len = *rncGlobs.Input++ + 8;
						if (len == 8) break; // no copy run //
					}
					offset = RNC_M2_ReadOffsetCode();
				}
				prev = rncGlobs.Output - offset;
				while (len--) {
					*rncGlobs.Output++ = *prev++; // overlapped copy
				}
			}
			else { // data run or basic copy run //
				len = RNC_M2_ReadLengthCode();
				if (len == 9) { // 9 is max return from RNC_M2_ReadLengthCode
					len = (uint16)(RNC_M2_BitStreamAdvance(4) * 4 + 12);
					while (len--) {
						*rncGlobs.Output++ = *rncGlobs.Input++;
					}
				}
				else {
					// The call sits inside the subtraction: VC5 then keeps the pointer in eax.
					prev = rncGlobs.Output - RNC_M2_ReadOffsetCode();
					while (len--) {
						*rncGlobs.Output++ = *prev++;
					}
				}
			}
		}
		RNC_M2_BitStreamAdvance(1); // skip next 1 bit
	}
	return RNCError::OK;

}

// <LegoRR.exe @0049ccc0>
uint32 __cdecl Gods98::RNC_M1_BitStreamAdvance(uint8 bits)
{
	uint32 result = 0;
	uint32 bitmask = 1;
	uint8 old;
	uint8 dl;
	uint32 cl;
	uint32 k;
	const uint8* ptr;

	old = bits;
	bits = (uint8)(bits - 1);
	if (old != 0) {
		dl = rncBitCount;
		cl = rncGlobs.BitBuffer;
		ptr = rncGlobs.Input;
		k = (uint32)bits + 1;
		do {
			if (dl == 0) {
				cl = *(uint32*)ptr;
				ptr = ptr + 2;
				rncGlobs.Input = ptr;
				dl = 16;
			}
			if ((cl & 1) != 0) {
				result = result | bitmask;
			}
			bitmask = bitmask << 1;
			cl = cl >> 1;
			dl = dl - 1;
			k = k - 1;
			rncGlobs.BitBuffer = cl;
			rncBitCount = dl;
		} while (k != 0);
	}
	return result;
}

// <LegoRR.exe @0049cd30>
uint32 __cdecl Gods98::RNC_M2_BitStreamAdvance(uint8 bits)
{
	uint32 result = 0;
	uint8 old;
	uint8 dl;
	uint8 cl;
	int k;

	old = bits;
	bits = (uint8)(bits - 1);
	if (old != 0) {
		dl = rncBitCount;
		cl = rncGlobs.ByteBuffer;
		k = bits + 1;
		do {
			if (dl == 0) {
				cl = *rncGlobs.Input;
				rncGlobs.Input = rncGlobs.Input + 1;
				dl = 8;
			}
			result <<= 1;
			if ((cl & 0x80) != 0) {
				result = result + 1;
			}
			cl = cl << 1;
			dl = dl - 1;
			k = k - 1;
			rncGlobs.ByteBuffer = cl;
			rncBitCount = dl;
		} while (k != 0);
	}
	return result;
}

// <LegoRR.exe @0049cd90>
void __cdecl Gods98::RNC_M1_ReadHuffmanTable(HuffmanLeaf* table, uint8 bits)
{
	uint16 *pCount_2;
	uint32 k;
	
	RNC_M1_HuffmanReset(table, bits);
	bits = (uint8)RNC_M1_BitStreamAdvance(5);
	if (bits != 0) {
		if (0x10 < bits) {
			bits = 0x10;
		}
		if (bits > 0) {
			pCount_2 = &table->count_2;
			k = (uint32)bits;
			do {
				*pCount_2 = (uint16)RNC_M1_BitStreamAdvance(4);
				pCount_2 = pCount_2 + 8;
				k = k - 1;
			} while (k != 0);
		}
		RNC_M1_HuffmanAssignValues(table, bits);
	}
}

// <LegoRR.exe @0049ce00>

uint16 __cdecl Gods98::RNC_M1_ReadHuffman(HuffmanLeaf* table)
{
	uint8 k;
	uint32 edx;
	uint32 esi;
	HuffmanLeaf* p = table;

	edx = rncGlobs.BitBuffer;
	k = 0;
	
	for (;;) {
		uint16 cx = p->count_2;
		if (cx != 0) {
			esi = 1;
			esi = esi << cx;
			uint32 ecx = p->value_2;
			esi = esi - 1;
			esi = esi & edx;
			if (esi == ecx) {
				break;
			}
		}
		p = p + 1;
		k = k + 1;
	}
	
	RNC_M1_BitStreamAdvance((uint8)p->count_2);
	if (k < 2) {
		return (uint16)k;
	}
	uint32 eax = RNC_M1_BitStreamAdvance(k - 1);
	uint32 edx_shift = 1;
	edx_shift = edx_shift << (k - 1);
	eax = eax | edx_shift;
	return (uint16)eax;
}

// <LegoRR.exe @0049ce70>

uint16 __cdecl Gods98::RNC_M2_ReadLengthCode(void)
{
	typedef uint16 (__cdecl* AdvanceFn)(uint8);
	uint16 len = ((AdvanceFn)RNC_M2_BitStreamAdvance)(1) + 4;
	if (((AdvanceFn)RNC_M2_BitStreamAdvance)(1) == 0) {
		return len;
	}
	return (uint16)(((AdvanceFn)RNC_M2_BitStreamAdvance)(1) - 2 + len * 2);
}

// <LegoRR.exe @0049ceb0>

uint16 __cdecl Gods98::RNC_M2_ReadOffsetCode(void)
{
	typedef uint16 (__cdecl* AdvanceFn)(uint8);
	uint16 value = 0;

	if (((AdvanceFn)RNC_M2_BitStreamAdvance)(1)) {
		value = ((AdvanceFn)RNC_M2_BitStreamAdvance)(1);
		if (((AdvanceFn)RNC_M2_BitStreamAdvance)(1)) {
			value = (((AdvanceFn)RNC_M2_BitStreamAdvance)(1) + value * 2) | 0x4;
			if (!((AdvanceFn)RNC_M2_BitStreamAdvance)(1)) {
				value = ((AdvanceFn)RNC_M2_BitStreamAdvance)(1) + value * 2;
			}
		}
		else if (value == 0) {
			value = ((AdvanceFn)RNC_M2_BitStreamAdvance)(1) + 2;
		}
	}

	// +1 for minimum of 1
	return (value << 8) + 1 + (uint16)(*rncGlobs.Input++);
}

// <LegoRR.exe @0049cf50>
void __cdecl Gods98::RNC_M1_HuffmanReset(HuffmanLeaf* table, uint8 bits)
{
	uint32 k;

	if (bits-- != 0) {
		k = (uint32)(bits) + 1;
		do {
			table->value_1 = 0;
			table->count_1 = 0xffff;
			table->value_2 = 0;
			table->count_2 = 0;
			table = table + 1;
			k = k - 1;
		} while (k != 0);
	}
}

// <LegoRR.exe @0049cf90>
void __cdecl Gods98::RNC_M1_HuffmanAssignValues(HuffmanLeaf* table, uint8 bits)
{
	uint16 k;
	uint16 i;
	uint32 value;
	uint32 bitmask;

	for (k = 1, value = 0, bitmask = 0x80000000; k <= 16; k++, bitmask >>= 1) {
		for (i = 0; i < bits; i++) {
			if (table[i].count_2 == k) {
				table[i].value_2 = RNC_M1_MirrorBits(value / bitmask, (uint8)k);
				value += bitmask;
			}
		}
	}
}

// <LegoRR.exe @0049d000>
uint32 __cdecl Gods98::RNC_M1_MirrorBits(uint32 value, uint8 bits)
{
	uint32 result = 0;
	uint32 k;

	if (bits-- != 0) {
		k = (uint32)(bits) + 1;
		do {
			result <<= 1;
			if (value & 0x1)
				result |= 0x1;
			value >>= 1;
			k = k - 1;
		} while (k != 0);
	}
	return result;
}

//#pragma optimize("", on)

#pragma endregion

// Unused by every function on the disc (no name in the exe): the original's unused globals here.
namespace Gods98
{
// <LegoRR.exe @004b2cd4> '............................(),-89<=................'
__declspec(selectany) unsigned char unused_004b2cd4[52] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x08, 0x0a, 0x12, 0x13, 0x16, 0x00, 0x00, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x00, 0x00, 0x06, 0x08, 0x09, 0x15, 0x17, 0x1d, 0x1f, 0x28, 0x29, 0x2c, 0x2d, 0x38, 0x39, 0x3c, 0x3d, 0x01, 0x03, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06 };
// <LegoRR.exe @00557d69>
__declspec(selectany) char unused_00557d69[3] = { 0 };
// <LegoRR.exe @00558094>
__declspec(selectany) char unused_00558094[12] = { 0 };
}
