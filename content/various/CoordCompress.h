/**
 * Author: Shariar Abdullah Nafi
 * Description: Maps huge values ($\le \pm 10^{18}$) to 0..m-1
 * (pass base=1 for 1-based BIT/SegTree) while keeping order.
 * Returns sorted unique vals (vals[id] recovers original).
 * Use before Fenwick/Segment Tree on sparse/large coordinates.
 * Usage: auto vals = compress(a, 1); int id = getId(vals, x, 1);
 * Time: O(N \log N)
 */
#pragma once

vector<long long> compress(vector<long long>& a,
		int base = 0) {
	vector<long long> v = a;
	sort(v.begin(), v.end());
	v.erase(unique(v.begin(), v.end()), v.end());
	for (auto& x : a)
		x = lower_bound(v.begin(), v.end(), x) - v.begin() + base;
	return v;
}

int getId(const vector<long long>& v, long long x,
		int base = 0) {
	return lower_bound(v.begin(), v.end(), x) - v.begin() + base;
}
