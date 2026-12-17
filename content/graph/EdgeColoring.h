/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: 0-indexed $(D+1)$-edge-coloring of a simple
 * undirected graph (no adjacent edges share a color).
 * Usage: auto cols = edgeColoring(n, eds);
 * Time: O(NM)
 */
#pragma once

vector<int> edgeColoring(int N, vector<pair<int, int>> eds) {
	vector<int> cc(N + 1), ret(eds.size()), fan(N), fr(N), loc;
	for (auto [a, b] : eds) ++cc[a], ++cc[b];
	int u, v, ncols = *max_element(cc.begin(), cc.end()) + 1;
	vector<vector<int>> adj(N, vector<int>(ncols, -1));
	for (auto [eu, ev] : eds) {
		u = eu, v = ev, fan[0] = v;
		loc.assign(ncols, 0);
		int at = u, end = u, d, c = fr[u], ind = 0, i = 0;
		while (d = fr[v], !loc[d] && (v = adj[u][d]) != -1)
			loc[d] = ++ind, cc[ind] = d, fan[ind] = v;
		cc[loc[d]] = c;
		for (int cd = d; at != -1; cd ^= c ^ d, at = adj[at][cd])
			swap(adj[at][cd], adj[end = at][cd ^ c ^ d]);
		while (adj[fan[i]][d] != -1) {
			int left = fan[i], right = fan[++i], e = cc[i];
			adj[u][e] = left, adj[left][e] = u;
			adj[right][e] = -1, fr[right] = e;
		}
		adj[u][d] = fan[i], adj[fan[i]][d] = u;
		for (int y : {fan[0], u, end})
			for (int& z = fr[y] = 0; adj[y][z] != -1; z++);
	}
	for (int i = 0; i < (int)eds.size(); i++)
		for (tie(u, v) = eds[i]; adj[u][ret[i]] != v;) ++ret[i];
	return ret;
}
