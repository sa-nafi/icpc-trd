/**
 * Author: Shariar Abdullah Nafi
 * Description: Sequence DP: lcsStr (Longest Common Subsequence),
 * countSubseq (ways p appears as subseq in s), and
 * longestCommonSubarray (DP for string or vector).
 * Usage: lcsStr(a, b); countSubseq(s, p);
 * Time: O(N \cdot M)
 */
#pragma once

string lcsStr(const string& a, const string& b) {
	int n = a.size(), m = b.size();
	vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			dp[i][j] = (a[i - 1] == b[j - 1])
				? dp[i - 1][j - 1] + 1
				: max(dp[i - 1][j], dp[i][j - 1]);
	string res;
	for (int i = n, j = m; i > 0 && j > 0; ) {
		if (a[i - 1] == b[j - 1]) res += a[i - 1], i--, j--;
		else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
		else j--;
	}
	reverse(res.begin(), res.end());
	return res;
}

long long countSubseq(const string& s, const string& p) {
	int m = p.size();
	vector<long long> dp(m + 1, 0);
	dp[0] = 1;
	for (char c : s)
		for (int j = m; j >= 1; j--)
			if (c == p[j - 1]) dp[j] += dp[j - 1];
	return dp[m];
}

template<class T>
int longestCommonSubarray(const T& a, const T& b) {
	int n = a.size(), m = b.size(), res = 0;
	vector<int> prev(m + 1, 0), curr(m + 1, 0);
	for (int i = 1; i <= n; i++) {
		fill(curr.begin(), curr.end(), 0);
		for (int j = 1; j <= m; j++) if (a[i - 1] == b[j - 1]) {
			curr[j] = prev[j - 1] + 1;
			res = max(res, curr[j]);
		}
		swap(prev, curr);
	}
	return res;
}
