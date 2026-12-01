#pragma once

#include "../common.h"

#pragma region Geometry enums

enum Direction : sint32
{
	DIRECTION__INVALID = -1,

	DIRECTION_UP     = 0,
	DIRECTION_RIGHT  = 1,
	DIRECTION_DOWN   = 2,
	DIRECTION_LEFT   = 3,

	DIRECTION__COUNT = 4,
};
assert_sizeof_at(Direction, 0x4, 19);

enum DirectionFlags : uint32 // [LegoRR/Lego.c|flags:0x4|type:uint]
{
	DIRECTION_FLAG_NONE = 0,
	DIRECTION_FLAG_N    = 0x1,
	DIRECTION_FLAG_E    = 0x2,
	DIRECTION_FLAG_NE   = 0x3,
	DIRECTION_FLAG_S    = 0x4,
	DIRECTION_FLAG_NS   = 0x5,
	DIRECTION_FLAG_SE   = 0x6,
	DIRECTION_FLAG_NSE  = 0x7,
	DIRECTION_FLAG_W    = 0x8,
	DIRECTION_FLAG_NW   = 0x9,
	DIRECTION_FLAG_EW   = 0xa,
	DIRECTION_FLAG_NEW  = 0xb,
	DIRECTION_FLAG_SW   = 0xc,
	DIRECTION_FLAG_NSW  = 0xd,
	DIRECTION_FLAG_SEW  = 0xe,
	DIRECTION_FLAG_NSEW = 0xf,
};
flags_enum(DirectionFlags); assert_sizeof_at(DirectionFlags, 0x4, 41);

#define DirectionWrap(d)			((Direction)((uint32)(d) & 0x3))

#define DirectionRotateCW(d, n)		DirectionWrap((sint32)(d) + (sint32)(n))
#define DirectionRotateCCW(d, n)	DirectionWrap((sint32)(d) - (sint32)(n))

#define DirectionCW(d)				DirectionRotateCW(d, 1)
#define DirectionFlip(d)			DirectionRotateCW(d, 2)
#define DirectionCCW(d)				DirectionRotateCW(d, 3)

#define DirectionToFlag(d)			((DirectionFlags)(1 << (uint32)(d)))
#define DirectionTestFlag(f, d)		((DirectionFlags)(f) & DirectionToFlag(d))

#pragma endregion

#pragma region Geometry structs

#pragma pack(push, 1)

struct Coord2B {
	/*0,1*/ uint8 x;
	/*1,1*/ uint8 y;
	/*2*/
}; assert_sizeof_at(Coord2B, 0x2, 67);

#pragma pack(pop)

// COORD
struct Coord2I {
	/*0,2*/ sint16 x;
	/*2,2*/ sint16 y;
	/*4*/
}; assert_sizeof_at(Coord2I, 0x4, 77);

// COORD (unsigned)
struct Coord2U {
	/*0,2*/ uint16 x;
	/*2,2*/ uint16 y;
	/*4*/
}; assert_sizeof_at(Coord2U, 0x4, 84);

