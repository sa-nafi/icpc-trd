/**
 * Author: Shariar Abdullah Nafi
 * Description: Extended Euclidean algorithm: finds x, y such
 * that ax + by = gcd(a, b). Use for composite modular
 * inverse (gcd(a,m)=1 => x is $a^{-1}\bmod m$), CRT, Diophantine.
 * Usage: long long x, y, g = euclid(a, b, x, y);
 * Time: O(\log(\min(a, b)))
 */
#pragma once

long long euclid(long long a, long long b,
		long long& x, long long& y) {
	if (b == 0) return x = 1, y = 0, a;
	long long x1, y1, g = euclid(b, a % b, x1, y1);
	x = y1;
	y = x1 - (a / b) * y1;
	return g;
}
