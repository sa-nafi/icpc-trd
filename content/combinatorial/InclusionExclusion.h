/**
 * Author: Shariar Abdullah Nafi
 * Description: Inclusion-Exclusion ($k \le 20$): $|A_1 \cup
 * \dots \cup A_k| = \sum_{\emptyset \ne S} (-1)^{|S|-1}
 * |\cap_{i \in S} A_i|$. Use to count numbers $\le n$ not
 * divisible by any $a_i$, or derangements ($p_i \ne i$).
 * Usage: countNotDiv(n, a); derangements(n, mod);
 * Time: O(2^k \cdot k \log n), O(n) derangements
 */
#pragma once

ll countNotDiv(ll n,
		const vector<ll>& a) {
	int k = (int)a.size();
	ll ans = 0;
	for (int mask = 0; mask < (1 << k); mask++) {
		__int128 l = 1;
		bool ok = true;
		for (int i = 0; i < k; i++) if ((mask >> i) & 1) {
			if (a[i] <= 0) { ok = false; break; }
			l = l / gcd((ll)l, a[i]) * a[i];
			if (l > n) { ok = false; break; }
		}
		if (!ok) continue;
		ll term = n / (ll)l;
		ans += (__builtin_popcount(mask) & 1) ? -term : term;
	}
	return ans;
}

ll derangements(int n, ll p) {
	if (n == 0) return 1 % p;
	if (n == 1) return 0;
	ll d0 = 1, d1 = 0;
	for (int i = 2; i <= n; i++) {
		ll d2 = (i - 1) * ((d0 + d1) % p) % p;
		d0 = d1, d1 = d2;
	}
	return d1;
}
