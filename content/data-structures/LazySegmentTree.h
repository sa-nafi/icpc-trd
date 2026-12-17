/**
 * Author: Shariar Abdullah Nafi
 * Description: Lazy segment tree for range add and range sum. For min/max,
 * drop (r-l+1)* in propagate(), change (+) merge and identity (0).
 * Usage: SegmentTreeLazy st(n); st.build(a, 1, 0, n-1);
 * st.update(1, 0, n-1, ql, qr, val); st.query(1, 0, n-1, ql, qr);
 * Time: O(\log N)
 */
#pragma once

struct SegmentTreeLazy {
	int n;
	vector<long long> tree, lazy;
	SegmentTreeLazy(int size) : n(size),
			tree(4*n, 0), lazy(4*n, 0) {}
	void build(vector<long long>& arr, int node, int l, int r) {
		if (l == r) tree[node] = arr[l];
		else {
			int mid = (l+r)/2;
			build(arr, 2*node, l, mid);
			build(arr, 2*node+1, mid+1, r);
			tree[node] = tree[2*node] + tree[2*node+1];
		}
	}
	void propagate(int node, int l, int r) {
		if (lazy[node] != 0) {
			tree[node] += (r-l+1) * lazy[node];
			if (l != r) {
				lazy[2*node] += lazy[node];
				lazy[2*node+1] += lazy[node];
			}
			lazy[node] = 0;
		}
	}
	void update(int node, int l, int r, int ql, int qr,
			long long val) {
		propagate(node, l, r);
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) {
			lazy[node] += val;
			propagate(node, l, r);
			return;
		}
		int mid = (l+r)/2;
		update(2*node, l, mid, ql, qr, val);
		update(2*node+1, mid+1, r, ql, qr, val);
		tree[node] = tree[2*node] + tree[2*node+1];
	}
	long long query(int node, int l, int r, int ql, int qr) {
		propagate(node, l, r);
		if (qr < l || r < ql) return 0;
		if (ql <= l && r <= qr) return tree[node];
		int mid = (l+r)/2;
		return query(2*node, l, mid, ql, qr) +
			query(2*node+1, mid+1, r, ql, qr);
	}
};
