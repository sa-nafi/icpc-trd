/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Finds the closest pair of integer points
 * ($|x|, |y| \le 10^9$ so dist2 fits in long long; n >= 2).
 * Usage: auto [p, q] = closest(pts); // Point<long long>
 * Time: O(n \log n)
 */
#pragma once

#include <cassert>
#include "Point.h"

pair<Point<long long>, Point<long long>> closest(
		vector<Point<long long>> v) {
	using P = Point<long long>;
	assert(v.size() > 1);
	set<P> S;
	sort(v.begin(), v.end(), [](P a, P b) { return a.y < b.y; });
	pair<long long, pair<P, P>> ret{LLONG_MAX, {P(), P()}};
	int j = 0;
	for (P p : v) {
		P d{1 + (long long)sqrt(ret.first), 0};
		while (v[j].y <= p.y - d.x) S.erase(v[j++]);
		auto lo = S.lower_bound(p - d), hi = S.upper_bound(p + d);
		for (; lo != hi; ++lo)
			ret = min(ret, {(*lo - p).dist2(), {*lo, p}});
		S.insert(p);
	}
	return ret.second;
}
