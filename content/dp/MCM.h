/**
 * Author: Shariar Abdullah Nafi
 * Description: Matrix Chain Multiplication (Interval DP): min
 * scalar multiplications for n matrices of sizes dims[i] x
 * dims[i+1] (dims has n+1 elements). Iterates len = 2..n.
 * Usage: ll ans = mcm(dims);
 * Time: O(N^3)
 */
#pragma once

ll mcm(const vector<ll>& dims) {
	int n = (int)dims.size() - 1;
	if (n <= 1) return 0;
	const ll INF = 4e18;
	vector<vector<ll>> dp(n, vector<ll>(n, 0));
	for (int len = 2; len <= n; len++) {
		for (int l = 0; l + len - 1 < n; l++) {
			int r = l + len - 1;
			dp[l][r] = INF;
			for (int k = l; k < r; k++) {
				ll c = dims[l] * dims[k + 1] * dims[r + 1];
				dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] + c);
			}
		}
	}
	return dp[0][n - 1];
}
