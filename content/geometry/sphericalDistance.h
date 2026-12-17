/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description: Shortest great-circle distance on sphere of given
 * radius (f1/f2 = longitude, t1/t2 = colatitude from z-axis, rad).
 * Usage: double d = sphericalDistance(f1, t1, f2, t2, R);
 * Time: O(1)
 */
#pragma once

double sphericalDistance(double f1, double t1,
		double f2, double t2, double radius) {
	double dx = sin(t2) * cos(f2) - sin(t1) * cos(f1);
	double dy = sin(t2) * sin(f2) - sin(t1) * sin(f1);
	double dz = cos(t2) - cos(t1);
	double d = sqrt(dx * dx + dy * dy + dz * dz);
	return radius * 2 * asin(d / 2);
}
