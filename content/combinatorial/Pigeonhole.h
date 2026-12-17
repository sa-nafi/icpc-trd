/**
 * Author: Shariar Abdullah Nafi
 * Description: Pigeonhole Principle: putting $N$ items in $K$
 * boxes guarantees $\ge \lceil N/K \rceil$ in one box ($N>K
 * \Rightarrow$ a repeat). Finds 1-indexed [l, r] in a[1..n]
 * with sum divisible by $n$ (always exists via $n+1$ prefs).
 * Usage: auto [l, r] = zeroModSubarray(n, a);
 * Time: O(n)
 */
#pragma once

pair<int, int> zeroModSubarray(int n,
		const vector<long long>& a) {
	vector<int> seen(n, -1);
	seen[0] = 0;
	long long sum = 0;
	for (int i = 1; i <= n; i++) {
		sum = (sum + a[i] % n + n) % n;
		if (seen[sum] != -1) return {seen[sum] + 1, i};
		seen[sum] = i;
	}
	return {-1, -1};
}
