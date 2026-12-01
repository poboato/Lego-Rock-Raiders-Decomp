// Maths.cpp : 
//

#include "Errors.h"

#include "Maths.h"

// When defined, D3DRMVector functions implemented here will use the
//  EXACT math needed to produce identical floating point results.
// Otherwise, the functions will use cleaner, easier-to-read implementations
//  that produce nearly-the-same results without excessive float10 casting.
#define D3DRM_USE_IDENTICAL_FLOATMATH

#ifndef DEFINED_FLOAT10
// We don't want to define this typedef outside of source files.
// Ghidra treats all floating function returns as `float10` (since they *are* returned in the ST* registers).
// So keeping it undefined in headers will prevent function signatures from mistakenly using this return type
// instead of the return type `real32`.

// NOTE: `long double` is identical to `double` for MSVC compilers.
//       Yet casting with it we can still can produce identical results to stored register values...(?)
// float10: common.h
#endif

/**********************************************************************************
 ******** Globals
 **********************************************************************************/

#pragma region Globals

namespace Gods98 {
// State of LCG engine used by LRR's C runtime `sint32 std::rand()` and `void std::srand(uint32)`.
// <LegoRR.exe @004afcc8>
uint32 gLCGState = 1;
}

// Random number generator replacement for `sint32 std::rand()` and `void std::srand(uint32)`.
Random::WrapperLCGEngine Gods98::gRandom = Random::WrapperLCGEngine(gLCGState);


#pragma endregion

/**********************************************************************************
 ******** D3DRMVector Functions
 **********************************************************************************/

#pragma region D3DRMVector Functions

// Replacements for D3DRM function calls used in Maths module.

#ifdef D3DRM_USE_PRIMARY_RAND
#define mathsD3DRM_Rand()					Gods98::gRandom.Next()
#else
//static Random::LCGEngine _d3drmRandom = Random::LCGEngine();

#define mathsD3DRM_Rand()					Gods98::gD3DRMRandom.Next() //_d3drmRandom.Next()
#endif

VC5_SYMPAD_Y(65, 8100);

VC5_SYMPAD_Y(12, 8101);

VC5_SYMPAD_Y(34, 8102);

VC5_SYMPAD_Y(11, 8103);

#pragma endregion

/**********************************************************************************
 ******** Vector and Misc Functions
 **********************************************************************************/

#pragma region Functions

/*
// <inlined>
__inline real32 Maths_InterpolationDelta(real32 start, real32 end, real32 current) { return (current - start) / (end - start); }

// <inlined>
__inline real32 Maths_Interpolate(real32 start, real32 end, real32 delta) { return start + ((end - start) * delta); }

// <inlined>
__inline Vector3F* Maths_Vector2DMake3D(OUT Vector3F* r, const Point2F* v) { r->x = v->x; r->y = v->y; r->z = 0.0f; return r; }

// <inlined>
__inline Point2F* Maths_Vector3DMake2D(OUT Point2F* r, const Vector3F* v) { r->x = v->x; r->y = v->y; return r; }

// <inlined>
__inline real32 Maths_Vector2DModulus(const Point2F* v) { return (real32)std::sqrt((v->x*v->x)+(v->y*v->y)); }
*/

// <LegoRR.exe: no separate copy>
real32 __cdecl Gods98::noinline(Maths_Vector2DDistance)(const Point2F* a, const Point2F* b)
{
	return (real32)std::sqrt(((a->x-b->x)*(a->x-b->x))+((a->y-b->y)*(a->y-b->y)));
}
//__inline real32 Maths_Vector2DDistance(const Point2F* a, const Point2F* b) { return (real32)std::sqrt(((a->x-b->x)*(a->x-b->x))+((a->y-b->y)*(a->y-b->y))); }

