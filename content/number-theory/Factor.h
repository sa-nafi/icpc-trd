/**
 * Author: Shariar Abdullah Nafi
 * Description: Pollard's Rho prime factorization for large
 * 64-bit $n \le 10^{18}$. Use when $O(\sqrt{n})$ trial division
 * is too slow ($> 10^{12}$). Returns prime factors (unsorted).
 * Usage: auto pf = factor(n);
 * Time: O(n^{1/4})
 */
#pragma once

#include "MillerRabin.h"

unsigned long long pollard(unsigned long long n) {
	using u64 = unsigned long long;
	u64 x = 0, y = 0, t = 30, prd = 2, i = 1, q;
	auto f = [&](u64 z) { return mulMod(z, z, n) + i; };
	while (t++ % 40 || gcd(prd, n) == 1) {
		if (x == y) x = ++i, y = f(x);
		u64 diff = x > y ? x - y : y - x;
		if ((q = mulMod(prd, diff, n))) prd = q;
		x = f(x), y = f(f(y));
	}
	return gcd(prd, n);
}

vector<unsigned long long> factor(unsigned long long n) {
	if (n <= 1) return {};
	if (isPrime(n)) return {n};
	auto x = pollard(n);
	auto l = factor(x), r = factor(n / x);
	l.insert(l.end(), r.begin(), r.end());
	return l;
}
