/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (David Rydh, Per Austrin)
 * Description: Dense polynomial evaluation, derivative, and root
 * deflation ($p(x) / (x - x_0)$).
 * Usage: Poly p{{2, -3, 1}}; double y = p(2.0); p.diff();
 * Time: O(n)
 */
#pragma once

struct Poly {
	vector<double> a;
	double operator()(double x) const {
		double val = 0;
		for (int i = a.size(); i--;) (val *= x) += a[i];
		return val;
	}
	void diff() {
		if (a.empty()) return;
		for (int i = 1; i < (int)a.size(); i++)
			a[i - 1] = i * a[i];
		a.pop_back();
	}
	void divroot(double x0) {
		if (a.empty()) return;
		double b = a.back(), c;
		a.back() = 0;
		for (int i = (int)a.size() - 1; i--;)
			c = a[i], a[i] = a[i + 1] * x0 + b, b = c;
		a.pop_back();
	}
};