/*
// <inlined>
__inline real32 Maths_Vector2DDotProduct(const Point2F* a, const Point2F* b) { return ((a->x*b->x) + (a->y*b->y)); }

// <inlined>
__inline Point2F* Maths_Vector2DSubtract(OUT Point2F* r, const Point2F* a, const Point2F* b) { r->x = a->x-b->x; r->y = a->y-b->y; return r; }

// <inlined>
__inline Point2F* Maths_Vector2DAdd(OUT Point2F* r, const Point2F* a, const Point2F* b) { r->x = a->x+b->x; r->y = a->y+b->y; return r; }

// <inlined>
__inline Point2F* Maths_Vector2DScale(OUT Point2F* r, const Point2F* a, real32 f) { r->x = a->x*f; r->y = a->y*f; return r; }

// <inlined>
__inline Point2F* Maths_Vector2DNormalize(OUT Point2F* r) { Maths_Vector2DScale(r, r, 1.0f/Maths_Vector2DLength(r)); return r; }

// <inlined>
__inline Point2F* Maths_Vector2DSetLength(OUT Point2F* r, const Point2F* a, real32 l) { real32 m = Maths_Vector2DModulus(a); return Maths_Vector2DScale(r, a, (1.0f/m) * l); }

// <inlined>
__inline Point2F* Maths_Vector2DRandom(OUT Point2F* r) { r->x = Maths_RandRange(0.0f, 1.0f); r->y = Maths_RandRange(0.0f, 1.0f); return Maths_Vector2DNormalise(r); }

// <inlined>
__inline real32 Maths_Vector2DCrossProductZ(const Point2F* a, const Point2F* b) { return (a->x*b->y) - (a->y*b->x); }

// <inlined>
__inline real32 Maths_Vector3DModulus(const Vector3F* v) { return (real32)std::sqrt((v->x*v->x)+(v->y*v->y)+(v->z*v->z)); }

// <inlined>
__inline real32 Maths_Vector3DDistance(const Vector3F* a, const Vector3F* b) { return (real32)std::sqrt(((a->x-b->x)*(a->x-b->x))+((a->y-b->y)*(a->y-b->y))+((a->z-b->z)*(a->z-b->z))); }
*/

VC5_SYMPAD_Y(4, 8111);
//__inline Vector3F* Maths_Vector3DCrossProduct(OUT Vector3F* r, const Vector3F* a, const Vector3F* b) { r->x = (a->y*b->z)-(a->z*b->y); r->y = (a->z*b->x)-(a->x*b->z); r->z = (a->x*b->y)-(a->y*b->x); return r; }

VC5_SYMPAD_Y(1, 272);
// <LegoRR.exe: no separate copy>
Vector3F* __cdecl Gods98::noinline(Maths_Vector3DAdd)(OUT Vector3F* r, const Vector3F* a, const Vector3F* b)
{
	log_firstcall();

	r->x = (a->x+b->x); r->y = (a->y+b->y); r->z = (a->z+b->z); return r;
}
//__inline Vector3F* Maths_Vector3DAdd(OUT Vector3F* r, const Vector3F* a, const Vector3F* b) { r->x = (a->x+b->x); r->y = (a->y+b->y); r->z = (a->z+b->z); return r; }

// <LegoRR.exe: no separate copy>
Vector3F* __cdecl Gods98::noinline(Maths_Vector3DSubtract)(OUT Vector3F* r, const Vector3F* a, const Vector3F* b)
{
	log_firstcall();

	r->x = (a->x-b->x); r->y = (a->y-b->y); r->z = (a->z-b->z); return r;
}
//__inline Vector3F* Maths_Vector3DSubtract(OUT Vector3F* r, const Vector3F* a, const Vector3F* b) { r->x = (a->x-b->x); r->y = (a->y-b->y); r->z = (a->z-b->z); return r; }

// <inlined>
//__inline real32 Maths_Vector3DDotProduct(const Vector3F* a, const Vector3F* b) { return (a->x*b->x) + (a->y*b->y) + (a->z*b->z); }

VC5_SYMPAD_Y(120, 296);
// <LegoRR.exe: no separate copy>
Vector3F* __cdecl Gods98::noinline(Maths_Vector3DScale)(OUT Vector3F* r, const Vector3F* a, real32 f)
{
	log_firstcall();

	r->x = a->x*f; r->y = a->y*f; r->z = a->z*f; return r;
}
//__inline Vector3F* Maths_Vector3DScale(OUT Vector3F* r, const Vector3F* a, real32 f) { r->x = a->x*f; r->y = a->y*f; r->z = a->z*f; return r; }

