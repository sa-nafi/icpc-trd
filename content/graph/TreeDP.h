/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed basic Tree DP (subtree + rerooting).
 * Computes dp[u] = sum of distances from u to all other nodes.
 * Usage: auto dp = treeDistSum(n, adj);
 * Time: O(V)
 */
#pragma once

void dpDown(int u, int p, vector<vector<int>>& adj,
		vector<int>& sub, vector<long long>& dp) {
	sub[u] = 1;
	for (int v : adj[u]) if (v != p) {
		dpDown(v, u, adj, sub, dp);
		sub[u] += sub[v];
		dp[u] += dp[v] + sub[v];
	}
}

void dpUp(int u, int p, int n, vector<vector<int>>& adj,
		vector<int>& sub, vector<long long>& dp) {
	for (int v : adj[u]) if (v != p) {
		dp[v] = dp[u] + n - 2LL * sub[v];
		dpUp(v, u, n, adj, sub, dp);
	}
}

vector<long long> treeDistSum(int n,
		vector<vector<int>>& adj, int root = 1) {
	vector<int> sub(n + 1, 0);
	vector<long long> dp(n + 1, 0);
	dpDown(root, -1, adj, sub, dp);
	dpUp(root, -1, n, adj, sub, dp);
	return dp;
}
