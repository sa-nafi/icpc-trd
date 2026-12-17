/**
 * Author: Shariar Abdullah Nafi
 * Description: Ternary search for min of a unimodal function f
 * on [l, r] (flip '>' to '<' and '<' to '>' for max). Use for
 * convex/concave cost, geometry min-distance, or single-peak
 * optimization. ternReal runs 100 iterations (avoids eps bugs).
 * Usage: long long x = ternInt(0, n-1, f); ternReal(l, r, f);
 * Time: O(\log(r - l))
 */
#pragma once

template<class F>
long long ternInt(long long l, long long r, F f) {
	while (r - l >= 3) {
		long long m1 = l + (r - l) / 3;
		long long m2 = r - (r - l) / 3;
		if (f(m1) > f(m2)) l = m1; // '<' for max
		else r = m2;
	}
	long long best = l;
	for (long long i = l + 1; i <= r; i++)
		if (f(i) < f(best)) best = i; // '>' for max
	return best;
}

template<class F>
double ternReal(double l, double r, F f) {
	for (int it = 0; it < 100; it++) {
		double m1 = l + (r - l) / 3;
		double m2 = r - (r - l) / 3;
		if (f(m1) > f(m2)) l = m1; // '<' for max
		else r = m2;
	}
	return (l + r) / 2;
}
