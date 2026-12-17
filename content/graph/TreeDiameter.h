/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed tree diameter via two DFS passes.
 * Returns {diameter, {u, v}} with endpoint vertices u and v.
 * Usage: auto [diam, ends] = treeDiameter(adj);
 * Time: O(V)
 */
#pragma once

void diamDfs(int u, int p, int d, vector<vector<int>>& adj,
		pair<int, int>& best) {
	if (d > best.first) best = {d, u};
	for (int v : adj[u])
		if (v != p) diamDfs(v, u, d + 1, adj, best);
}

pair<int, pair<int, int>> treeDiameter(
		vector<vector<int>>& adj, int root = 1) {
	pair<int, int> a = {-1, root}, b = {-1, root};
	diamDfs(root, -1, 0, adj, a);
	diamDfs(a.second, -1, 0, adj, b);
	return {b.first, {a.second, b.second}};
}
