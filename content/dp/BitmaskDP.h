/**
 * Author: Shariar Abdullah Nafi
 * Description: Bitmask DP ($N \le 20$): tsp finds min-cost
 * Hamiltonian path starting at 0; sosDP computes F[mask] =
 * $\sum_{sub \subseteq mask} a[sub]$. Submasks: for(s=m;s;s=(s-1)\&m).
 * Usage: tsp(cost); sosDP(a, B);
 * Time: O(N^2 2^N) for TSP, O(B 2^B) for SOS DP
 */
#pragma once

long long tsp(const vector<vector<long long>>& cost) {
	int n = cost.size(), full = (1 << n) - 1;
	if (n == 0) return 0;
	const long long INF = 4e18;
	vector<vector<long long>> dp(1 << n,
		vector<long long>(n, INF));
	dp[1][0] = 0;
	for (int m = 1; m <= full; m++) {
		for (int u = 0; u < n; u++) if (dp[m][u] < INF) {
			for (int v = 0; v < n; v++) if (!((m >> v) & 1)) {
				int nm = m | (1 << v);
				dp[nm][v] = min(dp[nm][v], dp[m][u] + cost[u][v]);
			}
		}
	}
	return *min_element(dp[full].begin(), dp[full].end());
}

vector<long long> sosDP(vector<long long> a, int B) {
	for (int b = 0; b < B; b++)
		for (int m = 0; m < (1 << B); m++)
			if ((m >> b) & 1) a[m] += a[m ^ (1 << b)];
	return a;
}
