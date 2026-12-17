/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Bjorn Martinsson)
 * Description: Baby-Step Giant-Step discrete log: smallest $x > 0$
 * with $a^x \equiv b \pmod m$ (or $-1$ if none), even when $\gcd(a, m) > 1$.
 * Use modLog(a, 1, m) to find multiplicative order of $a \bmod m$.
 * Usage: long long x = modLog(a, b, m);
 * Time: O(\sqrt{m})
 */
#pragma once

long long modLog(long long a, long long b, long long m) {
	long long n = (long long)sqrt(m) + 1, e = 1, f = 1, j = 1;
	unordered_map<long long, long long> A;
	while (j <= n && (e = f = e * a % m) != b % m)
		A[e * b % m] = j++;
	if (e == b % m) return j;
	if (gcd(m, e) == gcd(m, b))
		for (long long i = 2; i < n + 2; i++)
			if (A.count(e = e * f % m)) return n * i - A[e];
	return -1;
}
