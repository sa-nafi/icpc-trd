/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Kruskal's Minimum Spanning Tree (or
 * Forest if disconnected). Sorts edges in-place; check
 * mst.size() == n-1 for connectivity.
 * Usage: long long cost = kruskal(n, edges, mst);
 * Time: O(E \log E)
 */
#pragma once

#include "../data-structures/DSU.h"

struct Edge {
	long long w;
	int u, v;
	bool operator<(const Edge& o) const { return w < o.w; }
};

long long kruskal(int n, vector<Edge>& edges,
		vector<Edge>& mst) {
	sort(edges.begin(), edges.end());
	DSU dsu(n + 1);
	long long total = 0;
	mst.clear();
	for (auto& e : edges) {
		if (dsu.union_sets(e.u, e.v)) {
			total += e.w;
			mst.push_back(e);
			if ((int)mst.size() == n - 1) break;
		}
	}
	return total;
}
