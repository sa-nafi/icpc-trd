/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed BFS (single/multi-source), 0-1 BFS (weights
 * 0/1 in \{v, w\}), and grid direction arrays: 4-dir (dx4/dy4) \&
 * 8-dir King (1 step) / Queen (loop step along dir).
 * Usage: auto d = bfs(n, adj, {1}); auto d01 = bfs01(n, g, 1);
 * Time: O(V + E)
 */
#pragma once

const int dx4[] = {-1, 1, 0, 0}, dy4[] = {0, 0, -1, 1};
const int dx8[] = {-1,-1,-1,0,0,1,1,1}; // King / Queen
const int dy8[] = {-1,0,1,-1,1,-1,0,1}; // Queen: step loop

vector<int> bfs(int n, vector<vector<int>>& adj,
		const vector<int>& srcs) {
	vector<int> dis(n + 1, -1);
	queue<int> q;
	for (int s : srcs)
		if (dis[s] == -1) dis[s] = 0, q.push(s);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int v : adj[u])
			if (dis[v] == -1) dis[v] = dis[u] + 1, q.push(v);
	}
	return dis;
}

vector<int> bfs01(int n,
		vector<vector<pair<int, int>>>& adj, int src) {
	const int INF = 1e9;
	vector<int> dis(n + 1, INF);
	deque<int> dq;
	dis[src] = 0;
	dq.push_front(src);
	while (!dq.empty()) {
		int u = dq.front();
		dq.pop_front();
		for (auto [v, w] : adj[u]) {
			if (dis[u] + w < dis[v]) {
				dis[v] = dis[u] + w;
				if (w == 0) dq.push_front(v);
				else dq.push_back(v);
			}
		}
	}
	return dis;
}