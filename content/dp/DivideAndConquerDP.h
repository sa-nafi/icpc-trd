/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Computes $dp[i] = \min_{lo(i) \le k < hi(i)} f(i, k)$
 * when optimal split $k$ is monotonic in $i$ (quadrangle ineq).
 * Usage: Implement f(i, k) and store(i, k, v), call solve(L, R).
 * Time: O((N + (hi - lo)) \log N)
 */
#pragma once

struct DP { // Define f(i, k) and store(i, k, val)
	int lo(int) { return 0; }
	int hi(int ind) { return ind; }
	long long f(int ind, int k) { return dp[ind][k]; }
	void store(int ind, int k, long long v) {
		res[ind] = {k, v};
	}

	void rec(int L, int R, int LO, int HI) {
		if (L >= R) return;
		int mid = (L + R) >> 1;
		pair<long long, int> best(LLONG_MAX, LO);
		for (int k = max(LO, lo(mid)); k < min(HI, hi(mid)); k++)
			best = min(best, {f(mid, k), k});
		store(mid, best.second, best.first);
		rec(L, mid, LO, best.second + 1);
		rec(mid + 1, R, best.second, HI);
	}
	void solve(int L, int R) { rec(L, R, INT_MIN, INT_MAX); }
};
