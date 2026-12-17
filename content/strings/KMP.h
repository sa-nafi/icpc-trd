/**
 * Author: Shariar Abdullah Nafi
 * Description: KMP prefix function: pi[i] = length of longest
 * proper prefix of s[0..i] that is also a suffix. Use for
 * $O(n+m)$ pattern matching, smallest period ($p = n-\pi[n-1]$
 * if $p \mid n$), and prefix-border DP.
 * Usage: auto pos = kmpMatch(text, pat);
 * Time: O(n + m)
 */
#pragma once

vector<int> prefixFunc(const string& s) {
	int n = s.size();
	vector<int> pi(n, 0);
	for (int i = 1; i < n; i++) {
		int j = pi[i - 1];
		while (j > 0 && s[i] != s[j]) j = pi[j - 1];
		if (s[i] == s[j]) j++;
		pi[i] = j;
	}
	return pi;
}

vector<int> kmpMatch(const string& text, const string& pat) {
	auto pi = prefixFunc(pat + '\0' + text);
	vector<int> pos;
	int m = pat.size();
	for (int i = m + 1; i < (int)pi.size(); i++)
		if (pi[i] == m) pos.push_back(i - 2 * m);
	return pos;
}
