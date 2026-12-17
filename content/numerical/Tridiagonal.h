/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom, Simon Lindholm)
 * Description: Solves tridiagonal $Ax = b$ where $d$ is diagonal,
 * $p$ super-diagonal ($n-1$), $q$ sub-diagonal ($n-1$). Useful for
 * $a_i = b_i a_{i-1} + c_i a_{i+1} + d_i$ (1D random walks; fails if
 * solution is not unique).
 * Usage: auto x = tridiagonal(diag, super, sub, b);
 * Time: O(N)
 */
#pragma once

vector<double> tridiagonal(vector<double> diag,
		const vector<double>& super, const vector<double>& sub,
		vector<double> b) {
	int n = b.size();
	vector<int> tr(n);
	for (int i = 0; i < n - 1; i++) {
		if (abs(diag[i]) < 1e-9 * abs(super[i])) {
			b[i + 1] -= b[i] * diag[i + 1] / super[i];
			if (i + 2 < n)
				b[i + 2] -= b[i] * sub[i + 1] / super[i];
			diag[i + 1] = sub[i], tr[++i] = 1;
		} else {
			diag[i + 1] -= super[i] * sub[i] / diag[i];
			b[i + 1] -= b[i] * sub[i] / diag[i];
		}
	}
	for (int i = n; i--;) {
		if (tr[i]) {
			swap(b[i], b[i - 1]);
			diag[i - 1] = diag[i];
			b[i] /= super[i - 1];
		} else {
			b[i] /= diag[i];
			if (i) b[i - 1] -= b[i] * super[i - 1];
		}
	}
	return b;
}
