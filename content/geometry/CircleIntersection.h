/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Computes intersection points of two circles
 * (returns false if disjoint, contained, concentric, or identical).
 * Usage: auto ok = circleInter(a, b, r1, r2, \&out);
 * Time: O(1)
 */
#pragma once

#include "Point.h"

bool circleInter(Point<double> a, Point<double> b, double r1,
		double r2, pair<Point<double>, Point<double>>* out) {
	using P = Point<double>;
	if (a == b) return false;
	P vec = b - a;
	double d2 = vec.dist2(), sum = r1 + r2, dif = r1 - r2;
	double p = (d2 + r1 * r1 - r2 * r2) / (d2 * 2);
	double h2 = r1 * r1 - p * p * d2;
	if (sum * sum < d2 || dif * dif > d2) return false;
	P mid = a + vec * p, per = vec.perp() * sqrt(fmax(0, h2) / d2);
	*out = {mid + per, mid - per};
	return true;
}
