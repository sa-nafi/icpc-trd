/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description: Center of mass (centroid) of simple polygon (area != 0).
 * Usage: Point<double> c = polygonCenter(poly);
 * Time: O(n)
 */
#pragma once

#include "Point.h"

Point<double> polygonCenter(const vector<Point<double>>& v) {
	Point<double> res(0, 0);
	double A = 0;
	for (int i = 0, j = (int)v.size() - 1; i < (int)v.size();
			j = i++) {
		res = res + (v[i] + v[j]) * v[j].cross(v[i]);
		A += v[j].cross(v[i]);
	}
	return res / A / 3;
}
