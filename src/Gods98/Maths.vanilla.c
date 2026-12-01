/* Original C of functions C++ cannot express (scripts/vcmatch/vcmatch.py: sidecar()).
   Compiled only by vcmatch, with /TC; the mod build uses the module's .cpp. */
#include "vanilla_c.h"

typedef struct Vector3F { real32 x, y, z; } Vector3F;

/* Out-of-line cross product. VC5 C++ schedules the same expression differently (43/65); the
   original C gives the stock body. */
/* vcmatch-c @004013e0 */
// <LegoRR.exe @00401470>
Vector3F* __cdecl _noinline_Maths_Vector3DCrossProduct(Vector3F* r, const Vector3F* a, const Vector3F* b)
{
	r->x = (a->y*b->z)-(a->z*b->y); r->y = (a->z*b->x)-(a->x*b->z); r->z = (a->x*b->y)-(a->y*b->x); return r;
}
/* end @004013e0 */
