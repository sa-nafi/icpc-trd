/**
 * Author: Shariar Abdullah Nafi
 * Description: Range sum segment tree with point add. For min/max/gcd,
 * change merge (+) and identity (0) in query(); for set, use = value.
 * Usage: SegmentTree st(n); st.build(a, 1, 0, n-1);
 * st.query(1, 0, n-1, l, r);
 * Time: O(\log N)
 */
#pragma once

struct SegmentTree {
	int n;
	vector<long long> tree;
	SegmentTree(int size) : n(size), tree(4 * n, 0) {}
	void build(vector<long long>& arr, int node,
			int l, int r) {
		if (l == r) tree[node] = arr[l];
		else {
			int mid = (l + r) / 2;
			build(arr, 2*node, l, mid);
			build(arr, 2*node+1, mid+1, r);
			tree[node] = tree[2*node] + tree[2*node+1];
		}
	}
	void update(int node, int l, int r, int idx,
			long long value) {
		if (l == r) tree[node] += value; // or = value
		else {
			int mid = (l + r) / 2;
			if (idx <= mid) update(2*node, l, mid, idx, value);
			else update(2*node+1, mid+1, r, idx, value);
			tree[node] = tree[2*node] + tree[2*node+1];
		}
	}
	long long query(int node, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return 0;
		if (ql <= l && r <= qr) return tree[node];
		int mid = (l + r) / 2;
		return query(2*node, l, mid, ql, qr) +
			query(2*node+1, mid+1, r, ql, qr);
	}
};
