/**
 * Author: Shariar Abdullah Nafi
 * Description: Legendre's Formula finds the largest $e$ such
 * that prime $p^e \mid n!$ ($v_p(n!) = \sum \lfloor n/p^k
 * \rfloor$). Use for trailing zeros of $n!$ ($p=5$), or checking
 * $p^k \mid \binom{n}{r}$ via combPrimePow (Kummer's Thm).
 * Usage: legendrePow(n, p); combPrimePow(n, r, p);
 * Time: O(\log_p n)
 */
#pragma once

ll legendrePow(ll n, ll p) {
	ll ans = 0;
	while (n > 0) n /= p, ans += n;
	return ans;
}

ll combPrimePow(ll n, ll r, ll p) {
	if (r < 0 || r > n) return 0;
	return legendrePow(n, p) - legendrePow(r, p) -
		legendrePow(n - r, p);
}
