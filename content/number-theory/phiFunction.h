/**
 * Author: Shariar Abdullah Nafi
 * Description: Euler's Totient $\phi(n)$ = count of $1 \le k
 * \le n$ with $\gcd(k,n)=1$. Use for $a^{\phi(m)} \equiv 1
 * \pmod m$ ($\gcd(a,m)=1$), reducing huge exponents, and
 * $\sum_{d \mid n} \phi(d) = n$.
 * Usage: long long p = phiOne(n); auto phi = phiSieve(n);
 * Time: O(sqrt(n)) single, O(N \log \log N) sieve
 */
#pragma once

long long phiOne(long long n) {
	long long res = n;
	for (long long p = 2; p * p <= n; p++) if (n % p == 0) {
		while (n % p == 0) n /= p;
		res -= res / p;
	}
	if (n > 1) res -= res / n;
	return res;
}

vector<int> phiSieve(int n) {
	vector<int> phi(n + 1);
	iota(phi.begin(), phi.end(), 0);
	for (int i = 2; i <= n; i++) if (phi[i] == i)
		for (int j = i; j <= n; j += i) phi[j] -= phi[j] / i;
	return phi;
}