// <LegoRR.exe: no separate copy>
Vector3F* __cdecl Gods98::noinline(Maths_Vector3DNormalize)(IN OUT Vector3F* r)
{
	log_firstcall();

	return Maths_Vector3DScale(r, r, 1.0f/Maths_Vector3DLength(r)); return r;
}
//__inline Vector3F* Maths_Vector3DNormalize(OUT Vector3F* r) { Maths_Vector3DScale(r, r, 1.0f/Maths_Vector3DLength(r)); return r; }

// <inlined>
//__inline Vector3F* Maths_Vector3DInterpolate(OUT Vector3F* result, const Vector3F* start, const Vector3F* end, real32 delta) { Maths_Vector3DSubtract(result, end, start); Maths_Vector3DScale(result, result, delta); Maths_Vector3DAdd(result, start, result); return result; }

//// END OF INLINES ////

VC5_SYMPAD_Y(5, 8104);

// <LegoRR.exe @00479500>

Vector3F* __cdecl Gods98::Maths_Vector3DRandom(OUT Vector3F* r)
{
	Vector3F* __stdcall vcm_0049b6b6(Vector3F* d); // D3DRMVectorRandom (import thunk)
	return vcm_0049b6b6(r);
}

VC5_SYMPAD_Y(4, 8105);

// SIDE EFFECTS: This function normalizes the input axis vector.
// <LegoRR.exe @0049b6bc>

extern "C" Vector3F* __stdcall D3DRMVectorRotate(Vector3F* r, Vector3F* v, Vector3F* axis, float theta);

Vector3F* __cdecl Gods98::Maths_Vector3DRotate(OUT Vector3F* r, const Vector3F* v, IN OUT Vector3F* axis, real32 theta)
{

	return ::D3DRMVectorRotate(r, const_cast<Vector3F*>(v), axis, theta);

}

// <LegoRR.exe @00479530>
Vector3F* __cdecl Gods98::Maths_PlaneNormal(OUT Vector3F* n, const Vector3F* p1, const Vector3F* p2, const Vector3F* p3)
{
	Vector3F v1, v2;

	Maths_Vector3DSubtract(&v1, p2, p1);
	Maths_Vector3DSubtract(&v2, p3, p2);
	Maths_Vector3DCrossProduct(n, &v1, &v2);
	return Maths_Vector3DNormalize(n);
}

// <LegoRR.exe @00479630>
real32 __cdecl Gods98::Maths_TriangleAreaZ(const Vector3F* p1, const Vector3F* p2, const Vector3F* p3, bool32 bfc)
{
	log_firstcall();

	real32 area = 0.0f, maxLen = 0.0f, len[3], angle, height;
	Vector3F edgeVec[3], p[3];
	Vector3F* edgeDef[3][2] = { { &p[0], &p[1] }, { &p[1], &p[2] }, { &p[2], &p[0] } };
	Vector3F* point; // assigned but unused???

	// Ignore the z value, but don't clear it in the original...

	p[0] = *p1; p[0].z = 0.0f;
	p[1] = *p2; p[1].z = 0.0f;
	p[2] = *p3; p[2].z = 0.0f;

	Vector3F norm;
	if (bfc) Maths_PlaneNormal(&norm, &p[0], &p[1], &p[2]);
	else norm.z = -1.0f;

	// Backface cull if required...
	if (norm.z < 0.0f) {

		uint32 base; // stock 0x00479630 leaves base uninitialised (loads its stack slot)

		for (uint32 loop = 0; loop < 3; loop++) {

			// Store a set of lengths and vectors...
			Maths_Vector3DSubtract(&edgeVec[loop], edgeDef[loop][1], edgeDef[loop][0]);
			len[loop] = Maths_Vector3DModulus(&edgeVec[loop]);

			// Normalise the vector (for the angle calculation)...
			Maths_Vector3DScale(&edgeVec[loop], &edgeVec[loop], 1.0f/len[loop]);

			// Find which is the longest edge to use as the base...
			if (len[loop] > maxLen) {
				maxLen = len[loop];
				base = loop;
			}
		}

		// Use the end point of the base line as the test point
		// then reverse the vector of the base line to point away from this point...
		point = edgeDef[base][1]; // unused????
		Maths_Vector3DScale(&edgeVec[base], &edgeVec[base], -1.0f);

		// Calculate the angle between the base and the 'next' side...
		// Obtain the height from the angle and the length of the adjacent edge.
		uint32 next = (base + 1) % 3;
		// Argument order from stock 0x00479630 (the dot product is commutative).
		angle = Maths_ACos(Maths_Vector3DDotProduct(&edgeVec[next], &edgeVec[base]));

		// Stock 0x00479630 keeps _finite's int result in a local and tests it directly.
		int ok = _finite(angle);
		if (ok) {

			height = Maths_Sin(angle) * len[next];

			// 1/2base * height...
			area = (len[base] / 2.0f) * height;
		}
	}

	return area;
}


