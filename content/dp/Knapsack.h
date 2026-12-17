/**
 * Author: Shariar Abdullah Nafi
 * Description: 0/1 Knapsack (each item once, loop W backwards)
 * and Unbounded Knapsack (unlimited copies, loop W forwards).
 * Usage: knapsack01(W, w, val); knapsackUnb(W, w, val);
 * Time: O(N \cdot W)
 */
#pragma once

long long knapsack01(int W, const vector<int>& w,
		const vector<long long>& val) {
	vector<long long> dp(W + 1, 0);
	for (int i = 0; i < (int)w.size(); i++)
		for (int j = W; j >= w[i]; j--)
			dp[j] = max(dp[j], val[i] + dp[j - w[i]]);
	return dp[W];
}

long long knapsackUnb(int W, const vector<int>& w,
		const vector<long long>& val) {
	vector<long long> dp(W + 1, 0);
	for (int i = 0; i < (int)w.size(); i++)
		for (int j = w[i]; j <= W; j++)
			dp[j] = max(dp[j], val[i] + dp[j - w[i]]);
	return dp[W];
}
