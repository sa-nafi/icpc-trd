/**
 * Author: Shariar Abdullah Nafi
 * Description: 0-based Mo's algorithm for offline [l, r] queries.
 * Requires 0 <= arr[i] (compress large/negative values first).
 * Usage: Mo solver(a, qs); auto ans = solver.solve();
 * Time: O((N + Q) \sqrt N)
 */
#pragma once

struct Query { int l, r, idx; };

struct Mo {
	int n, blk, cur = 0, L = 0, R = -1;
	vector<int> a, freq, ans;
	vector<Query> qs;

	Mo(vector<int>& arr, vector<Query>& queries)
		: n(arr.size()), blk(max(1, (int)sqrt(n))), a(arr),
			ans(queries.size()), qs(queries) {
		int mx = a.empty() ? 0 : *max_element(a.begin(), a.end());
		freq.assign(mx + 1, 0);
	}
	void add(int i) { if (++freq[a[i]] == 1) cur++; }
	void del(int i) { if (--freq[a[i]] == 0) cur--; }
	vector<int> solve() {
		sort(qs.begin(), qs.end(),
			[&](const Query& x, const Query& y) {
				int bx = x.l / blk, by = y.l / blk;
				if (bx != by) return bx < by;
				return (bx & 1) ? x.r > y.r : x.r < y.r;
			});
		for (auto& q : qs) {
			while (L > q.l) add(--L);
			while (R < q.r) add(++R);
			while (L < q.l) del(L++);
			while (R > q.r) del(R--);
			ans[q.idx] = cur;
		}
		return ans;
	}
};
