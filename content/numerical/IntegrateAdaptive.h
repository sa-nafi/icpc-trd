/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Adaptive Simpson integration of $f$ over $[a, b]$
 * with tolerance eps. Handles non-uniform / peaked curves.
 * Usage: double v = quadA(0, 1, f, 1e-8);
 * Time: Adaptive
 */
#pragma once

template<class F>
double simpsonS(F& f, double a, double b) {
	return (f(a) + 4 * f((a + b) / 2) + f(b)) * (b - a) / 6;
}

template<class F>
double recQuad(F& f, double a, double b, double eps,
		double S) {
	double c = (a + b) / 2;
	double s1 = simpsonS(f, a, c), s2 = simpsonS(f, c, b);
	double T = s1 + s2;
	if (abs(T - S) <= 15 * eps || b - a < 1e-10)
		return T + (T - S) / 15;
	return recQuad(f, a, c, eps / 2, s1) +
		recQuad(f, c, b, eps / 2, s2);
}

template<class F>
double quadA(double a, double b, F f, double eps = 1e-8) {
	return recQuad(f, a, b, eps, simpsonS(f, a, b));
}
