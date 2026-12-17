/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Eulerian directed/undirected path/cycle. gr[u]
 * stores \{dest, edgeId\} (undirected: same id for both dirs).
 * Pick odd-deg / out-in==1 node as src for path. Returns \{\} if none.
 * Usage: auto tour = eulerWalk(gr, m, src);
 * Time: O(V + E)
 */
#pragma once

vector<int> eulerWalk(vector<vector<pair<int, int>>>& gr,
		int nedges, int src = 1) {
	int n = gr.size();
	vector<int> D(n), its(n), eu(nedges), ret, s = {src};
	D[src]++; // to allow Euler paths, not just cycles
	while (!s.empty()) {
		int x = s.back(), y, e, &it = its[x];
		if (it == (int)gr[x].size()) {
			ret.push_back(x); s.pop_back(); continue;
		}
		tie(y, e) = gr[x][it++];
		if (!eu[e]) {
			D[x]--, D[y]++;
			eu[e] = 1; s.push_back(y);
		}
	}
	for (int x : D)
		if (x < 0 || (int)ret.size() != nedges + 1) return {};
	return {ret.rbegin(), ret.rend()};
}
