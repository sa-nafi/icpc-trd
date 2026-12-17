/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Stjepan Glavina, chilli)
 * Description: Convex hull (Andrew's monotone chain). Returns hull
 * vertices in CCW order starting at the smallest (x, y) point.
 * Collinear edge points and duplicates are dropped; 0/1 distinct
 * points return 0/1 vertex, all-collinear returns 2 endpoints.
 * Usage: auto hull = convexHull(pts); // Point<long long>
 * Time: O(n \log n)
 */
#pragma once

#include "Point.h"

vector<Point<long long>> convexHull(
		vector<Point<long long>> pts) {
	using P = Point<long long>;
	if (pts.size() <= 1) return pts;
	sort(pts.begin(), pts.end());
	vector<P> h(pts.size() + 1);
	int s = 0, t = 0;
	for (int it = 2; it--; s = --t,
			reverse(pts.begin(), pts.end()))
		for (P p : pts) {
			while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= 0) t--;
			h[t++] = p;
		}
	return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}
