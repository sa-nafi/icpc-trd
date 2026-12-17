/**
 * Author: Shariar Abdullah Nafi
 * Description: Manacher's algorithm using sentinel-padded
 * string so odd and even palindromes work the same. p[i] = max
 * pal length centered at i in "\#a\#b\#...". Use for longest
 * palindrome or $O(1)$ palindrome queries isPal(l, r, p).
 * Usage: auto p = manacher(s); bool ok = isPal(l, r, p);
 * Time: O(n)
 */
#pragma once

vector<int> manacher(const string& s) {
	string t = "#";
	for (char c : s) t += c, t += '#';
	int n = t.size();
	vector<int> p(n, 0);
	for (int i = 0, l = 0, r = 0; i < n; i++) {
		if (i < r) p[i] = min(r - i, p[l + r - i]);
		while (i - p[i] - 1 >= 0 && i + p[i] + 1 < n &&
				t[i - p[i] - 1] == t[i + p[i] + 1]) p[i]++;
		if (i + p[i] > r) l = i - p[i], r = i + p[i];
	}
	return p;
}

bool isPal(int l, int r, const vector<int>& p) { // 0-idx [l,r]
	return p[l + r + 1] >= r - l + 1;
}

string longestPal(const string& s) {
	auto p = manacher(s);
	int best = max_element(p.begin(), p.end()) - p.begin();
	return s.substr((best - p[best]) / 2, p[best]);
}
