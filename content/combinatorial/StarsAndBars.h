/**
 * Author: Shariar Abdullah Nafi
 * Description: Stars and Bars: solutions to $x_1+\dots+x_k=n$.
 * $x_i \ge 0$: $\binom{n+k-1}{k-1}$, $x_i \ge 1$: $\binom{n-1}{k-1}$,
 * $x_i \ge L_i$: $n' = n - \sum L_i$, $0 \le x_i \le U$: use IE.
 * Usage: starsBarsNonNeg(n, k, f, invF, p);
 * Time: O(1) basic, O(k) for upper-bounded
 */
#pragma once

#include "Comb.h"

long long starsBarsNonNeg(int n, int k,
		const vector<long long>& f,
		const vector<long long>& invF, long long p) {
	if (n == 0 && k == 0) return 1;
	if (n < 0 || k <= 0) return 0;
	return nCr(n + k - 1, k - 1, f, invF, p);
}

long long starsBarsPos(int n, int k,
		const vector<long long>& f,
		const vector<long long>& invF, long long p) {
	return starsBarsNonNeg(n - k, k, f, invF, p);
}

long long starsBarsUpper(int n, int k, int U,
		const vector<long long>& f,
		const vector<long long>& invF, long long p) {
	long long ans = 0;
	for (int j = 0; j <= k && 1LL * j * (U + 1) <= n; j++) {
		long long ways = nCr(k, j, f, invF, p) *
			starsBarsNonNeg(n - j * (U + 1), k, f, invF, p) % p;
		ans = (ans + (j & 1 ? p - ways : ways)) % p;
	}
	return ans;
}
