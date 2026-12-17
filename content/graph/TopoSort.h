/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Kahn's topological sort for a DAG.
 * If order.size() < n, the graph contains a cycle.
 * Usage: auto order = topoSort(n, adj);
 * Time: O(V + E)
 */
#pragma once

vector<int> topoSort(int n, vector<vector<int>>& adj) {
	vector<int> indeg(n + 1, 0), order;
	for (int u = 1; u <= n; u++)
		for (int v : adj[u]) indeg[v]++;
	queue<int> q;
	for (int i = 1; i <= n; i++)
		if (indeg[i] == 0) q.push(i);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		order.push_back(u);
		for (int v : adj[u])
			if (--indeg[v] == 0) q.push(v);
	}
	return order;
}
