/**
 * Author: Shariar Abdullah Nafi
 * Description: Prim's Minimum Spanning Tree (or Forest if
 * disconnected). 1-indexed; adj[u] stores {v, weight}.
 * Check mst.size() == n-1 for connectivity.
 * Usage: long long cost = prim(n, adj, mst);
 * Time: O((V + E) \log V)
 */
#pragma once

long long prim(int n,
		vector<vector<pair<int, long long>>>& adj,
		vector<pair<int, int>>& mst) {
	using P = pair<long long, int>;
	const long long INF = 4e18;
	vector<char> used(n + 1, 0);
	vector<long long> minEdge(n + 1, INF);
	vector<int> parent(n + 1, -1);
	priority_queue<P, vector<P>, greater<P>> pq;
	long long total = 0;
	mst.clear();
	for (int start = 1; start <= n; ++start) {
		if (used[start]) continue;
		minEdge[start] = 0;
		pq.push({0, start});
		while (!pq.empty()) {
			auto [w, v] = pq.top();
			pq.pop();
			if (used[v]) continue;
			used[v] = 1;
			total += w;
			if (parent[v] != -1) mst.push_back({parent[v], v});
			for (auto [to, wt] : adj[v]) {
				if (!used[to] && wt < minEdge[to]) {
					minEdge[to] = wt;
					parent[to] = v;
					pq.push({wt, to});
				}
			}
		}
	}
	return total;
}
