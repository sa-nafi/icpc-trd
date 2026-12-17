/**
 * Author: Shariar Abdullah Nafi
 * Description: Binary search on real numbers [l, r] using 100
 * fixed iterations (safe against double precision stalls). Use
 * for min/max real answer (geometry, rates, averages, time).
 * Default finds min x with ok(x)=true (false..true).
 * Usage: double ans = binSearchReal(0, 1e9, ok);
 * Time: O(100) checks
 */
#pragma once

template<class F>
double binSearchReal(double l, double r, F ok) {
	for (int it = 0; it < 100; it++) {
		double mid = l + (r - l) / 2;
		if (ok(mid)) r = mid; // swap l/r for true..false
		else l = mid;
	}
	return r;
}
