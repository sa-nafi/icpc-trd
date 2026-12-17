/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Victor Lecomte, chilli)
 * Description: Exact integer check if p lies on segment s-e
 * (inclusive). Use segDist(s,e,p) <= 1e-9 for Point<double>.
 * Usage: bool ok = onSegment(s, e, p); // Point<long long>
 * Time: O(1)
 */
#pragma once

#include "Point.h"

template<class P> bool onSegment(P s, P e, P p) {
	return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0;
}
