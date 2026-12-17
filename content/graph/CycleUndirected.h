/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed cycle detection in an undirected
 * graph using BFS with parent tracking.
 * Usage: bool cyc = hasCycleUndir(n, adj);
 * Time: O(V + E)
 */
#pragma once

bool bfsCycle(int src, vector<vector<int>>& adj,
		vector<char>& vis) {
	queue<pair<int, int>> q;
	vis[src] = 1;
	q.push({src, -1});
	while (!q.empty()) {
		auto [u, p] = q.front();
		q.pop();
		for (int v : adj[u]) {
			if (!vis[v]) vis[v] = 1, q.push({v, u});
			else if (v != p) return true;
		}
	}
	return false;
}

bool hasCycleUndir(int n, vector<vector<int>>& adj) {
	vector<char> vis(n + 1, 0);
	for (int i = 1; i <= n; i++)
		if (!vis[i] && bfsCycle(i, adj, vis)) return true;
	return false;
}
