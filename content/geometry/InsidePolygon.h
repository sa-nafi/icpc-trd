/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Victor Lecomte, chilli)
 * Description: Point-in-polygon check (works for concave polygons).
 * strict=true returns false on boundary; watch long long overflow.
 * Usage: bool in = inPolygon(poly, q, true);
 * Time: O(n)
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"
#include "SegmentDistance.h"

template<class P>
bool inPolygon(vector<P>& p, P a, bool strict = true) {
	int cnt = 0, n = p.size();
	for (int i = 0; i < n; i++) {
		P q = p[(i + 1) % n];
		if (onSegment(p[i], q, a)) return !strict;
		// or for double: if (segDist(p[i], q, a) <= 1e-9) ...
		cnt ^= ((a.y < p[i].y) - (a.y < q.y)) *
			a.cross(p[i], q) > 0;
	}
	return cnt;
}
