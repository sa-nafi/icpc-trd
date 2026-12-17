/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Oleksandr Bacherikov, chilli)
 * Description: Line-convex polygon intersection (strictly convex,
 * CCW, $n \ge 3$, no collinear pts). Returns \{-1,-1\} none, \{i,-1\}
 * corner i, \{i,i\} along side (i, i+1), \{i,j\} crossing edges.
 * Usage: auto res = lineHull(a, b, hull);
 * Time: O(\log n)
 */
#pragma once

#include "Point.h"

template<class P> int extrVertex(vector<P>& poly, P dir) {
	int n = poly.size(), lo = 0, hi = n;
	auto cmp = [&](int i, int j) {
		return sgn(dir.perp().cross(poly[i % n] - poly[j % n]));
	};
	auto extr = [&](int i) {
		return cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0;
	};
	if (extr(0)) return 0;
	while (lo + 1 < hi) {
		int m = (lo + hi) / 2;
		if (extr(m)) return m;
		int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
		((ls < ms || (ls == ms && ls == cmp(lo, m)))
			? hi : lo) = m;
	}
	return lo;
}

template<class P>
array<int, 2> lineHull(P a, P b, vector<P>& poly) {
	int n = poly.size();
	auto cmpL = [&](int i) { return sgn(a.cross(poly[i], b)); };
	int endA = extrVertex(poly, (a - b).perp());
	int endB = extrVertex(poly, (b - a).perp());
	if (cmpL(endA) < 0 || cmpL(endB) > 0) return {-1, -1};
	array<int, 2> res;
	for (int i = 0; i < 2; i++) {
		int lo = endB, hi = endA;
		while ((lo + 1) % n != hi) {
			int m = ((lo + hi + (lo < hi ? 0 : n)) / 2) % n;
			(cmpL(m) == cmpL(endB) ? lo : hi) = m;
		}
		res[i] = (lo + !cmpL(hi)) % n;
		swap(endA, endB);
	}
	if (res[0] == res[1]) return {res[0], -1};
	if (!cmpL(res[0]) && !cmpL(res[1]))
		switch ((res[0] - res[1] + n + 1) % n) {
			case 0: return {res[0], res[0]};
			case 2: return {res[1], res[1]};
		}
	return res;
}
