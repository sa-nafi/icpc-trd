/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed bipartite check (2-coloring / no odd
 * cycle). Returns {ok, color} where color[u] is 0 or 1.
 * Usage: auto [ok, col] = isBipartite(n, adj);
 * Time: O(V + E)
 */
#pragma once

pair<bool, vector<int>> isBipartite(int n,
		vector<vector<int>>& adj) {
	vector<int> col(n + 1, -1);
	queue<int> q;
	for (int s = 1; s <= n; s++) if (col[s] == -1) {
		col[s] = 0;
		q.push(s);
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			for (int v : adj[u]) {
				if (col[v] == -1) col[v] = col[u] ^ 1, q.push(v);
				else if (col[v] == col[u]) return {false, {}};
			}
		}
	}
	return {true, col};
}