// <LegoRR.exe @0048e160>

void __cdecl Gods98::Maths_SeedRand(uint32 seed)
{
	gLCGState = seed;
}

// We have this version as an alternative to `Maths_Rand`, since a 32-bit integer is expected to be
// returned. Which is important for the logic of functions using `std::rand` vs. `Maths_Rand`.

// <LegoRR.exe @0048e170>

sint32 __cdecl Gods98::Maths_RandInt32(void)
{
	VC5_SYMPAD_Y(7, 517);
	return (((sint32)(gLCGState = gLCGState * 214013 + 2531011)) >> 16) & 0x7fff;
}

// Uses legacy `sint32 std::rand();`
// <LegoRR.exe @004798a0>
sint16 __cdecl Gods98::Maths_Rand(void)
{

	return (sint16)Maths_RandInt32();
	//return (sint16)legacy::rand();
}

// <LegoRR.exe @004798b0>
real32 __cdecl Gods98::Maths_RandRange(real32 low, real32 high)
{

	real32 val = (real32)Maths_Rand();
	val /= MATHS_RAND_MAX; // 0x7fff

	val *= (high-low);
	return low + val;
}

// <LegoRR.exe @004798e0>
bool32 __cdecl Gods98::Maths_RayPlaneIntersection(Vector3F* endPoint, const Vector3F* rayOrigin, const Vector3F* ray, const Vector3F* planePoint, const Vector3F* planeNormal)
{

	Vector3F r = *ray, n = *planeNormal;

	Maths_Vector3DNormalise(&r);
	Maths_Vector3DNormalise(&n);

	real32 dist;
	if (Maths_RayPlaneDistance(&dist, rayOrigin, &r, planePoint, &n)) {
		Maths_RayEndPoint(endPoint, rayOrigin, &r, dist);
		return true;
	}
	return false;
}

VC5_SYMPAD_Y(8, 900337);

// <LegoRR.exe @00479a30>
bool32 __cdecl Gods98::Maths_RayPlaneDistance(OUT real32* dist, const Vector3F* rayOrigin, const Vector3F* ray, const Vector3F* planePoint, const Vector3F* planeNormal)
{
	real32 t;
	if ((t = Maths_Vector3DDotProduct(planeNormal, ray)) != 0.0f) {

		// Translate the point in the plane so that the ray would originate from (0,0,0).
		Vector3F point;
		Maths_Vector3DSubtract(&point, planePoint, rayOrigin);

		*dist = Maths_Vector3DDotProduct(planeNormal, &point) / t;

		return true;
	}
	return false;
}

VC5_SYMPAD_Y(13, 587);
// <LegoRR.exe @00479ab0>
void __cdecl Gods98::Maths_RayEndPoint(OUT Vector3F* endPoint, const Vector3F* rayOrigin, const Vector3F* ray, real32 dist)
{
	Vector3F temp;

	Maths_Vector3DScale(&temp, ray, dist);
	Maths_Vector3DAdd(endPoint, rayOrigin, &temp);
}

VC5_SYMPAD_Y(6, 8106);

