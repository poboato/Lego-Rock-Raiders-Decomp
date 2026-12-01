#pragma once

#include "../common.h"

#include "geometry.h"

#pragma region Colour Structs

/// TODO: Add `r`, `g`, `b`, `a` field aliases to all colours. They're much cleaner.

struct ColourRGBI {
	union {
		struct {
			/*0,4*/ uint32 r;
			/*4,4*/ uint32 g;
			/*8,4*/ uint32 b;
			/*c*/
		};
		/*0,c*/ uint32 channels[3];
		/*c*/
	};
}; assert_sizeof_at(ColourRGBI, 0xc, 23);

struct ColourRGBF {
	union {
		struct {
			/*0,4*/ real32 r;
			/*4,4*/ real32 g;
			/*8,4*/ real32 b;
			/*c*/
		};
		/*0,c*/		Vector3F xyz;
		/*0,c*/		real32 channels[3];
		/*c*/
	};
}; assert_sizeof_at(ColourRGBF, 0xc, 38);

struct ColourRGBAI {
	union {
		struct {
			/*00,4*/ uint32 r;
			/*04,4*/ uint32 g;
			/*08,4*/ uint32 b;
			/*0c,4*/ uint32 a;
			/*10*/
		};
		/*00,c*/	ColourRGBI rgb;
		/*00,10*/	uint32 channels[4];
		/*10*/
	};
}; assert_sizeof_at(ColourRGBAI, 0x10, 54);

struct ColourRGBAF {
	union {
		struct {
			/*00,4*/ real32 r;
			/*04,4*/ real32 g;
			/*08,4*/ real32 b;
			/*0c,4*/ real32 a;
			/*10*/
		};
		/*00,c*/	ColourRGBF rgb;
		/*00,c*/	Vector3F xyz;
		/*00,10*/	Vector4F xyzw;
		/*00,10*/	real32 channels[4];
		/*10*/
	};
}; assert_sizeof_at(ColourRGBAF, 0x10, 72);

#pragma pack(push, 1)

// 24-bit packed RGB-ordered colour channels
struct ColourRGBPacked {
	union {
		struct {
			/*0,1*/ uint8 r;
			/*1,1*/ uint8 g;
			/*2,1*/ uint8 b;
			/*3*/
		};
		/*0,3*/ uint8 channels[3];
		/*3*/
	};
}; assert_sizeof_at(ColourRGBPacked, 0x3, 89);

// 32-bit packed RGBA-ordered colour channels
struct ColourRGBAPacked {
	union {
		struct {
			/*0,1*/ uint8 r;
			/*1,1*/ uint8 g;
			/*2,1*/ uint8 b;
			/*3,1*/ uint8 a;
			/*4*/
		};
		/*0,4*/ uint8 channels[4];
		/*0,4*/ uint32 rgbaColour;
		/*4*/
	};
	
}; assert_sizeof_at(ColourRGBAPacked, 0x4, 106);

// 24-bit packed BGR-ordered colour channels
struct ColourBGRPacked {
	union {
		struct {
			/*0,1*/ uint8 b;
			/*1,1*/ uint8 g;
			/*2,1*/ uint8 r;
			/*3*/
		};
		/*0,3*/ uint8 channels[3];
		/*3*/
	};
}; assert_sizeof_at(ColourBGRPacked, 0x3, 121);

// 32-bit packed BGRA-ordered colour channels
struct ColourBGRAPacked {
	union {
		struct {
			/*0,1*/ uint8 b;
			/*1,1*/ uint8 g;
			/*2,1*/ uint8 r;
			/*3,1*/ uint8 a;
			/*4*/
		};
		/*0,4*/ uint8 channels[4];
		/*0,4*/ uint32 bgraColour;
		/*4*/
	};
}; assert_sizeof_at(ColourRGBAPacked, 0x4, 137);

#pragma pack(pop)

#pragma endregion
