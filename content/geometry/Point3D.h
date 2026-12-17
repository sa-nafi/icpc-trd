/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description: 3D Point/Vector (use long long for exact dot/cross,
 * double for unit()/normal()/rotate()).
 * Usage: Point3D<double> a(1, 0, 0), b(0, 1, 0); a.cross(b);
 * Time: O(1)
 */
#pragma once

template<class T> struct Point3D {
	typedef Point3D P;
	T x, y, z;
	explicit Point3D(T x = 0, T y = 0, T z = 0)
		: x(x), y(y), z(z) {}
	bool operator<(P p) const {
		return tie(x, y, z) < tie(p.x, p.y, p.z);
	}
	bool operator==(P p) const {
		return tie(x, y, z) == tie(p.x, p.y, p.z);
	}
	P operator+(P p) const { return P(x + p.x, y + p.y, z + p.z); }
	P operator-(P p) const { return P(x - p.x, y - p.y, z - p.z); }
	P operator*(T d) const { return P(x * d, y * d, z * d); }
	P operator/(T d) const { return P(x / d, y / d, z / d); }
	T dot(P p) const { return x * p.x + y * p.y + z * p.z; }
	P cross(P p) const {
		return P(y * p.z - z * p.y, z * p.x - x * p.z,
			x * p.y - y * p.x);
	}
	T dist2() const { return x * x + y * y + z * z; }
	double dist() const { return sqrt((double)dist2()); }
	double phi() const { return atan2(y, x); } // [-pi, pi]
	double theta() const { return atan2(sqrt(x * x + y * y), z); }
	P unit() const { return *this / (T)dist(); } // float T only!
	P normal(P p) const { return cross(p).unit(); }
	P rotate(double ang, P axis) const { // CCW around axis
		double s = sin(ang), c = cos(ang);
		P u = axis.unit();
		return u * dot(u) * (1 - c) + (*this) * c - cross(u) * s;
	}
};
