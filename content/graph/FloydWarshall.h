/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed all-pairs shortest paths. Init dis[i][i]=0,
 * unreachable=INF (1e18), and dis[u][v]=min(dis[u][v], w).
 * Check dis[i][i] < 0 for negative cycles.
 * Usage: floydWarshall(n, dis);
 * Time: O(V^3)
 */
#pragma once

void floydWarshall(int n, vector<vector<long long>>& dis) {
	const long long INF = 1e18;
	for (int k = 1; k <= n; k++)
		for (int i = 1; i <= n; i++)
			for (int j = 1; j <= n; j++) {
				if (dis[i][k] == INF || dis[k][j] == INF) continue;
				dis[i][j] = min(dis[i][j],
					max(-INF, dis[i][k] + dis[k][j]));
			}
}
