/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed cycle detection in a directed graph
 * using 3-color DFS (0=unvisited, 1=visiting, 2=done).
 * Usage: bool cyc = hasCycleDir(n, adj);
 * Time: O(V + E)
 */
#pragma once

bool dfsCycle(int u, vector<vector<int>>& adj,
		vector<int>& col) {
	col[u] = 1;
	for (int v : adj[u]) {
		if (col[v] == 1) return true;
		if (col[v] == 0 && dfsCycle(v, adj, col)) return true;
	}
	col[u] = 2;
	return false;
}

bool hasCycleDir(int n, vector<vector<int>>& adj) {
	vector<int> col(n + 1, 0);
	for (int i = 1; i <= n; i++)
		if (col[i] == 0 && dfsCycle(i, adj, col)) return true;
	return false;
}
