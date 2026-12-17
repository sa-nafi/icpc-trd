/**
 * Author: Shariar Abdullah Nafi
 * Description: Largest all-1 rectangle area in a binary
 * matrix. Computes consecutive 1s to the left then sweeps up.
 * Usage: int area = maxRectArea(mat);
 * Time: O(N^2 \cdot M)
 */
#pragma once

int maxRectArea(const vector<vector<int>>& mat) {
	if (mat.empty()) return 0;
	int n = mat.size(), m = mat[0].size(), ans = 0;
	vector<vector<int>> left(n, vector<int>(m, 0));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) if (mat[i][j]) {
			left[i][j] = (j ? left[i][j - 1] : 0) + 1;
			int w = left[i][j];
			for (int k = i; k >= 0 && left[k][j]; k--) {
				w = min(w, left[k][j]);
				ans = max(ans, w * (i - k + 1));
			}
		}
	}
	return ans;
}
