/**
 * Author: Shariar Abdullah Nafi
 * Description: Deterministic Miller-Rabin primality test for
 * 64-bit $n \le 10^{18}$. Use when n is too big for sieve
 * ($> 10^7$) or $O(\sqrt{n})$ ($> 10^{12}$). Uses 128-bit mul.
 * Usage: bool ok = isPrime(n);
 * Time: O(7 \log^2 n)
 */
#pragma once

ull mulMod(ull a,
		ull b, ull m) {
	return (__uint128_t)a * b % m;
}

ull powMod(ull b,
		ull e, ull m) {
	ull r = 1 % m;
	b %= m;
	while (e > 0) {
		if (e & 1) r = mulMod(r, b, m);
		b = mulMod(b, b, m);
		e >>= 1;
	}
	return r;
}

bool isPrime(ull n) {
	if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
	ull A[] = {
		2, 325, 9375, 28178, 450775, 9780504, 1795265022};
	int s = __builtin_ctzll(n - 1);
	ull d = n >> s;
	for (auto a : A) {
		auto p = powMod(a % n, d, n);
		int i = s;
		while (p != 1 && p != n - 1 && a % n && i--)
			p = mulMod(p, p, n);
		if (p != n - 1 && i != s) return false;
	}
	return true;
}
