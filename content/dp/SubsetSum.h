/**
 * Author: Shariar Abdullah Nafi
 * Description: Subset Sum DP: existence (hasSubsetSum), count
 * (countSubsetSum), $\min |S_1-S_2|$ (minSubsetDiff), and count of
 * subsets with S1 - S2 = diff (countSubsetDiff).
 * Usage: countSubsetSum(a, target); minSubsetDiff(a);
 * Time: O(N \cdot \text{sum})
 */
#pragma once

bool hasSubsetSum(const vector<int>& a, int sum) {
	if (sum < 0) return false;
	vector<char> dp(sum + 1, 0);
	dp[0] = 1;
	for (int x : a)
		for (int j = sum; j >= x; j--) dp[j] |= dp[j - x];
	return dp[sum];
}

long long countSubsetSum(const vector<int>& a, int sum) {
	if (sum < 0) return 0;
	vector<long long> dp(sum + 1, 0);
	dp[0] = 1;
	for (int x : a)
		for (int j = sum; j >= x; j--) dp[j] += dp[j - x];
	return dp[sum];
}

int minSubsetDiff(const vector<int>& a) {
	int tot = accumulate(a.begin(), a.end(), 0);
	vector<char> dp(tot + 1, 0);
	dp[0] = 1;
	for (int x : a)
		for (int j = tot; j >= x; j--) dp[j] |= dp[j - x];
	int best = tot;
	for (int s = 0; s <= tot / 2; s++)
		if (dp[s]) best = min(best, tot - 2 * s);
	return best;
}

long long countSubsetDiff(const vector<int>& a, int diff) {
	int tot = accumulate(a.begin(), a.end(), 0);
	if (abs(diff) > tot || (diff + tot) % 2 != 0) return 0;
	return countSubsetSum(a, (diff + tot) / 2);
}
