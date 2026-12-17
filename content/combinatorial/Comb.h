/**
 * Author: Shariar Abdullah Nafi
 * Description: Precompute factorials mod prime $p$ ($n < p$)
 * for $O(1)$ nCr / nPr queries. Use nCrSmallR when $n \le
 * 10^{18}$ and $r \le 10^5$.
 * Usage: auto [f, invF] = initComb(n, p); nCr(n, r, f, invF);
 * Time: O(N + \log p) build, O(1) query
 */
#pragma once

#include "../number-theory/ModInverse.h"

pair<vector<long long>, vector<long long>> initComb(int n,
		long long p) {
	vector<long long> f(n + 1, 1), invF(n + 1, 1);
	for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % p;
	invF[n] = invPrime(f[n], p);
	for (int i = n - 1; i >= 0; i--)
		invF[i] = invF[i + 1] * (i + 1) % p;
	return {f, invF};
}

long long nCr(int n, int r, const vector<long long>& f,
		const vector<long long>& invF, long long p) {
	if (r < 0 || r > n) return 0;
	return f[n] * invF[r] % p * invF[n - r] % p;
}

long long nPr(int n, int r, const vector<long long>& f,
		const vector<long long>& invF, long long p) {
	if (r < 0 || r > n) return 0;
	return f[n] * invF[n - r] % p;
}

long long nCrSmallR(long long n, long long r, long long p) {
	if (r < 0 || r > n) return 0;
	r = min(r, n - r);
	long long num = 1, den = 1, pw = 0;
	for (long long i = 0; i < r; i++) {
		long long a = n - i, b = i + 1;
		while (a % p == 0) a /= p, pw++;
		while (b % p == 0) b /= p, pw--;
		num = num * (a % p) % p;
		den = den * (b % p) % p;
	}
	return pw > 0 ? 0 : num * invPrime(den, p) % p;
}
