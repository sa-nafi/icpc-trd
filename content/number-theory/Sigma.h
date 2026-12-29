/**
 * Author: Shariar Abdullah Nafi
 * Description: Divisor count $\sigma_0(n)$ and sum
 * $\sigma_1(n)$. Use sigmaOne for one $n \le 10^{12}$ (e.g.,
 * pair counts $ab=n$, divisor sums); sigmaSieve for $1..n$.
 * Usage: auto [cnt, sum] = sigmaOne(n);
 * Time: O(sqrt(n)) single, O(n \log n) sieve
 */
#pragma once

pair<ll, ll> sigmaOne(ll n) {
	ll cnt = 1, sum = 1;
	for (ll p = 2; p * p <= n; p++) if (n % p == 0) {
		ll e = 0, pw = 1, cur = 1;
		while (n % p == 0) n /= p, e++, pw *= p, cur += pw;
		cnt *= (e + 1);
		sum *= cur;
	}
	if (n > 1) cnt *= 2, sum *= (1 + n);
	return {cnt, sum};
}

pair<vector<int>, vector<ll>> sigmaSieve(int n) {
	vector<int> cnt(n + 1, 0);
	vector<ll> sum(n + 1, 0);
	for (int d = 1; d <= n; d++)
		for (int m = d; m <= n; m += d) cnt[m]++, sum[m] += d;
	return {cnt, sum};
}
