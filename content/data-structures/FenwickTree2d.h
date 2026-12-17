/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-based 2D Fenwick Tree (BIT) for point add and
 * submatrix sum queries on [r1..r2][c1..c2].
 * Usage: FenwickTree2D bit(n, m); bit.update(r, c, val);
 * bit.rangeQuery(r1, c1, r2, c2);
 * Time: O(\log N \cdot \log M)
 */
#pragma once

struct FenwickTree2D {
	int n, m;
	vector<vector<long long>> bit;

	FenwickTree2D(int rows, int cols)
		: n(rows), m(cols),
			bit(n + 1, vector<long long>(m + 1, 0)) {}

	void update(int r, int c, long long value) { // 1-based
		for (int i = r; i <= n; i += i & -i)
			for (int j = c; j <= m; j += j & -j)
				bit[i][j] += value;
	}

	long long query(int r, int c) { // sum [1..r][1..c]
		long long sum = 0;
		for (int i = r; i > 0; i -= i & -i)
			for (int j = c; j > 0; j -= j & -j)
				sum += bit[i][j];
		return sum;
	}

	long long rangeQuery(int r1, int c1, int r2, int c2) {
		return query(r2, c2) - query(r1 - 1, c2)
			- query(r2, c1 - 1) + query(r1 - 1, c1 - 1);
	}
};
