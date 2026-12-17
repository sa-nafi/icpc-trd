/**
 * Author: Shariar Abdullah Nafi
 * Description: Modular inverse $a^{-1} \bmod m$ (for division
 * mod m). Use invPrime when p is prime (Fermat), invMod for
 * any m with gcd(a,m)=1 (returns -1 if none), invAll for 1..n.
 * Usage: invMod(a, m); invPrime(a, p); invAll(n, p);
 * Time: O(\log m) single, O(n) for invAll
 */
#pragma once

#include "ModPow.h"
#include "euclid.h"

long long invPrime(long long a, long long p) {
	return modPow(a, p - 2, p);
}

long long invMod(long long a, long long m) {
	long long x, y, g = euclid((a % m + m) % m, m, x, y);
	return g == 1 ? (x % m + m) % m : -1;
}

vector<long long> invAll(int n, long long p) {
	vector<long long> inv(n + 1, 1);
	for (int i = 2; i <= n; i++)
		inv[i] = p - (p / i) * inv[p % i] % p;
	return inv;
}
