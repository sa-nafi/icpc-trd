/**
 * Author: Shariar Abdullah Nafi
 * Description: Single-source shortest paths for non-negative weights.
 * adj[u] stores \{v, weight\}; works for 0- or 1-indexed graphs.
 * Usage: auto dis = dijkstra(n, adj, src);
 * Time: O((V + E) \log V)
 */
#pragma once

vector<long long> dijkstra(int n,
		vector<vector<pair<int, long long>>>& adj, int src) {
	using P = pair<long long, int>;
	const long long INF = 4e18;
	vector<long long> dis(n + 1, INF);
	priority_queue<P, vector<P>, greater<P>> pq;
	dis[src] = 0;
	pq.push({0, src});
	while (!pq.empty()) {
		auto [d, u] = pq.top();
		pq.pop();
		if (d > dis[u]) continue;
		for (auto [v, w] : adj[u]) {
			if (dis[v] > d + w) {
				dis[v] = d + w;
				pq.push({dis[v], v});
			}
		}
	}
	return dis;
}
