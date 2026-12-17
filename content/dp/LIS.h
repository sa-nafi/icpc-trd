/**
 * Author: Shariar Abdullah Nafi
 * Description: Longest Increasing Subsequence. Use upper\_bound
 * instead of lower\_bound for longest non-decreasing. lisSeq
 * reconstructs the actual LIS indices.
 * Usage: int len = lisLen(a); auto idx = lisSeq(a);
 * Time: O(N \log N)
 */
#pragma once

int lisLen(const vector<int>& a) {
	vector<int> d;
	for (int x : a) {
		auto it = lower_bound(d.begin(), d.end(), x);
		if (it == d.end()) d.push_back(x);
		else *it = x;
	}
	return d.size();
}

vector<int> lisSeq(const vector<int>& a) {
	int n = a.size();
	if (n == 0) return {};
	vector<int> d, id, par(n, -1);
	for (int i = 0; i < n; i++) {
		int p = lower_bound(d.begin(), d.end(), a[i]) - d.begin();
		if (p == (int)d.size()) d.push_back(a[i]), id.push_back(i);
		else d[p] = a[i], id[p] = i;
		if (p > 0) par[i] = id[p - 1];
	}
	vector<int> res;
	for (int cur = id.back(); cur != -1; cur = par[cur])
		res.push_back(cur);
	reverse(res.begin(), res.end());
	return res;
}
