/**
 * Author: Shariar Abdullah Nafi
 * Description: Lucas' Theorem computes $\binom{n}{r} \bmod p$
 * when $n, r \le 10^{18}$ are huge and $p \le 10^6$ is a small
 * prime: $\binom{n}{r} \equiv \prod \binom{n_i}{r_i} \pmod p$
 * using base-$p$ digits (returns 0 if any $r_i > n_i$).
 * Usage: lucas(n, r, p, f, invF); // initComb(p-1, p) first
 * Time: O(\log_p n) per query
 */
#pragma once

#include "Comb.h"

ll lucas(ll n, ll r, ll p,
		const vector<ll>& f,
		const vector<ll>& invF) {
	if (r < 0 || r > n) return 0;
	ll ans = 1;
	while (n > 0 || r > 0) {
		ans = ans * nCr(n % p, r % p, f, invF, p) % p;
		n /= p, r /= p;
	}
	return ans;
}
