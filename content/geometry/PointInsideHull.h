/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (chilli)
 * Description: Checks if p lies inside convex polygon l (CCW, no
 * collinear points, e.g. output of convexHull). strict=true
 * excludes the boundary. Fans triangles from l[0] + binary search.
 * Usage: bool in = inHull(hull, p); // Point<long long>
 * Time: O(\log n)
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"

bool inHull(const vector<Point<long long>>& l,
		Point<long long> p, bool strict = true) {
	using P = Point<long long>;
	int a = 1, b = (int)l.size() - 1, r = !strict;
	if (l.size() < 3)
		return r && !l.empty() && onSegment(l[0], l.back(), p);
	auto side = [&](P e, P q) { return sgn(l[0].cross(e, q)); };
	if (side(l[a], l[b]) > 0) swap(a, b);
	if (side(l[a], p) >= r || side(l[b], p) <= -r) return false;
	while (abs(a - b) > 1) {
		int c = (a + b) / 2;
		(side(l[c], p) > 0 ? b : a) = c;
	}
	return sgn(l[a].cross(l[b], p)) < r;
}
