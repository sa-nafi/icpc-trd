/**
 * Author: Shariar Abdullah Nafi
 * Description: Binary modular exponentiation ($b^e \bmod m$).
 * Usage: long long x = modPow(b, e, mod);
 * Time: O(\log e)
 */
#pragma once

long long modPow(long long b, long long e,
		long long m = 1000000007) {
	long long ans = 1 % m;
	b = (b % m + m) % m;
	while (e > 0) {
		if (e & 1) ans = (__int128)ans * b % m;
		b = (__int128)b * b % m;
		e >>= 1;
	}
	return ans;
}
