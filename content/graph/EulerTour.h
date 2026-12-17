/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Euler Tour subtree flattening. Subtree
 * of u maps to contiguous range [tin[u], tout[u]] (1 .. n).
 * Usage: auto [tin, tout, flat] = eulerTour(n, adj);
 * Time: O(V)
 */
#pragma once

void tourDfs(int u, int p, int& timer,
		vector<vector<int>>& adj, vector<int>& tin,
		vector<int>& tout, vector<int>& flat) {
	tin[u] = ++timer;
	flat[timer] = u;
	for (int v : adj[u])
		if (v != p) tourDfs(v, u, timer, adj, tin, tout, flat);
	tout[u] = timer;
}

tuple<vector<int>, vector<int>, vector<int>> eulerTour(
		int n, vector<vector<int>>& adj, int root = 1) {
	vector<int> tin(n + 1), tout(n + 1), flat(n + 1);
	int timer = 0;
	tourDfs(root, -1, timer, adj, tin, tout, flat);
	return {tin, tout, flat};
}
