/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Permutation of $0..n-1$ to integer in $[0, n!-1]$
 * (Lehmer code, $n \le 12$, not order-preserving).
 * Usage: int code = permToInt(p);
 * Time: O(n)
 */
#pragma once

int permToInt(const vector<int>& v) {
	int use = 0, i = 0, r = 0;
	for (int x : v) {
		r = r * ++i + __builtin_popcount(use & -(1 << x));
		use |= 1 << x; // note minus, not ~
	}
	return r;
}
