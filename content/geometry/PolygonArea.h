/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description: Twice the signed area of polygon (CCW +, CW -).
 * Use Point<long long> to stay exact (area = abs(a2) / 2.0).
 * Usage: long long a2 = llabs(polygonArea2(poly));
 * Time: O(n)
 */
#pragma once

#include "Point.h"

template<class T>
T polygonArea2(const vector<Point<T>>& v) {
	T a = v.back().cross(v[0]);
	for (int i = 0; i + 1 < (int)v.size(); i++)
		a += v[i].cross(v[i + 1]);
	return a;
}
