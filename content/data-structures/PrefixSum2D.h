/**
 * Author: Shariar Abdullah Nafi
 * Description: 2D prefix sums for O(1) submatrix sum queries on
 * inclusive 0-indexed rectangle [r1..r2][c1..c2].
 * Usage: PrefixSum2D<ll> ps(grid); ps.query(r1, c1, r2, c2);
 * Time: O(R \cdot C + Q)
 */
#pragma once

template<class T>
struct PrefixSum2D {
	vector<vector<T>> p;
	PrefixSum2D(const vector<vector<T>>& g) {
		int R = g.size(), C = R ? g[0].size() : 0;
		p.assign(R + 1, vector<T>(C + 1, 0));
		for (int r = 0; r < R; r++)
			for (int c = 0; c < C; c++)
				p[r+1][c+1] = g[r][c] + p[r][c+1]
					+ p[r+1][c] - p[r][c];
	}
	T query(int r1, int c1, int r2, int c2) const {
		return p[r2+1][c2+1] - p[r1][c2+1]
			- p[r2+1][c1] + p[r1][c1];
	}
};
