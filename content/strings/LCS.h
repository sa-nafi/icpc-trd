/**
 * Author: Shariar Abdullah Nafi
 * Description: Longest Common Substring of two strings using
 * RandHash + binary search on length. Use to find the longest
 * contiguous substring appearing in both a and b.
 * Usage: string s = longestCommonSubstring(a, b);
 * Time: O((|a| + |b|) \log(\min(|a|, |b|)))
 */
#pragma once

#include "Hashing.h"

string longestCommonSubstring(const string& a,
		const string& b) {
	int n = a.size(), m = b.size();
	RandHash ha(a), hb(b);
	auto check = [&](int len, int& pos) {
		vector<unsigned long long> vals;
		vals.reserve(max(0, n - len + 1));
		for (int i = 0; i + len <= n; i++)
			vals.push_back(ha.get(i, i + len - 1));
		sort(vals.begin(), vals.end());
		for (int i = 0; i + len <= m; i++) {
			auto h = hb.get(i, i + len - 1);
			if (binary_search(vals.begin(), vals.end(), h))
				return pos = i, true;
		}
		return false;
	};
	int l = 1, r = min(n, m), best = 0, pos = 0;
	while (l <= r) {
		int mid = l + (r - l) / 2, cur = 0;
		if (check(mid, cur)) best = mid, pos = cur, l = mid + 1;
		else r = mid - 1;
	}
	return best ? b.substr(pos, best) : "";
}
