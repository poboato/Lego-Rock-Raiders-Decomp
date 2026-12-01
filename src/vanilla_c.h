// vanilla_c.h -- base types for the C sidecars (<Module>.vanilla.c, see scripts/vcmatch/vcmatch.py:
// sidecar()). The sidecars hold the original C of functions C++ cannot express; only vcmatch
// compiles them (VC5, /TC). Same sizes as common.h's VC5 branch. Each function declares the
// structs, globals and callees it uses itself: only the fields it touches, at their offsets
// (padding arrays between), checked by the byte match.
#ifndef VANILLA_C_H
#define VANILLA_C_H

typedef signed char		sint8;
typedef unsigned char	uint8;
typedef short			sint16;
typedef unsigned short	uint16;
typedef int				sint32;
typedef unsigned int	uint32;
typedef float			real32;
typedef double			real64;
typedef sint32			bool32;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
#ifndef NULL
#define NULL ((void*)0)
#endif

#endif
