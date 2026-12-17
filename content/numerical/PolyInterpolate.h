/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Given $n$ points $(x_i, y_i)$ with distinct $x_i$,
 * returns coeffs $a[0..n-1]$ of $p(x) = \sum a[i]x^i$. Best with
 * Chebyshev nodes $x_k = c\cos(\frac{k}{n-1}\pi)$.
 * Usage: auto a = interpolate(x, y, n);
 * Time: O(n^2)
 */
#pragma once

vector<double> interpolate(vector<double> x, vector<double> y,
		int n) {
	vector<double> res(n), temp(n);
	for (int k = 0; k < n - 1; k++)
		for (int i = k + 1; i < n; i++)
			y[i] = (y[i] - y[k]) / (x[i] - x[k]);
	double last = 0;
	if (n > 0) temp[0] = 1;
	for (int k = 0; k < n; k++)
		for (int i = 0; i < n; i++) {
			res[i] += y[k] * temp[i];
			swap(last, temp[i]);
			temp[i] -= last * x[k];
		}
	return res;
}
