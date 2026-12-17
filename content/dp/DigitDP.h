/**
 * Author: Shariar Abdullah Nafi
 * Description: Digit DP template: counts numbers in [1, n]
 * with a digit property (here: digit sum divisible by K). Use
 * solve(R) - solve(L - 1) for [L, R]. Memoize only !tight and
 * started so dp reuses across queries.
 * Usage: long long ans = digitSolve(R, K) - digitSolve(L-1, K);
 * Time: O(\text{digits} \cdot K \cdot 10)
 */
#pragma once

long long digitSolve(long long n, int K) {
	if (n <= 0) return 0;
	string s = to_string(n);
	int L = s.size();
	vector<vector<long long>> dp(L, vector<long long>(K, -1));
	auto go = [&](auto&& self, int pos, int rem,
			bool tight, bool started) -> long long {
		if (pos == L) return started && rem == 0;
		if (!tight && started && dp[pos][rem] != -1)
			return dp[pos][rem];
		int lim = tight ? s[pos] - '0' : 9;
		long long res = 0;
		for (int d = 0; d <= lim; d++) {
			bool st = started || d > 0;
			int nr = st ? (rem + d) % K : 0;
			res += self(self, pos + 1, nr, tight && d == lim, st);
		}
		if (!tight && started) dp[pos][rem] = res;
		return res;
	};
	return go(go, 0, 0, true, false);
}
