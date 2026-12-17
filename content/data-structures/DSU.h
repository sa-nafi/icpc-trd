/**
 * Author: Shariar Abdullah Nafi
 * Description: Disjoint Set Union with path compression and union
 * by size.
 * Usage: DSU dsu(n); dsu.union_sets(u, v); dsu.connected(u, v);
 * Time: $O(\alpha(N))$
 */
#pragma once

struct DSU {
	vector<int> parent, size;
	DSU(int n) : parent(n), size(n, 1) {
		for (int i = 0; i < n; i++) parent[i] = i;
	}
	int find(int x) {
		if (parent[x] != x) parent[x] = find(parent[x]);
		return parent[x];
	}
	bool union_sets(int a, int b) {
		a = find(a), b = find(b);
		if (a != b) {
			if (size[a] < size[b]) swap(a, b);
			parent[b] = a;
			size[a] += size[b];
			return true;
		}
		return false;
	}
	bool connected(int a, int b) {
		return find(a) == find(b);
	}
};
