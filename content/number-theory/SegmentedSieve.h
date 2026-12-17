/**
 * Author: Shariar Abdullah Nafi
 * Description: Segmented Sieve for all primes in [L, R].
 * Use when R is large ($\le 10^{12}$) and $R - L \le 10^6$.
 * Usage: auto primes = segmentedSieve(L, R);
 * Time: O((R - L + sqrt(R)) \log \log R)
 */
#pragma once

vector<long long> segmentedSieve(long long L, long long R) {
	if (R < 2 || L > R) return {};
	L = max(L, 2LL);
	long long lim = sqrtl((long double)R) + 1;
	vector<char> mark(lim + 1, 1);
	vector<long long> base, primes;
	for (long long i = 2; i <= lim; i++) if (mark[i]) {
		base.push_back(i);
		for (long long j = i * i; j <= lim; j += i) mark[j] = 0;
	}
	vector<char> seg(R - L + 1, 1);
	for (long long p : base) {
		long long st = max(p * p, (L + p - 1) / p * p);
		for (long long j = st; j <= R; j += p) seg[j - L] = 0;
	}
	for (long long i = 0; i <= R - L; i++)
		if (seg[i]) primes.push_back(L + i);
	return primes;
}