// <LegoRR.exe @00479af0>
Point2F* __cdecl Gods98::Maths_Vector2DIntersection(OUT Point2F* intersection, const Point2F* start1, const Point2F* vector1, const Point2F* start2, const Point2F* vector2)
{
	log_firstcall();

	static const real32 zero = 0.0f;

	real32 a =  vector2->x;
	real32 b = -vector1->x;
	real32 c =  vector2->y;
	real32 d = -vector1->y;

	real32 determinant = ( (d * a) - (b * c) );

	if (zero != determinant) {

		real32 t, x = start1->x - start2->x, y = start1->y - start2->y;

		real32 invc = -c / determinant;
		real32 invd =  a / determinant;

		t = invc * x + invd * y;

		Maths_Vector2DScale(intersection, vector1, t);
		Maths_Vector2DAdd(intersection, start1, intersection);

		return intersection;
	}

	return nullptr;
}

// <LegoRR.exe @00479b80>
bool32 __cdecl Gods98::Maths_PointInsidePoly(const Point2F* point, const Point2F* fromList, const Point2F* toList, uint32 count)
{

	// Count the edges to the right of the point and return TRUE if it is odd...

	uint32 rightCount = 0;

	for (uint32 loop = 0; loop < count; loop++) {
		if ((fromList[loop].y <= point->y && toList[loop].y >= point->y) ||
			(fromList[loop].y >= point->y && toList[loop].y <= point->y)) {

			real32 alt = toList[loop].y - fromList[loop].y;
			real32 slope = toList[loop].x - fromList[loop].x;
			real32 line = point->y - fromList[loop].y;

			real32 inter = fromList[loop].x + ((line / alt) * slope);

			if (inter > point->x) rightCount++;
		}
	}

	return (rightCount & 0x00000001); // is odd
}

VC5_SYMPAD_Y(79, 8107);

/*
// not inlined (or even implemented) by Gods98
// <unused>
__inline Vector3F* Maths_Vector3DApplyMatrix(OUT Vector3F* result, const Matrix4F* matrix, const Vector3F* point)
{
	return Maths_Vector3DApplyMatrixXYZ(result, matrix, point->x, point->y, point->z);
}
*/

// <LegoRR.exe @00479c10>
bool32 __cdecl Gods98::Maths_RaySphereIntersection(const Vector3F* center, real32 radius, const Vector3F* camera, const Vector3F* line)
{
//	P = Center of sphere
//	L = line = L(t) = Q + tV
//	Q = Any point on line (camera pos)
//	V = normalise direction of line.
//	R = Radius of sphere
//
//	Intersection occurs if : 
//
//	( (2V .(Q - P)) ^ 2 ) - ( 4 * (V.V) * ((Q - P) . (Q - P) - R^2 ) ) > 0

	Vector3F csVec, ray = *line;
//	Maths_Vector3DNormalise(&ray);
	Maths_Vector3DScale(&ray, &ray, 2.0f);
	Maths_Vector3DSubtract(&csVec, camera, center);
//	( (2V . csVec) ^ 2 ) - ( 4 * (V.V) * (csVec . csVec - R^2 ) ) > 0
	
	real32 t = Maths_Vector3DDotProduct(&ray, &csVec);
	t *= t;
	t -= (4 * Maths_Vector3DDotProduct(&csVec, &csVec) - (radius * radius));

	static const real32 zero = 0.0f;
	return (t > zero);
}

#pragma endregion

/**********************************************************************************
 ******** Matrix4 Functions
 **********************************************************************************/

/////////////////////////////////////////////////////////////////////////
// Andy Ray.  3/2/99.
// Some simple matrix functions.
/////////////////////////////////////////////////////////////////////////

#pragma region Functions

// Compared to other Matrix4 multiplication functions, a = right, and b = left
// <LegoRR.exe @00479ce0>
void __cdecl Gods98::Matrix_Mult(OUT Matrix4F* ans, const Matrix4F* a, const Matrix4F* b)
{

	Matrix_Zero(ans);
	for (uint32 i = 0; i < 4; i++) {
		for (uint32 j = 0; j < 4; j++) {
			for (uint32 k = 0; k < 4; k++) {
				ans->m[i][j] += a->m[k][j] * b->m[i][k];
			}
		}
	}
}

