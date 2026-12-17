/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed Binary Lifting for k-th ancestor and
 * LCA queries. dist(a,b) = dep[a] + dep[b] - 2*dep[lca(a,b)].
 * kthAnc clamps to root when k > depth(u).
 * Usage: auto [up, dep] = buildLCA(n, adj); lca(a, b, up, dep);
 * Time: O(N \log N) build, O(\log N) query
 */
#pragma once

void lcaDfs(int u, int p, vector<vector<int>>& adj,
		vector<vector<int>>& up, vector<int>& dep) {
	up[0][u] = p;
	for (int k = 1; k < (int)up.size(); k++)
		up[k][u] = up[k - 1][up[k - 1][u]];
	for (int v : adj[u]) if (v != p) {
		dep[v] = dep[u] + 1;
		lcaDfs(v, u, adj, up, dep);
	}
}

pair<vector<vector<int>>, vector<int>> buildLCA(int n,
		vector<vector<int>>& adj, int root = 1) {
	int LOG = __lg(max(1, n)) + 1;
	vector<vector<int>> up(LOG, vector<int>(n + 1, root));
	vector<int> dep(n + 1, 0);
	lcaDfs(root, root, adj, up, dep);
	return {up, dep};
}

int kthAnc(int u, int k, vector<vector<int>>& up) {
	k = min<long long>(k, (1LL << up.size()) - 1);
	for (int i = 0; i < (int)up.size(); i++)
		if ((k >> i) & 1) u = up[i][u];
	return u;
}

int lca(int a, int b, vector<vector<int>>& up,
		vector<int>& dep) {
	if (dep[a] < dep[b]) swap(a, b);
	a = kthAnc(a, dep[a] - dep[b], up);
	if (a == b) return a;
	for (int i = (int)up.size() - 1; i >= 0; i--)
		if (up[i][a] != up[i][b]) a = up[i][a], b = up[i][b];
	return up[0][a];
}
