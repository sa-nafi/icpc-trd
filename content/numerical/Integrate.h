/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Numerical integration $\int_a^b f(x)\,dx$ via
 * Simpson's rule (2n intervals). Double n to verify precision.
 * Usage: double area = quad(0, 1, [](double x) { return x*x; });
 * Time: O(n)
 */
#pragma once

template<class F>
double quad(double a, double b, F f, const int n = 1000) {
	double h = (b - a) / 2 / n, v = f(a) + f(b);
	for (int i = 1; i < n * 2; i++)
		v += f(a + i * h) * (i & 1 ? 4 : 2);
	return v * h / 3;
}
