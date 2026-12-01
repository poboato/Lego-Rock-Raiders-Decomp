// BezierCurve.cpp :
//

#include "../Gods98/Main.h"
#include "../Gods98/Errors.h"
#include "../Gods98/Maths.h"

#include "Routing.h"
// Counter compensation for this file's include spellings (VC5_SYMPAD, see common.h).
VC5_SYMPAD_Y(2, 0);

/// DEBUG:


/**********************************************************************************
 ******** Functions
 **********************************************************************************/

#pragma region Functions

// <LegoRR.exe: address not established>

// Stock order and spill slots: no inner parentheses in the a-coefficient chain (keeps the p2.x load late),
// parenthesised x products (stock's x-sum order), separate x/y coefficients (stock's parameter-home slots),
// t2/t3 declared before the coefficients (operand order), and two pad symbols before the function.
VC5_SYMPAD_Y(2, 113);
void __cdecl LegoRR::BezierCurve_Curve(OUT Point2F* r, const Point2F* p0, const Point2F* p1, const Point2F* p2, const Point2F*  p3, real32 t)
{
	Point2F q1, q2;
	real32 t2, t3, bx, by, dx, ax, cx, cy;

	q1.x = p1->x * 3.0f;
	ax = (q1.x + p0->x);
	dx = p2->x - p3->x * 3.0f;
	q1.y = p1->y * 3.0f;
	q2.y = p3->y * 3.0f;
	q1.y = q1.y + p0->y;
	q2.y = p2->y - q2.y;
	t2 = t * t;
	t3 = t2 * t;

	cx = (ax - p0->x) * 3.0f;
	bx = ((dx - ax) * 3.0f) - cx;
	r->x = (cx * t) + (bx * t2) + ((p2->x - p0->x - cx - bx) * t3) + p0->x;
	cy = (q1.y - p0->y) * 3.0f;
	by = ((q2.y - q1.y) * 3.0f) - cy;
	r->y = cy * t + by * t2 + (p2->y - p0->y - cy - by) * t3 + p0->y;
}

// sqrt(((a.x-b.x)*(a.x-b.x)) + ((a.y-b.y)*(a.y-b.y)))
// <LegoRR.exe @00406730>
real32 __cdecl LegoRR::BezierCurve_Vector2DDistance(const Point2F* a, const Point2F* b)
{
	log_firstcall();

	real32 dx = a->x - b->x;
	real32 dy = a->y - b->y;
	return std::sqrt(dx*dx + dy*dy);

}

// r = norm(r) * newLength
// NOTE: Unlike `Maths_Vector2DSetLength`, this function modifies the input point.
// <LegoRR.exe @00406760>

Point2F* __cdecl LegoRR::BezierCurve_Vector2DChangeLength(IN OUT Point2F* r, real32 newLength)
{

	real32 l = std::sqrt((r->x*r->x) + (r->y*r->y));
	real32 m = l / newLength;
	r->x = r->x / m;
	r->y = r->y / m;
	return r;
}

// <LegoRR.exe @004067b0>

real32 __cdecl LegoRR::BezierCurve_UpdateDistances(BezierCurve* curve)
{

	real32 l = 0.0f;
	curve->distances[0] = 0.0f;
	for (uint32 loop = 1; loop < curve->count; loop++) {
		l += (curve->distances[loop] = BezierCurve_Vector2DDistance(&curve->points[loop-1], &curve->points[loop]));
	}
	return l;
}

// <LegoRR.exe @00406820>

void __cdecl LegoRR::BezierCurve_BuildPoints(BezierCurve* curve, const Point2F* p0, const Point2F* p1, const Point2F* p2, const Point2F* p3, uint32 count)
{
	real32 tStep;
	uint32 index;
	Point2F *curPoint;
	
	if (count >= 50) {
		count = 50;
	}
	index = 1;
	curve->count = count;
	curve->points[0].x = p0->x;
	curve->points[0].y = p0->y;
	if (1 < count) {
		curPoint = curve->points + 1;
		tStep = 1.0f / (real32)(count - 1);
		do {
			BezierCurve_Curve(curPoint, p0, p1, p2, p3, (real32)index * tStep);
			index = index + 1;
			curPoint = curPoint + 1;
		} while (index < count);
	}
}

// <LegoRR.exe @004068c0>

uint32 __cdecl LegoRR::BezierCurve_Interpolate(const BezierCurve* curve, real32 currentDist, OUT Point2F* r)
{
	real32 endDist = 0.0f;
	uint32 loop;
	Point2F diff;

	for (loop = 1; loop < curve->count; loop++) {
		endDist += curve->distances[loop];
		if (currentDist < endDist) break;
	}

	if (loop < curve->count) {
		*r = curve->points[loop - 1];
		diff.x = curve->points[loop].x - curve->points[loop - 1].x;
		diff.y = curve->points[loop].y - curve->points[loop - 1].y;
		endDist -= curve->distances[loop];
		currentDist -= endDist;
		currentDist /= curve->distances[loop];
		Gods98::Maths_Vector2DScale(&diff, &diff, currentDist);
		r->x = diff.x + curve->points[loop - 1].x;
		r->y = diff.y + curve->points[loop - 1].y;
	}
	else {
		*r = curve->points[loop - 1];
	}
	return loop;
}

#pragma endregion
