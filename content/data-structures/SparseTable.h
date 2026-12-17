/**
 * Author: Shariar Abdullah Nafi
 * Description: 0-based Sparse Table for static [l, r] queries.
 * Change merge() for min/max/gcd/AND/OR (O(1) query). For
 * non-idempotent ops (xor/+), use queryLog() in O(log N).
 * Usage: SparseTable<ll> st(a); st.query(l, r);
 * Time: O(N \log N) build, O(1) query
 */
#pragma once

template<class T>
struct SparseTable {
	int n, LOG;
	vector<vector<T>> st;
	T merge(T a, T b) { return min(a, b); } // max, gcd, &, |

	SparseTable(const vector<T>& a) {
		n = a.size();
		LOG = __lg(max(1, n)) + 1;
		st.assign(LOG, vector<T>(n));
		st[0] = a;
		for (int k = 1; k < LOG; k++)
			for (int i = 0; i + (1 << k) <= n; i++)
				st[k][i] = merge(st[k-1][i], st[k-1][i + (1<<(k-1))]);
	}
	T query(int l, int r) { // inclusive [l, r], idempotent O(1)
		int k = __lg(r - l + 1);
		return merge(st[k][l], st[k][r - (1 << k) + 1]);
	}
	T queryLog(int l, int r) { // [l, r], xor/sum O(log N)
		T res = 0; // identity: 0 for xor/sum
		for (int k = LOG - 1; k >= 0; k--)
			if (l + (1 << k) - 1 <= r)
				res = merge(res, st[k][l]), l += 1 << k;
		return res;
	}
};
