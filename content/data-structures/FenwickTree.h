/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-based Fenwick Tree (BIT) for point add and
 * prefix/range sum, plus kth(k) for min idx with query(idx) >= k.
 * For XOR: use XOR instead of + and - in rangeQuery. For min/max/gcd:
 * only prefix [1, idx] works with monotonic updates (init INF/-INF/0).
 * Usage: FenwickTree bit(n); bit.update(i, v); bit.kth(k);
 * Time: O(\log N)
 */
#pragma once

struct FenwickTree {
	int n;
	vector<long long> bit;
	FenwickTree(int size) : n(size), bit(n + 1, 0) {}
	void update(int idx, long long value) { // 1-based
		for (; idx <= n; idx += idx & -idx)
			bit[idx] += value;
	}
	long long query(int idx) { // sum [1, idx]
		long long sum = 0;
		for (; idx > 0; idx -= idx & -idx)
			sum += bit[idx];
		return sum;
	}
	long long rangeQuery(int l, int r) { // sum [l, r]
		return query(r) - query(l - 1);
	}
	int kth(long long k) { // min idx: query(idx) >= k (>=0 vals)
		int pos = 0;
		for (int pw = 1 << __lg(max(1, n)); pw; pw >>= 1) {
			int nxt = pos + pw;
			if (nxt <= n && bit[nxt] < k)
				pos = nxt, k -= bit[nxt];
		}
		return pos + 1;
	}
};
