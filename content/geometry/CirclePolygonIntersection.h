/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (chilli, Takanori Maehara)
 * Description: Area of intersection of circle (c, r) and a CCW
 * simple polygon ps (use fabs if polygon may be CW).
 * Usage: double area = circlePoly(c, r, poly); // Point<double>
 * Time: O(n)
 */
#pragma once

#include "Point.h"

double circlePoly(Point<double> c, double r,
		vector<Point<double>> ps) {
	using P = Point<double>;
	auto arg = [](P p, P q) { return atan2(p.cross(q), p.dot(q)); };
	auto tri = [&](P p, P q) {
		auto r2 = r * r / 2;
		P d = q - p;
		auto a = d.dot(p) / d.dist2();
		auto b = (p.dist2() - r * r) / d.dist2();
		auto det = a * a - b;
		if (det <= 0) return arg(p, q) * r2;
		auto s = max(0., -a - sqrt(det)), t = min(1., -a + sqrt(det));
		if (t < 0 || 1 <= s) return arg(p, q) * r2;
		P u = p + d * s, v = q + d * (t - 1);
		return arg(p, u) * r2 + u.cross(v) / 2 + arg(v, q) * r2;
	};
	double sum = 0;
	for (int i = 0, n = ps.size(); i < n; i++)
		sum += tri(ps[i] - c, ps[(i + 1) % n] - c);
	return sum;
}
