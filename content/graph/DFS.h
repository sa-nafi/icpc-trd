/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Depth-First Search traversal and
 * connected component counter on an adjacency list.
 * Usage: dfs(1, adj, vis); or int c = countComponents(n, adj);
 * Time: O(V + E)
 */
#pragma once

void dfs(int u, vector<vector<int>>& adj, vector<char>& vis) {
	vis[u] = 1;
	for (int v : adj[u])
		if (!vis[v]) dfs(v, adj, vis);
}

int countComponents(int n, vector<vector<int>>& adj) {
	vector<char> vis(n + 1, 0);
	int comps = 0;
	for (int i = 1; i <= n; i++)
		if (!vis[i]) dfs(i, adj, vis), comps++;
	return comps;
}
