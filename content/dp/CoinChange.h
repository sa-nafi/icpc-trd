/**
 * Author: Shariar Abdullah Nafi
 * Description: Unlimited Coin Change. minCoins returns min
 * coins for sum (-1 if impossible). coinWays counts unordered
 * combinations; swap loops (j outer, coin inner) for ordered.
 * Usage: minCoins(coins, sum); coinWays(coins, sum, mod);
 * Time: O(N \cdot \text{sum})
 */
#pragma once

long long minCoins(const vector<int>& coins, int sum) {
	const long long INF = 4e18;
	vector<long long> dp(sum + 1, INF);
	dp[0] = 0;
	for (int c : coins)
		for (int j = c; j <= sum; j++)
			dp[j] = min(dp[j], dp[j - c] + 1);
	return dp[sum] >= INF ? -1 : dp[sum];
}

long long coinWays(const vector<int>& coins, int sum,
		long long mod = 1000000007) {
	vector<long long> dp(sum + 1, 0);
	dp[0] = 1;
	for (int c : coins)
		for (int j = c; j <= sum; j++)
			dp[j] = (dp[j] + dp[j - c]) % mod;
	return dp[sum];
}
