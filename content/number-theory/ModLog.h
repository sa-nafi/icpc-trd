/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Bjorn Martinsson)
 * Description: Baby-Step Giant-Step discrete log: smallest $x > 0$
 * with $a^x \equiv b \pmod m$ (or $-1$ if none), even when $\gcd(a, m) > 1$.
 * Use modLog(a, 1, m) to find multiplicative order of $a \bmod m$.
 * Usage: ll x = modLog(a, b, m);
 * Time: O(\sqrt{m})
 */
#pragma once

ll modLog(ll a, ll b, ll m) {
	ll n = (ll)sqrt(m) + 1, e = 1, f = 1, j = 1;
	unordered_map<ll, ll> A;
	while (j <= n && (e = f = e * a % m) != b % m)
		A[e * b % m] = j++;
	if (e == b % m) return j;
	if (gcd(m, e) == gcd(m, b))
		for (ll i = 2; i < n + 2; i++)
			if (A.count(e = e * f % m)) return n * i - A[e];
	return -1;
}
