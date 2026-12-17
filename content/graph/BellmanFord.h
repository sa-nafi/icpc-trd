/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Bellman-Ford shortest paths with negative
 * weights. adj[u] stores \{v, weight\}; returns \{\} if neg cycle
 * reachable from src (init dis=0 for global neg-cycle check).
 * Usage: auto dis = bellmanFord(n, adj, src);
 * Time: O(VE)
 */
#pragma once

vector<long long> bellmanFord(int n,
		vector<vector<pair<int, long long>>>& adj, int src) {
	const long long INF = 1e18;
	vector<long long> dis(n + 1, INF);
	dis[src] = 0;
	for (int i = 0; i < n - 1; i++) {
		bool updated = false;
		for (int u = 1; u <= n; u++) {
			if (dis[u] == INF) continue;
			for (auto [v, w] : adj[u]) {
				if (dis[u] + w < dis[v]) {
					dis[v] = dis[u] + w;
					updated = true;
				}
			}
		}
		if (!updated) break;
	}
	for (int u = 1; u <= n; u++) {
		if (dis[u] == INF) continue;
		for (auto [v, w] : adj[u])
			if (dis[u] + w < dis[v]) return {};
	}
	return dis;
}