// POINT
struct Point2I {
	union {
		struct {
			/*0,4*/ sint32 x;
			/*4,4*/ sint32 y;
			/*8*/
		};
		/*0,8*/		sint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Point2I, 0x8, 98);

struct Point2U {
	union {
		struct {
			/*0,4*/ uint32 x;
			/*4,4*/ uint32 y;
			/*8*/
		};
		/*0,8*/		uint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Point2U, 0x8, 110);

// (VECTOR2D)
struct Point2F {
	union {
		struct {
			/*0,4*/ real32 x;
			/*4,4*/ real32 y;
			/*8*/
		};
		/*0,8*/		real32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Point2F, 0x8, 124);

//typedef Point2F Vector2F;

// D3DVECTOR (VECTOR3D)
struct Vector3F {
	union {
		struct {
			/*0,4*/ real32 x;
			/*4,4*/ real32 y;
			/*8,4*/ real32 z;
			/*c*/
		};
		/*0,8*/		Point2F xy;
		/*0,c*/		real32 values[3];
		/*c*/
	};
}; assert_sizeof_at(Vector3F, 0xc, 142);

// D3DRMVECTOR4D (VECTOR4D)
struct Vector4F {
	union {
		struct {
			/*00,4*/ real32 x;
			/*04,4*/ real32 y;
			/*08,4*/ real32 z;
			/*0c,4*/ real32 w;
			/*10*/
		};
		/*00,8*/	Point2F xy;
		/*00,c*/	Vector3F xyz;
		/*00,10*/	real32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Vector4F, 0x10, 160);

// (MATRIX3D)
struct Matrix3F {
	union {
		/*0,24*/ real32 m[3][3];
		/*0,24*/ Vector3F v[3];
		/*24*/
	};
}; assert_sizeof_at(Matrix3F, 0x24, 170);

// D3DMATRIX, D3DRMMATRIX4D (MATRIX4D)
struct Matrix4F {
	union {
		/*0,40*/ real32 m[4][4];
		/*0,40*/ Vector4F v[4];
		/*40*/
	};
}; assert_sizeof_at(Matrix4F, 0x40, 180);

// SIZE
struct Size2I {
	union {
		struct {
			/*0,4*/ sint32 width;
			/*4,4*/ sint32 height;
			/*8*/
		};
		/*0,8*/	Point2I point2;
		/*0,8*/	sint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Size2I, 0x8, 195);

struct Size2U {
	union {
		struct {
			/*0,4*/ uint32 width;
			/*4,4*/ uint32 height;
			/*8*/
		};
		/*0,8*/	Point2U point2;
		/*0,8*/	uint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Size2U, 0x8, 208);

struct Size2F {
	union {
		struct {
			/*0,4*/ real32 width;
			/*4,4*/ real32 height;
			/*8*/
		};
		/*0,8*/	Point2F xy;
		/*0,8*/	real32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Size2F, 0x8, 221);

struct Range2I {
	union {
		struct {
			/*0,4*/ sint32 min;
			/*4,4*/ sint32 max;
			/*8*/
		};
		/*0,8*/	Point2I point2;
		/*0,8*/	sint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Range2I, 0x8, 235);

struct Range2U {
	union {
		struct {
			/*0,4*/ uint32 min;
			/*4,4*/ uint32 max;
			/*8*/
		};
		/*0,8*/	Point2U point2;
		/*0,8*/	uint32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Range2U, 0x8, 248);

struct Range2F {
	union {
		struct {
			/*0,4*/ real32 min;
			/*4,4*/ real32 max;
			/*8*/
		};
		/*0,8*/	Point2F xy;
		/*0,8*/	real32 values[2];
		/*8*/
	};
}; assert_sizeof_at(Range2F, 0x8, 261);

// (point/size rect)
struct Area2I {
	union {
		struct {
			/*00,4*/ sint32 x;
			/*04,4*/ sint32 y;
			/*08,4*/ sint32 width;
			/*0c,4*/ sint32 height;
			/*10*/
		};
		struct {
			/*00,8*/ Point2I point;
			/*08,8*/ Size2I  size;
			/*10*/
		};
		/*00,10*/	sint32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Area2I, 0x10, 282);

// (point/size rect)
struct Area2U {
	union {
		struct {
			/*00,4*/ uint32 x;
			/*04,4*/ uint32 y;
			/*08,4*/ uint32 width;
			/*0c,4*/ uint32 height;
			/*10*/
		};
		struct {
			/*00,8*/ Point2U point;
			/*08,8*/ Size2U  size;
			/*10*/
		};
		/*00,10*/	uint32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Area2U, 0x10, 302);

// (AREA2D, point/size rect)
struct Area2F {
	union {
		struct {
			/*00,4*/ real32 x;
			/*04,4*/ real32 y;
			/*08,4*/ real32 width;
			/*0c,4*/ real32 height;
			/*10*/
		};
		struct {
			/*00,8*/ Point2F point;
			/*08,8*/ Size2F  size;
			/*10*/
		};
		/*00,10*/	real32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Area2F, 0x10, 322);

// RECT (margin rect)
struct Rect2I {
	union {
		struct {
			/*00,4*/ sint32 left;
			/*04,4*/ sint32 top;
			/*08,4*/ sint32 right;
			/*0c,4*/ sint32 bottom;
			/*10*/
		};
		/*00,10*/	sint32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Rect2I, 0x10, 338);

// (margin rect)
struct Rect2U {
	union {
		struct {
			/*00,4*/ uint32 left;
			/*04,4*/ uint32 top;
			/*08,4*/ uint32 right;
			/*0c,4*/ uint32 bottom;
			/*10*/
		};
		/*00,10*/	uint32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Rect2U, 0x10, 353);

// (margin rect)
struct Rect2F {
	union {
		struct {
			/*00,4*/ real32 left;
			/*04,4*/ real32 top;
			/*08,4*/ real32 right;
			/*0c,4*/ real32 bottom;
			/*10*/
		};
		/*00,10*/	real32 values[4];
		/*10*/
	};
}; assert_sizeof_at(Rect2F, 0x10, 368);

// (min/max rect)
struct Box2I {
	union {
		struct {
			/*00,4*/ sint32 x1;
			/*04,4*/ sint32 y1;
			/*08,4*/ sint32 x2;
			/*0c,4*/ sint32 y2;
			/*10*/
		};
		struct {
			/*00,8*/ Point2I min;
			/*08,8*/ Point2I max;
			/*10*/
		};
	};
}; assert_sizeof_at(Box2I, 0x10, 387);

// (min/max rect)
struct Box2U {
	union {
		struct {
			/*00,4*/ uint32 x1;
			/*04,4*/ uint32 y1;
			/*08,4*/ uint32 x2;
			/*0c,4*/ uint32 y2;
			/*10*/
		};
		struct {
			/*00,8*/ Point2U min;
			/*08,8*/ Point2U max;
			/*10*/
		};
	};
}; assert_sizeof_at(Box2U, 0x10, 405);

// (min/max rect)
struct Box2F {
	union {
		struct {
			/*00,4*/ real32 x1;
			/*04,4*/ real32 y1;
			/*08,4*/ real32 x2;
			/*0c,4*/ real32 y2;
			/*10*/
		};
		struct {
			/*00,8*/ Point2F min;
			/*08,8*/ Point2F max;
			/*10*/
		};
	};
}; assert_sizeof_at(Box2F, 0x10, 423);

// (BOX3D, min/max rect)
struct Box3F {
	/*00,c*/ Vector3F min;
	/*0c,c*/ Vector3F max;
	/*18*/
}; assert_sizeof_at(Box3F, 0x18, 431);

// D3DRMVERTEX (VERTEX3D)
struct Vertex {
	/*00,c*/ Vector3F position;
	/*0c,c*/ Vector3F normal;
	/*18,8*/ union {
		struct {
			/*18,4*/ real32 tu;
			/*1c,4*/ real32 tv;
		};
		/*18,8*/	Point2F tuv;
	};
	/*20,4*/ uint32 colour;
	/*24*/
}; assert_sizeof_at(Vertex, 0x24, 447);

#pragma endregion
