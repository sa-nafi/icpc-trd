/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Tarjan's articulation points in an
 * undirected graph. Returns cut[u] = 1 if u is a cut vertex.
 * Usage: auto cut = articulationPoints(n, adj);
 * Time: O(V + E)
 */
#pragma once

void apDfs(int u, int p, int& timer, vector<vector<int>>& adj,
		vector<int>& tin, vector<int>& low, vector<char>& cut) {
	tin[u] = low[u] = ++timer;
	int kids = 0;
	for (int v : adj[u]) {
		if (v == p) continue;
		if (tin[v]) low[u] = min(low[u], tin[v]);
		else {
			apDfs(v, u, timer, adj, tin, low, cut);
			low[u] = min(low[u], low[v]);
			if (low[v] >= tin[u] && p != -1) cut[u] = 1;
			kids++;
		}
	}
	if (p == -1 && kids > 1) cut[u] = 1;
}

vector<char> articulationPoints(int n,
		vector<vector<int>>& adj) {
	vector<int> tin(n + 1, 0), low(n + 1, 0);
	vector<char> cut(n + 1, 0);
	int timer = 0;
	for (int i = 1; i <= n; i++)
		if (!tin[i]) apDfs(i, -1, timer, adj, tin, low, cut);
	return cut;
}
