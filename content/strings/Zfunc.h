/**
 * Author: Shariar Abdullah Nafi
 * Description: Z-function: z[i] = LCP of s and s[i..] (z[0]=0).
 * Use for $O(n+m)$ pattern matching (pat + sep + text, check
 * z[i]==pat.size()), or string period ($i+z[i]=n, i \mid n$).
 * Usage: auto z = zFunc(s);
 * Time: O(n)
 */
#pragma once

vector<int> zFunc(const string& s) {
	int n = s.size();
	vector<int> z(n, 0);
	for (int i = 1, l = 0, r = 0; i < n; i++) {
		if (i < r) z[i] = min(r - i, z[i - l]);
		while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
		if (i + z[i] > r) l = i, r = i + z[i];
	}
	return z;
}
