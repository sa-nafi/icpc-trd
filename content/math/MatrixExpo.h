/**
 * Author: Shariar Abdullah Nafi
 * Description: Matrix multiplication and binary exponentiation
 * ($A^e \bmod m$). Use for linear recurrences ($n \le 10^{18}$),
 * exact-length-$L$ graph walks ($(A^L)_{u,v}$), or fixed DP.
 * Usage: auto ans = matMul(matPow(T, n, m), base, m);
 * Time: O(k^3 \log e)
 */
#pragma once

using Mat = vector<vector<long long>>;

Mat matMul(const Mat& A, const Mat& B,
		long long mod = 1000000007) {
	int r = A.size(), m = B.size(), c = B[0].size();
	Mat C(r, vector<long long>(c, 0));
	for (int i = 0; i < r; i++)
		for (int k = 0; k < m; k++) if (A[i][k])
			for (int j = 0; j < c; j++)
				C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
	return C;
}

Mat matPow(Mat A, long long e, long long mod = 1000000007) {
	int n = A.size();
	Mat R(n, vector<long long>(n, 0));
	for (int i = 0; i < n; i++) R[i][i] = 1 % mod;
	while (e > 0) {
		if (e & 1) R = matMul(R, A, mod);
		A = matMul(A, A, mod);
		e >>= 1;
	}
	return R;
}
