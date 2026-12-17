/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Kosaraju's Strongly Connected
 * Components. Returns {sccCount, comp} with comp[u] in
 * topological order (0 .. sccCount-1).
 * Usage: auto [cnt, comp] = kosaraju(n, adj);
 * Time: O(V + E)
 */
#pragma once

void sccDfs1(int u, vector<vector<int>>& g,
		vector<char>& vis, vector<int>& order) {
	vis[u] = 1;
	for (int v : g[u])
		if (!vis[v]) sccDfs1(v, g, vis, order);
	order.push_back(u);
}

void sccDfs2(int u, int id, vector<vector<int>>& gr,
		vector<int>& comp) {
	comp[u] = id;
	for (int v : gr[u])
		if (comp[v] == -1) sccDfs2(v, id, gr, comp);
}

pair<int, vector<int>> kosaraju(int n,
		vector<vector<int>>& g) {
	vector<vector<int>> gr(n + 1);
	for (int u = 1; u <= n; u++)
		for (int v : g[u]) gr[v].push_back(u);
	vector<char> vis(n + 1, 0);
	vector<int> order, comp(n + 1, -1);
	for (int i = 1; i <= n; i++)
		if (!vis[i]) sccDfs1(i, g, vis, order);
	int cnt = 0;
	for (int i = (int)order.size() - 1; i >= 0; i--)
		if (comp[order[i]] == -1)
			sccDfs2(order[i], cnt++, gr, comp);
	return {cnt, comp};
}