// Generates the matrix for a rotation of rot radians about the X-Axis
// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Matrix_RotX(OUT Matrix4F* ans, real32 rot)
{

	real32 cosine = Maths_Cos(rot);
	real32 sine = Maths_Sin(rot);
	Matrix_Identity(ans);

	ans->m[1][1] = cosine;
	ans->m[2][2] = cosine;
	ans->m[1][2] = -sine;
	ans->m[2][1] =  sine;
}

// Generates the matrix for a rotation of rot radians about the Y-Axis
// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Matrix_RotY(OUT Matrix4F* ans, real32 rot)
{

	real32 cosine = Maths_Cos(rot);
	real32 sine = Maths_Sin(rot);
	Matrix_Identity(ans);

	ans->m[0][0] = cosine;
	ans->m[2][2] = cosine;
	ans->m[0][2] =  sine;
	ans->m[2][0] = -sine;
}

// Generates the matrix for a rotation of rot radians about the Z-Axis
// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Matrix_RotZ(OUT Matrix4F* ans, real32 rot)
{

	real32 cosine = Maths_Cos(rot);
	real32 sine = Maths_Sin(rot);
	Matrix_Identity(ans);

	ans->m[0][0] = cosine;
	ans->m[1][1] = cosine;
	ans->m[0][1] = -sine;
	ans->m[1][0] =  sine;
}

// Generates a translation matrix.
// <LegoRR.exe: no separate copy>
void __cdecl Gods98::Matrix_Translate(OUT Matrix4F* ans, const Vector3F* trans)
{

	Matrix_Identity(ans);

	ans->m[3][0] = trans->x;
	ans->m[3][1] = trans->y;
	ans->m[3][2] = trans->z;
}

// Makes the identity matrix
// <LegoRR.exe @00479e70>
void __cdecl Gods98::Matrix_Identity(OUT Matrix4F* ans)
{
	log_firstcall();

	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {

			ans->m[i][j] = (i == j) ? 1.0f : 0.0f;
		}
	}
}

// Makes the zero matrix.
// <LegoRR.exe @00479ea0>
void __cdecl Gods98::Matrix_Zero(OUT Matrix4F* ans)
{

	//ALT: std::memset(ans, 0, sizeof(Matrix4F));

	for (uint32 i = 0; i < 4; i++) {
		for (uint32 j = 0; j < 4; j++) {
			ans->m[i][j] = 0.0f;
		}
	}
}

// Copies a matrix.
// <LegoRR.exe @00479eb0>
void __cdecl Gods98::Matrix_Copy(OUT Matrix4F* to, const Matrix4F* from)
{

	//ALT: std::memcpy(to, from, sizeof(Matrix4F));

	for (uint32 i = 0; i < 4; i++) {
		for (uint32 j = 0; j < 4; j++) {
			to->m[i][j] = from->m[i][j];
		}
	}
}


#pragma endregion



namespace Gods98 {
real32 __cdecl noinline(Maths_Vector3DModulus)(const Vector3F* v);
real32 __cdecl noinline(Maths_Vector3DDistance)(const Vector3F* a, const Vector3F* b);
real32 __cdecl noinline(Maths_Vector3DDotProduct)(const Vector3F* a, const Vector3F* b);
}

// <LegoRR.exe @004013a0 (disc)>
real32 __cdecl Gods98::noinline(Maths_Vector3DModulus)(const Vector3F* v)
{
	return Maths_Vector3DModulus(v);
}

// <LegoRR.exe @00401420 (disc)>
real32 __cdecl Gods98::noinline(Maths_Vector3DDistance)(const Vector3F* a, const Vector3F* b)
{
	return Maths_Vector3DDistance(a, b);
}

VC5_SYMPAD_Y(16, 900613);

// <LegoRR.exe @004016f0 (disc)>
real32 __cdecl Gods98::noinline(Maths_Vector3DDotProduct)(const Vector3F* a, const Vector3F* b)
{
	return Maths_Vector3DDotProduct(a, b);
}

// Keeps the module's total symbol count where Maths_TriangleAreaZ needs it (count mod 4).
VC5_SYMPAD_Y(2, 970);

VC5_SYMPAD_Y(8, 8998);
