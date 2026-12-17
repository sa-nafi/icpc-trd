/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Tarjan's bridges in an undirected
 * graph (handles parallel edges). Returns list of \{u, v\}.
 * Usage: auto bridges = findBridges(n, adj);
 * Time: O(V + E)
 */
#pragma once

void brDfs(int u, int p, int& timer, vector<vector<int>>& adj,
		vector<int>& tin, vector<int>& low,
		vector<pair<int, int>>& bridges) {
	tin[u] = low[u] = ++timer;
	bool skipPar = false;
	for (int v : adj[u]) {
		if (v == p && !skipPar) { skipPar = true; continue; }
		if (tin[v]) low[u] = min(low[u], tin[v]);
		else {
			brDfs(v, u, timer, adj, tin, low, bridges);
			low[u] = min(low[u], low[v]);
			if (low[v] > tin[u]) bridges.push_back({u, v});
		}
	}
}

vector<pair<int, int>> findBridges(int n,
		vector<vector<int>>& adj) {
	vector<int> tin(n + 1, 0), low(n + 1, 0);
	vector<pair<int, int>> bridges;
	int timer = 0;
	for (int i = 1; i <= n; i++)
		if (!tin[i]) brDfs(i, -1, timer, adj, tin, low, bridges);
	return bridges;
}
